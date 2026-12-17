modded class RHS_RpcManager
{
	void AskAuthorityToSyncWLightSpillAngle(RHS_LightDevice pLightDeviceComp, float pNewAngle)
	{
		RplId id = Replication.FindId(pLightDeviceComp);
		if (!id || !id.IsValid())
			return;

		Rpc(RpcAsk_SyncWLightSpillAngle, id, pNewAngle);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	void RpcAsk_SyncWLightSpillAngle(RplId id, float pNewAngle)
	{
		RHS_LightDevice lightDevice = RHS_LightDevice.Cast(Replication.FindItem(id));
		if (!lightDevice)
			return;

		lightDevice.AuthoritySyncWLightSpillAngle(pNewAngle);
	}

	void AskAuthorityToSyncWLightSpotAngle(RHS_LightDevice pLightDeviceComp, float pNewAngle)
	{
		RplId id = Replication.FindId(pLightDeviceComp);
		if (!id || !id.IsValid())
			return;

		Rpc(RpcAsk_SyncWLightSpotAngle, id, pNewAngle);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	void RpcAsk_SyncWLightSpotAngle(RplId id, float pNewAngle)
	{
		RHS_LightDevice lightDevice = RHS_LightDevice.Cast(Replication.FindItem(id));
		if (!lightDevice)
			return;

		lightDevice.AuthoritySyncWLightSpotAngle(pNewAngle);
	}

	void AskAuthorityToSyncIRLowSpotAngle(RHS_LightDevice pLightDeviceComp, float pNewAngle)
	{
		RplId id = Replication.FindId(pLightDeviceComp);
		if (!id || !id.IsValid())
			return;

		Rpc(RpcAsk_SyncIRLowSpotAngle, id, pNewAngle);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	void RpcAsk_SyncIRLowSpotAngle(RplId id, float pNewAngle)
	{
		RHS_LightDevice lightDevice = RHS_LightDevice.Cast(Replication.FindItem(id));
		if (!lightDevice)
			return;

		lightDevice.AuthoritySyncIRLowSpotAngle(pNewAngle);
	}

	void AskAuthorityToSyncIRHighSpotAngle(RHS_LightDevice pLightDeviceComp, float pNewAngle)
	{
		RplId id = Replication.FindId(pLightDeviceComp);
		if (!id || !id.IsValid())
			return;

		Rpc(RpcAsk_SyncIRHighSpotAngle, id, pNewAngle);
	}

	[RplRpc(RplChannel.Reliable, RplRcver.Server)]
	void RpcAsk_SyncIRHighSpotAngle(RplId id, float pNewAngle)
	{
		RHS_LightDevice lightDevice = RHS_LightDevice.Cast(Replication.FindItem(id));
		if (!lightDevice)
			return;

		lightDevice.AuthoritySyncIRHighSpotAngle(pNewAngle);
	}
}
