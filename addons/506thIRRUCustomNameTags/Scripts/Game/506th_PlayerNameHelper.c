//------------------------------------------------------------------------------------------------
//! Name resolution for other mods: custom name first, platform name otherwise.
//! Works on the server and on clients.
class IRRU_PlayerNameHelper
{
	//------------------------------------------------------------------------------------------------
	//! \return the name to show for a player, or an empty string if the player is unknown
	static string GetPlayerDisplayName(int playerId)
	{
		string customName = CustomNamesManager.GetInstance().GetCustomName(playerId);
		if (!customName.IsEmpty())
			return customName;

		// Other mods may call this from a menu, where there is no player manager
		PlayerManager playerManager = GetGame().GetPlayerManager();
		if (!playerManager)
			return "";

		return playerManager.GetPlayerName(playerId);
	}

	//------------------------------------------------------------------------------------------------
	static bool HasCustomName(int playerId)
	{
		return !CustomNamesManager.GetInstance().GetCustomName(playerId).IsEmpty();
	}
}
