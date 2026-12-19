//------------------------------------------------------------------------------------------------
//! Custom name chat commands via the game's native command system
//! (SCR_ChatPanelManager invokers): prefixed commands dispatch locally on the
//! typing client and are never transmitted to other players. Bare-word typing
//! (setname/resetname/myname) is intercepted by the chat component only to
//! hint at the prefixed form - it no longer executes.
//------------------------------------------------------------------------------------------------
class IRRU_CustomNamesChatCommands
{
	protected static const int REGISTER_RETRY_MS = 1000;
	protected static const int REGISTER_MAX_TRIES = 30;

	private static ref IRRU_CustomNamesChatCommands s_Instance;

	protected bool m_bRegistered = false;
	protected int m_iTries = 0;

	//------------------------------------------------------------------------------------------------
	static void EnsureRegistered()
	{
		if (!s_Instance)
			s_Instance = new IRRU_CustomNamesChatCommands();

		s_Instance.Register();
	}

	//------------------------------------------------------------------------------------------------
	protected void Register()
	{
		if (m_bRegistered)
			return;

		SCR_ChatPanelManager manager = SCR_ChatPanelManager.GetInstance();
		if (!manager || !GetGame().GetPlayerController())
		{
			m_iTries++;
			if (m_iTries < REGISTER_MAX_TRIES)
				GetGame().GetCallqueue().CallLater(Register, REGISTER_RETRY_MS, false);
			else
				Print("[CustomNames] Chat command registration gave up - prefixed name commands unavailable", LogLevel.WARNING);
			return;
		}

		m_bRegistered = true;
		manager.GetCommandInvoker("setname").Insert(OnSetNameCommand);
		manager.GetCommandInvoker("resetname").Insert(OnResetNameCommand);
		manager.GetCommandInvoker("myname").Insert(OnMyNameCommand);

		Print(string.Format("[CustomNames] Chat commands registered - prefix character is '%1' (e.g. %1setname <YourName>)",
			SCR_ChatPanelManager.CHAT_COMMAND_CHARACTER));
	}

	//------------------------------------------------------------------------------------------------
	//! \param data the text after the command; the chat panel has already trimmed it
	protected void OnSetNameCommand(SCR_ChatPanel panel, string data)
	{
		if (data.IsEmpty())
		{
			Feedback(string.Format("Usage: %1setname <YourName>", SCR_ChatPanelManager.CHAT_COMMAND_CHARACTER));
			return;
		}

		SCR_ChatComponent chatComponent = GetLocalChatComponent();
		if (chatComponent)
			chatComponent.IRRU_RequestSetName(data);
	}

	//------------------------------------------------------------------------------------------------
	protected void OnResetNameCommand(SCR_ChatPanel panel, string data)
	{
		SCR_ChatComponent chatComponent = GetLocalChatComponent();
		if (chatComponent)
			chatComponent.IRRU_RequestResetName();
	}

	//------------------------------------------------------------------------------------------------
	protected void OnMyNameCommand(SCR_ChatPanel panel, string data)
	{
		SCR_ChatComponent chatComponent = GetLocalChatComponent();
		if (chatComponent)
			chatComponent.IRRU_ShowMyName();
	}

	//------------------------------------------------------------------------------------------------
	//! The requests go through the chat component because it sits on the local player controller,
	//! which is what lets the server tell who is asking.
	protected SCR_ChatComponent GetLocalChatComponent()
	{
		PlayerController playerController = GetGame().GetPlayerController();
		if (!playerController)
			return null;

		return SCR_ChatComponent.Cast(playerController.FindComponent(SCR_ChatComponent));
	}

	//------------------------------------------------------------------------------------------------
	protected void Feedback(string message)
	{
		SCR_ChatComponent chatComponent = GetLocalChatComponent();
		if (chatComponent)
			chatComponent.ShowMessage(message);
	}
}
