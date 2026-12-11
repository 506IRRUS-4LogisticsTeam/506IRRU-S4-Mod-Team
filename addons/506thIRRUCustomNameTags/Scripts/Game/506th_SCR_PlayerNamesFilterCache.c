//------------------------------------------------------------------------------------------------
//! Vanilla UI asks this cache for nearly every player name it shows (scoreboard, chat, VON display,
//! name tags, notifications, group and deploy menus, map markers, editor), so this one override
//! covers them. A few task and group-settings screens read PlayerManager directly and still show
//! the platform name.
modded class SCR_PlayerNamesFilterCache
{
	//------------------------------------------------------------------------------------------------
	override string GetPlayerDisplayName(int playerId)
	{
		string customName = CustomNamesManager.GetInstance().GetCustomName(playerId);
		if (!customName.IsEmpty())
			return customName;

		return super.GetPlayerDisplayName(playerId);
	}
}
