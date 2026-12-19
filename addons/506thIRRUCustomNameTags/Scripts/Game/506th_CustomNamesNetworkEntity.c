//------------------------------------------------------------------------------------------------
class CustomNamesNetworkEntityClass : SCR_BaseGameModeComponentClass
{
}

//------------------------------------------------------------------------------------------------
//! Game mode component that carries custom names from the server to clients.
//! A client that joins gets the whole table with the game mode's replicated state
//! (RplSave/RplLoad), so nothing has to be timed around how long the join takes. Changes after
//! that go out as one broadcast per name.
class CustomNamesNetworkEntity : SCR_BaseGameModeComponent
{
	protected static const int IDENTITY_RETRY_MS = 1000;
	protected static const int IDENTITY_MAX_TRIES = 30;
	//! Attempt from which a player with no identity id yet is also looked up under the fallback key.
	//! Not the first one: that key needs the platform name, which is not known the moment they connect.
	protected static const int FALLBACK_KEY_FROM_TRY = 3;

	protected static CustomNamesNetworkEntity s_Instance;

	//------------------------------------------------------------------------------------------------
	static CustomNamesNetworkEntity Get()
	{
		return s_Instance;
	}

	//------------------------------------------------------------------------------------------------
	override void OnPostInit(IEntity owner)
	{
		super.OnPostInit(owner);

		s_Instance = this;

		// The manager is a static and can outlive a mission. Player ids start over in the next one,
		// so the server drops last mission's names here; clients replace theirs in RplLoad.
		if (Replication.IsServer())
			CustomNamesManager.GetInstance().ClearSessionNames();
	}

	//------------------------------------------------------------------------------------------------
	override bool RplSave(ScriptBitWriter writer)
	{
		map<int, string> sessionNames = CustomNamesManager.GetInstance().GetSessionNames();

		writer.WriteInt(sessionNames.Count());
		foreach (int playerId, string customName : sessionNames)
		{
			writer.WriteInt(playerId);
			writer.WriteString(customName);
		}

		return true;
	}

	//------------------------------------------------------------------------------------------------
	override bool RplLoad(ScriptBitReader reader)
	{
		CustomNamesManager manager = CustomNamesManager.GetInstance();
		manager.ClearSessionNames();

		int count;
		if (!reader.ReadInt(count))
			return false;

		for (int i = 0; i < count; i++)
		{
			int playerId;
			string customName;
			if (!reader.ReadInt(playerId) || !reader.ReadString(customName))
				return false;

			manager.UpdateCustomNameLocal(playerId, customName);
		}

		return true;
	}

	//------------------------------------------------------------------------------------------------
	//! Server only. The identity id that saved names are keyed by is usually not there yet, so poll.
	override void OnPlayerConnected(int playerId)
	{
		super.OnPlayerConnected(playerId);

		PollSavedName(playerId, 1);
	}

	//------------------------------------------------------------------------------------------------
	//! Audit is done: if this player gets an identity id at all, it is known now.
	//! Covers one that arrives after the poll has given up.
	override void OnPlayerAuditSuccess(int playerId)
	{
		super.OnPlayerAuditSuccess(playerId);

		if (Replication.IsServer())
			TryRestoreSavedName(playerId, false);
	}

	//------------------------------------------------------------------------------------------------
	protected void PollSavedName(int playerId, int attempt)
	{
		if (TryRestoreSavedName(playerId, attempt >= FALLBACK_KEY_FROM_TRY))
			return;

		if (attempt < IDENTITY_MAX_TRIES)
			GetGame().GetCallqueue().CallLater(PollSavedName, IDENTITY_RETRY_MS, false, playerId, attempt + 1);
	}

	//------------------------------------------------------------------------------------------------
	//! Give a connected player the name saved for them and tell every client.
	//! \return true when there is nothing left to wait for
	protected bool TryRestoreSavedName(int playerId, bool allowFallbackKey)
	{
		CustomNamesManager manager = CustomNamesManager.GetInstance();

		// Already named this session (restored earlier, or they set a new one): leave it alone
		if (!manager.GetCustomName(playerId).IsEmpty())
			return true;

		bool isFinal;
		string customName = manager.FindSavedName(playerId, allowFallbackKey, isFinal);
		if (customName.IsEmpty())
			return isFinal;

		manager.UpdateCustomNameLocal(playerId, customName);
		Rpc(RpcAll_UpdateCustomName, playerId, customName);
		return true;
	}

	//------------------------------------------------------------------------------------------------
	//! Server: apply a name change and tell every client.
	//! \param playerId must come from the server's own knowledge of who is asking, never from the client
	//! \param customName empty clears the name
	void ServerSetCustomName(int playerId, string customName)
	{
		if (!CustomNamesManager.GetInstance().SetCustomName(playerId, customName))
		{
			Print(string.Format("[CustomNames] Rejected name '%1' from player %2", customName, playerId), LogLevel.WARNING);
			return;
		}

		Rpc(RpcAll_UpdateCustomName, playerId, customName);
	}

	//------------------------------------------------------------------------------------------------
	[RplRpc(RplChannel.Reliable, RplRcver.Broadcast)]
	protected void RpcAll_UpdateCustomName(int playerId, string customName)
	{
		CustomNamesManager.GetInstance().UpdateCustomNameLocal(playerId, customName);
	}
}
