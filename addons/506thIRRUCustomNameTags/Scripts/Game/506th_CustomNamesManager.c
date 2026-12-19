//------------------------------------------------------------------------------------------------
class CustomNameEntry
{
	string m_sCustomName;
	int m_iLastUpdated;
	string m_sLastPlayerName;
}

//------------------------------------------------------------------------------------------------
//! Custom name store. Two tables with different lifetimes:
//! - session names (player id -> name) exist on every machine and are what the UI reads.
//!   The server owns them; clients receive them through CustomNamesNetworkEntity.
//! - saved names (identity id -> entry) exist on the server only and are written to the profile,
//!   because a player's identity id cannot be read on a client.
class CustomNamesManager
{
	protected static const string SAVE_FILE_PATH = "$profile:custom_names.json";
	protected static const int NAME_MIN_LENGTH = 3;
	protected static const int NAME_MAX_LENGTH = 30;

	protected ref map<int, string> m_mSessionNames = new map<int, string>();
	protected ref map<string, ref CustomNameEntry> m_CustomNames = new map<string, ref CustomNameEntry>();
	protected bool m_bSavedNamesLoaded;

	protected static ref CustomNamesManager s_Instance;

	//------------------------------------------------------------------------------------------------
	static CustomNamesManager GetInstance()
	{
		if (!s_Instance)
			s_Instance = new CustomNamesManager();

		return s_Instance;
	}

	//------------------------------------------------------------------------------------------------
	//! \return true on the machine that owns the saved names file
	protected bool IsSaveHost()
	{
		return GetGame().InPlayMode() && Replication.IsServer();
	}

	//------------------------------------------------------------------------------------------------
	//! Read the saved names the first time the server needs them. Not done in the constructor: this
	//! object is a static that can be created in Workbench edit mode or on a client and still be
	//! alive when the same process later hosts, and saving from a table that was never loaded would
	//! wipe the file.
	//! \return false on a client, and on a server whose save file exists but could not be read
	protected bool EnsureSavedNamesLoaded()
	{
		if (m_bSavedNamesLoaded)
			return true;

		if (!IsSaveHost())
			return false;

		m_bSavedNamesLoaded = LoadCustomNames();
		return m_bSavedNamesLoaded;
	}

	//------------------------------------------------------------------------------------------------
	//! \return the player's custom name, or an empty string if they have none
	string GetCustomName(int playerId)
	{
		string customName;
		m_mSessionNames.Find(playerId, customName);
		return customName;
	}

	//------------------------------------------------------------------------------------------------
	//! \return the custom name saved under an identity id or fallback key (server only), or an empty string
	string GetCustomNameByUID(string playerUID)
	{
		EnsureSavedNamesLoaded();

		CustomNameEntry entry;
		if (m_CustomNames.Find(playerUID, entry))
			return entry.m_sCustomName;

		return "";
	}

	//------------------------------------------------------------------------------------------------
	//! Set a player's name for this session without saving it. This is what clients run when the
	//! server tells them about a name.
	//! \param customName empty removes the name
	void UpdateCustomNameLocal(int playerId, string customName)
	{
		if (customName.IsEmpty())
			m_mSessionNames.Remove(playerId);
		else
			m_mSessionNames.Set(playerId, customName);
	}

	//------------------------------------------------------------------------------------------------
	//! Set or clear a player's name. The server also saves the change to the profile, under the
	//! player's identity id or, while they have none, under the fallback key.
	//! \param customName empty clears the name
	//! \return false if the name is not allowed
	bool SetCustomName(int playerId, string customName)
	{
		if (!customName.IsEmpty() && !ValidateCustomName(customName))
			return false;

		UpdateCustomNameLocal(playerId, customName);

		// Clients stop here. So does a server that could not read the save file, because writing
		// it now would replace everything in it.
		if (!EnsureSavedNamesLoaded())
			return true;

		string saveKey = GetGame().GetBackendApi().GetPlayerIdentityId(playerId);
		if (saveKey.IsEmpty())
			saveKey = GetFallbackKey(playerId);

		if (saveKey.IsEmpty())
			return true;

		if (customName.IsEmpty())
		{
			m_CustomNames.Remove(saveKey);
		}
		else
		{
			CustomNameEntry entry = new CustomNameEntry();
			entry.m_sCustomName = customName;
			entry.m_iLastUpdated = System.GetUnixTime();
			entry.m_sLastPlayerName = GetGame().GetPlayerManager().GetPlayerName(playerId);
			m_CustomNames.Set(saveKey, entry);
		}

		SaveCustomNames();
		return true;
	}

