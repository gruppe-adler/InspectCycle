//------------------------------------------------------------------------------------------------
//! Control hint condition: the player inspects something with interaction points to step through
[BaseContainerProps()]
class GIC_CanCycleCondition : SCR_AvailableActionCondition
{
	//------------------------------------------------------------------------------------------------
	override bool IsAvailable(notnull SCR_AvailableActionsConditionData data)
	{
		PlayerController playerController = GetGame().GetPlayerController();
		if (!playerController)
			return GetReturnResult(false);

		SCR_InteractionHandlerComponent handler = SCR_InteractionHandlerComponent.Cast(playerController.FindComponent(SCR_InteractionHandlerComponent));
		return GetReturnResult(handler && handler.GIC_CanCycle());
	}
}
