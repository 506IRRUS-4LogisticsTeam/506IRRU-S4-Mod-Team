//------------------------------------------------------------------------------------------------
modded class SCR_ChatComponent : BaseChatComponent
{
	//------------------------------------------------------------------------------------------------
	//! Bare-word name commands no longer execute - by the time this runs the
	//! message has already broadcast to every client, so executing here trained
	//! users into leaking their commands. Swallow locally and teach the prefix.
	override void OnNewMessage(string msg, int channelId, int senderId)
	{
		PlayerController localPlayerController = GetGame().GetPlayerController();
		if (localPlayerController && senderId > 0 && senderId == localPlayerController.GetPlayerId() && IRRU_IsCustomNameCommand(msg))
		{
			ShowMessage(string.Format("Name commands moved: use %1setname <YourName>, %1resetname or %1myname",
				SCR_ChatPanelManager.CHAT_COMMAND_CHARACTER));
			return;
		}

		super.OnNewMessage(msg, channelId, senderId);
	}

	//------------------------------------------------------------------------------------------------
	protected bool IRRU_IsCustomNameCommand(string msg)
	{
		string command = msg.Trim();
		command.ToLower();

		return command.StartsWith("setname ") || command == "resetname" || command == "myname";
	}

	//------------------------------------------------------------------------------------------------
	//! Local player asks for a new name. The name is checked here only to answer at once; the
	//! server checks it again.
	void IRRU_RequestSetName(string newName)
	{
		if (!CustomNamesManager.GetInstance().ValidateCustomName(newName))
		{
			ShowMessage(string.Format("Invalid name: %1", newName));
			return;
		}

		Rpc(RpcAsk_IRRU_SetCustomName, newName);
		ShowMessage(string.Format("Name set to: %1", newName));
	}

	//------------------------------------------------------------------------------------------------
	//! Local player asks to go back to their platform name
	void IRRU_RequestResetName()
	{
		Rpc(RpcAsk_IRRU_SetCustomName, "");
		ShowMessage("Name reset to default");
	}

	//------------------------------------------------------------------------------------------------
	void IRRU_ShowMyName()
	{
		string currentName = CustomNamesManager.GetInstance().GetCustomName(GetGame().GetPlayerController().GetPlayerId());
		if (currentName.IsEmpty())
			ShowMessage("You have no custom name set");
		else
			ShowMessage(string.Format("Your current name: %1", currentName));
	}

	//------------------------------------------------------------------------------------------------
	//! \param customName empty clears the name
	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	protected void RpcAsk_IRRU_SetCustomName(string customName)
	{
		// This component sits on the sender's own player controller, so the server reads who is
		// asking from there. A player id passed as an argument could name anyone.
		PlayerController sender = PlayerController.Cast(GetOwner());
		if (!sender)
			return;

		CustomNamesNetworkEntity network = CustomNamesNetworkEntity.Get();
		if (!network)
		{
			Print("[CustomNames] Game mode has no CustomNamesNetworkEntity component, name change dropped", LogLevel.WARNING);
			return;
		}

		network.ServerSetCustomName(sender.GetPlayerId(), customName);
	}
}