	//------------------------------------------------------------------------------------------------
	//! Look up the name saved for a connected player (server only). Names are saved under the
	//! identity id, which the backend supplies some time after the player connects.
	//! \param allowFallbackKey while there is no identity id, also look under the fallback key
	//! \param[out] isFinal true once the identity id is known, so asking again cannot change the answer
	//! \return the saved name, or an empty string
	string FindSavedName(int playerId, bool allowFallbackKey, out bool isFinal)
	{
		string identityId = GetGame().GetBackendApi().GetPlayerIdentityId(playerId);
		isFinal = !identityId.IsEmpty();
		if (isFinal)
			return GetCustomNameByUID(identityId);

		if (!allowFallbackKey)
			return "";

		return GetCustomNameByUID(GetFallbackKey(playerId));
	}

	//------------------------------------------------------------------------------------------------
	//! Key for a player with no identity id: sessions without a backend (Workbench, offline
	//! hosting), or the first moments after connecting. It only matches again if the player has
	//! the same player id and platform name next time.
	//! \return empty while the platform name is not known yet
	protected string GetFallbackKey(int playerId)
	{
		string playerName = GetGame().GetPlayerManager().GetPlayerName(playerId);
		if (playerName.IsEmpty())
			return "";

		return string.Format("FALLBACK_%1_%2", playerId, playerName.Hash());
	}

	//------------------------------------------------------------------------------------------------
	//! \return the session names table itself (not a copy), for replication to joining clients
	map<int, string> GetSessionNames()
	{
		return m_mSessionNames;
	}

	//------------------------------------------------------------------------------------------------
	void ClearSessionNames()
	{
		m_mSessionNames.Clear();
	}

	//------------------------------------------------------------------------------------------------
	//! Length limits, no space at either end, and a character denylist. A denylist on purpose:
	//! any-language names pass and only ASCII that breaks the save file or the UI's rich text is
	//! refused. Do not index into the name; multibyte characters make Get() unreliable.
	bool ValidateCustomName(string name)
	{
		int len = name.Length();
		if (len < NAME_MIN_LENGTH || len > NAME_MAX_LENGTH)
			return false;

		if (name.StartsWith(" ") || name.EndsWith(" "))
			return false;

		if (name.Contains("\"") || name.Contains("\\"))
			return false;

		if (name.Contains("\n") || name.Contains("\r") || name.Contains("\t"))
			return false;

		string forbidden = "!#$%&()*+,/:;<=>?@[]^`{|}~";
		for (int i = 0; i < forbidden.Length(); i++)
		{
			if (name.Contains(forbidden.Get(i)))
				return false;
		}

		return true;
	}

