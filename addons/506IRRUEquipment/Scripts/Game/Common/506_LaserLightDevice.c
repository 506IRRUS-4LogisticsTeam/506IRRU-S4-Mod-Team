modded class RHS_LightDevice
{
	protected float REFLECTOR_EFFICENCY = 1.055;
	protected float angleStep;
	float setAngle;

	void ConeAngleIncrease()
	{
		RHS_LightEntity whiteLightSpill = m_aLightEntities[m_mLightEntityTypeMap.Get(10)];
		RHS_LightEntity whiteLightSpot = m_aLightEntities[m_mLightEntityTypeMap.Get(3)];
		RHS_LightEntity irIlluminatorLow = m_aLightEntities[m_mLightEntityTypeMap.Get(9)];
		RHS_LightEntity irIlluminatorHigh = m_aLightEntities[m_mLightEntityTypeMap.Get(8)];
		RHS_LightEntity other = m_aLightEntities[m_mLightEntityTypeMap.Get(4)];

		if (other && other.GetConeAngle() > 60 && other.GetConeAngle() < 80)
			return;

		if (whiteLightSpill)
		{
			REFLECTOR_EFFICENCY = 1.010;
			angleStep = 15;
			if (whiteLightSpill.GetConeAngle() + angleStep > whiteLightSpill.m_fMaxConeAngle + 0.1)
				return;

			setAngle = whiteLightSpill.GetConeAngle() + angleStep;
			whiteLightSpill.SetCurrentConeAngle(setAngle, REFLECTOR_EFFICENCY);
			if (m_CharacterRpcManager)
				m_CharacterRpcManager.AskAuthorityToSyncWLightSpillAngle(this, setAngle);
		}

		if (whiteLightSpot)
		{
			REFLECTOR_EFFICENCY = 1.055;
			angleStep = 5;
			if (whiteLightSpot.GetConeAngle() + angleStep > whiteLightSpot.m_fMaxConeAngle + 0.1)
				return;

			setAngle = whiteLightSpot.GetConeAngle() + angleStep;
			whiteLightSpot.SetCurrentConeAngle(setAngle, REFLECTOR_EFFICENCY);
			if (m_CharacterRpcManager)
				m_CharacterRpcManager.AskAuthorityToSyncWLightSpotAngle(this, setAngle);
		}

		if (irIlluminatorLow)
		{
			REFLECTOR_EFFICENCY = 1.055;
			angleStep = 5;
			if (irIlluminatorLow.GetConeAngle() + angleStep > irIlluminatorLow.m_fMaxConeAngle + 0.1)
				return;

			setAngle = irIlluminatorLow.GetConeAngle() + angleStep;
			irIlluminatorLow.SetCurrentConeAngle(setAngle, REFLECTOR_EFFICENCY);
			if (m_CharacterRpcManager)
				m_CharacterRpcManager.AskAuthorityToSyncIRLowSpotAngle(this, setAngle);
		}

		if (irIlluminatorHigh)
		{
			REFLECTOR_EFFICENCY = 1.055;
			angleStep = 5;
			if (irIlluminatorHigh.GetConeAngle() + angleStep > irIlluminatorHigh.m_fMaxConeAngle + 0.1)
				return;

			setAngle = irIlluminatorHigh.GetConeAngle() + angleStep;
			irIlluminatorHigh.SetCurrentConeAngle(setAngle, REFLECTOR_EFFICENCY);
			if (m_CharacterRpcManager)
				m_CharacterRpcManager.AskAuthorityToSyncIRHighSpotAngle(this, setAngle);
		}
	}

	void ConeAngleDecrease()
	{
		RHS_LightEntity whiteLightSpill = m_aLightEntities[m_mLightEntityTypeMap.Get(10)];
		RHS_LightEntity whiteLightSpot = m_aLightEntities[m_mLightEntityTypeMap.Get(3)];
		RHS_LightEntity irIlluminatorLow = m_aLightEntities[m_mLightEntityTypeMap.Get(9)];
		RHS_LightEntity irIlluminatorHigh = m_aLightEntities[m_mLightEntityTypeMap.Get(8)];
		RHS_LightEntity other = m_aLightEntities[m_mLightEntityTypeMap.Get(4)];

		if (other && other.GetConeAngle() > 60 && other.GetConeAngle() < 80)
			return;

		if (whiteLightSpill)
		{
			REFLECTOR_EFFICENCY = 1.010;
			angleStep = 15;
			if (whiteLightSpill.GetConeAngle() - angleStep < whiteLightSpill.m_fMinConeAngle - 0.1)
				return;

			setAngle = whiteLightSpill.GetConeAngle() - angleStep;
			whiteLightSpill.SetCurrentConeAngle(setAngle, REFLECTOR_EFFICENCY);
			if (m_CharacterRpcManager)
				m_CharacterRpcManager.AskAuthorityToSyncWLightSpillAngle(this, setAngle);
		}

		if (whiteLightSpot)
		{
			REFLECTOR_EFFICENCY = 1.055;
			angleStep = 5;
			if (whiteLightSpot.GetConeAngle() - angleStep < whiteLightSpot.m_fMinConeAngle - 0.1)
				return;

			setAngle = whiteLightSpot.GetConeAngle() - angleStep;
			whiteLightSpot.SetCurrentConeAngle(setAngle, REFLECTOR_EFFICENCY);
			if (m_CharacterRpcManager)
				m_CharacterRpcManager.AskAuthorityToSyncWLightSpotAngle(this, setAngle);
		}

		if (irIlluminatorLow)
		{
			REFLECTOR_EFFICENCY = 1.055;
			angleStep = 5;
			if (irIlluminatorLow.GetConeAngle() - angleStep < irIlluminatorLow.m_fMinConeAngle - 0.1)
				return;

			setAngle = irIlluminatorLow.GetConeAngle() - angleStep;
			irIlluminatorLow.SetCurrentConeAngle(setAngle, REFLECTOR_EFFICENCY);
			if (m_CharacterRpcManager)
				m_CharacterRpcManager.AskAuthorityToSyncIRLowSpotAngle(this, setAngle);
		}

		if (irIlluminatorHigh)
		{
			REFLECTOR_EFFICENCY = 1.055;
			angleStep = 5;
			if (irIlluminatorHigh.GetConeAngle() - angleStep < irIlluminatorHigh.m_fMinConeAngle - 0.1)
				return;

			setAngle = irIlluminatorHigh.GetConeAngle() - angleStep;
			irIlluminatorHigh.SetCurrentConeAngle(setAngle, REFLECTOR_EFFICENCY);
			if (m_CharacterRpcManager)
				m_CharacterRpcManager.AskAuthorityToSyncIRHighSpotAngle(this, setAngle);
		}
	}

	void AuthoritySyncWLightSpillAngle(float pNewAngle)
	{
		Rpc(RpcDo_SyncWLightSpillAngle, pNewAngle);
		RpcDo_SyncWLightSpillAngle(pNewAngle);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Broadcast)]
	void RpcDo_SyncWLightSpillAngle(float pNewAngle)
	{
		RHS_LightEntity whiteLightSpill = m_aLightEntities[m_mLightEntityTypeMap.Get(10)];
		if (!whiteLightSpill)
			return;

		REFLECTOR_EFFICENCY = 1.010;
		whiteLightSpill.SetCurrentConeAngle(pNewAngle, REFLECTOR_EFFICENCY);
	}

	void AuthoritySyncWLightSpotAngle(float pNewAngle)
	{
		Rpc(RpcDo_SyncWLightSpotAngle, pNewAngle);
		RpcDo_SyncWLightSpotAngle(pNewAngle);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Broadcast)]
	void RpcDo_SyncWLightSpotAngle(float pNewAngle)
	{
		RHS_LightEntity whiteLightSpot = m_aLightEntities[m_mLightEntityTypeMap.Get(3)];
		if (!whiteLightSpot)
			return;

		REFLECTOR_EFFICENCY = 1.055;
		whiteLightSpot.SetCurrentConeAngle(pNewAngle, REFLECTOR_EFFICENCY);
	}

	void AuthoritySyncIRLowSpotAngle(float pNewAngle)
	{
		Rpc(RpcDo_SyncIRLowSpotAngle, pNewAngle);
		RpcDo_SyncIRLowSpotAngle(pNewAngle);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Broadcast)]
	void RpcDo_SyncIRLowSpotAngle(float pNewAngle)
	{
		RHS_LightEntity irIlluminatorLow = m_aLightEntities[m_mLightEntityTypeMap.Get(9)];
		if (!irIlluminatorLow)
			return;

		REFLECTOR_EFFICENCY = 1.055;
		irIlluminatorLow.SetCurrentConeAngle(pNewAngle, REFLECTOR_EFFICENCY);
	}

	void AuthoritySyncIRHighSpotAngle(float pNewAngle)
	{
		Rpc(RpcDo_SyncIRHighSpotAngle, pNewAngle);
		RpcDo_SyncIRHighSpotAngle(pNewAngle);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Broadcast)]
	void RpcDo_SyncIRHighSpotAngle(float pNewAngle)
	{
		RHS_LightEntity irIlluminatorHigh = m_aLightEntities[m_mLightEntityTypeMap.Get(8)];
		if (!irIlluminatorHigh)
			return;

		REFLECTOR_EFFICENCY = 1.055;
		irIlluminatorHigh.SetCurrentConeAngle(pNewAngle, REFLECTOR_EFFICENCY);
	}

	override protected void SetActionListeners()
	{
		super.SetActionListeners();

		InputManager inputMgr = GetGame().GetInputManager();
		if (!inputMgr)
			return;

		inputMgr.AddActionListener("LBT_RHS_LightDeviceCAInc", EActionTrigger.DOWN, ConeAngleIncrease);
		inputMgr.AddActionListener("LBT_RHS_LightDeviceCADec", EActionTrigger.DOWN, ConeAngleDecrease);
	}

	override protected void RemoveActionListeners()
	{
		super.RemoveActionListeners();

		InputManager inputMgr = GetGame().GetInputManager();
		if (!inputMgr)
			return;

		inputMgr.RemoveActionListener("LBT_RHS_LightDeviceCAInc", EActionTrigger.DOWN, ConeAngleIncrease);
		inputMgr.RemoveActionListener("LBT_RHS_LightDeviceCADec", EActionTrigger.DOWN, ConeAngleDecrease);
	}
}