	//------------------------------------------------------------------------------------------------
	//! \return false if the file exists but could not be opened
	protected bool LoadCustomNames()
	{
		if (!FileIO.FileExists(SAVE_FILE_PATH))
		{
			Print(string.Format("[CustomNames] No saved names at %1, starting empty", SAVE_FILE_PATH));
			return true;
		}

		FileHandle file = FileIO.OpenFile(SAVE_FILE_PATH, FileMode.READ);
		if (!file)
		{
			Print(string.Format("[CustomNames] Cannot read %1, names will not be restored or saved", SAVE_FILE_PATH), LogLevel.ERROR);
			return false;
		}

		ParseCustomNamesJsonFromFile(file);
		file.Close();

		Print(string.Format("[CustomNames] Loaded %1 saved names from %2", m_CustomNames.Count(), SAVE_FILE_PATH));
		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected void SaveCustomNames()
	{
		FileHandle file = FileIO.OpenFile(SAVE_FILE_PATH, FileMode.WRITE);
		if (!file)
		{
			// WRITE does not always create a missing file; APPEND does. Create it, then reopen to overwrite.
			file = FileIO.OpenFile(SAVE_FILE_PATH, FileMode.APPEND);
			if (file)
			{
				file.Close();
				file = FileIO.OpenFile(SAVE_FILE_PATH, FileMode.WRITE);
			}
		}

		if (!file)
		{
			Print(string.Format("[CustomNames] Cannot write %1, name changes will not survive a restart", SAVE_FILE_PATH), LogLevel.ERROR);
			return;
		}

		WriteCustomNamesJsonToFile(file);
		file.Close();
	}

	//------------------------------------------------------------------------------------------------
	//! Platform names are not validated by us, so strip what would break the line-based reader below
	protected string SanitizeForStorage(string value)
	{
		string clean = value;
		clean.Replace("\\", "");
		clean.Replace("\"", "");
		clean.Replace("\n", "");
		clean.Replace("\r", "");
		clean.Replace("\t", "");
		return clean;
	}

	//------------------------------------------------------------------------------------------------
	protected void WriteCustomNamesJsonToFile(FileHandle file)
	{
		int count = 0;
		int total = m_CustomNames.Count();

		file.WriteLine("{");

		foreach (string playerUID, CustomNameEntry entry : m_CustomNames)
		{
			count++;
			file.WriteLine(string.Format("  \"%1\": {", playerUID));
			file.WriteLine(string.Format("    \"customName\": \"%1\",", SanitizeForStorage(entry.m_sCustomName)));
			file.WriteLine(string.Format("    \"lastUpdated\": %1,", entry.m_iLastUpdated));
			file.WriteLine(string.Format("    \"lastPlayerName\": \"%1\"", SanitizeForStorage(entry.m_sLastPlayerName)));

			if (count < total)
				file.WriteLine("  },");
			else
				file.WriteLine("  }");
		}

		file.WriteLine("}");
	}

	//------------------------------------------------------------------------------------------------
	//! Reads only the layout WriteCustomNamesJsonToFile produces: one key per line. Entries saved
	//! with an empty name (older versions wrote those on resetname) are dropped.
	protected void ParseCustomNamesJsonFromFile(FileHandle file)
	{
		string currentUID;
		CustomNameEntry currentEntry;
		string line;

		while (file.ReadLine(line) != -1)
		{
			if (line.Contains("\"customName\""))
			{
				if (currentEntry)
					currentEntry.m_sCustomName = ExtractJsonStringValue(line);
			}
			else if (line.Contains("\"lastUpdated\""))
			{
				if (currentEntry)
					currentEntry.m_iLastUpdated = ExtractJsonNumberValue(line).ToInt();
			}
			else if (line.Contains("\"lastPlayerName\""))
			{
				if (currentEntry)
					currentEntry.m_sLastPlayerName = ExtractJsonStringValue(line);
			}
			else if (line.Contains("\": "))
			{
				// Any other quoted key opens a new entry: "<identity id>": {
				currentUID = ExtractJsonKey(line);
				currentEntry = null;
				if (!currentUID.IsEmpty())
				{
					currentEntry = new CustomNameEntry();
					m_CustomNames.Set(currentUID, currentEntry);
				}
			}
		}

		array<string> emptyUIDs = {};
		foreach (string playerUID, CustomNameEntry entry : m_CustomNames)
		{
			if (entry.m_sCustomName.IsEmpty())
				emptyUIDs.Insert(playerUID);
		}

		foreach (string emptyUID : emptyUIDs)
		{
			m_CustomNames.Remove(emptyUID);
		}
	}

	//------------------------------------------------------------------------------------------------
	//! \return the text between the first pair of quotes on the line
	protected string ExtractJsonKey(string line)
	{
		int firstQuote = line.IndexOf("\"");
		if (firstQuote < 0)
			return "";

		string afterFirstQuote = line.Substring(firstQuote + 1, line.Length() - firstQuote - 1);
		int secondQuote = afterFirstQuote.IndexOf("\"");
		if (secondQuote < 0)
			return "";

		return afterFirstQuote.Substring(0, secondQuote);
	}

	//------------------------------------------------------------------------------------------------
	//! \return the quoted value after the colon
	protected string ExtractJsonStringValue(string line)
	{
		int colonPos = line.IndexOf(":");
		if (colonPos < 0)
			return "";

		return ExtractJsonKey(line.Substring(colonPos, line.Length() - colonPos));
	}

	//------------------------------------------------------------------------------------------------
	//! \return the unquoted value after the colon, without the trailing comma
	protected string ExtractJsonNumberValue(string line)
	{
		int colonPos = line.IndexOf(":");
		if (colonPos < 0)
			return "0";

		string value = line.Substring(colonPos + 1, line.Length() - colonPos - 1);
		value.Replace(",", "");
		value.TrimInPlace();
		return value;
	}
}
