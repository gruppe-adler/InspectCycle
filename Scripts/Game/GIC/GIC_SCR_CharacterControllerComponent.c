//------------------------------------------------------------------------------------------------
//! Turns the view to the interaction point that was selected with GIC_NextPoint or GIC_PreviousPoint
modded class SCR_CharacterControllerComponent
{
	// The engine closes this share of the remaining angle per second. It overshoots if the share per frame gets above 1.
	protected static const float GIC_LOOK_RATE = 8;
	protected static const float GIC_LOOK_MAX_PER_FRAME = 0.5;
	protected static const float GIC_LOOK_THRESHOLD = 0.1;	//!< about 2 px per frame, ignores jitter
	// The view is always in freelook during inspection, the aim change stays zero
	protected static const ref array<string> GIC_LOOK_ACTIONS = {
		"FreelookUp", "FreelookDown", "FreelookLeft", "FreelookRight",
		"FreelookGamepadUp", "FreelookGamepadDown", "FreelookGamepadLeft", "FreelookGamepadRight"
	};

	//------------------------------------------------------------------------------------------------
	//! \param[out] targetAngles yaw and pitch of the head in radians, relative to the aiming direction
	//! \return rate at which the view turns, 0 to leave it to the player
	protected override float GetInspectTargetLookAt(out vector targetAngles)
	{
		SCR_InteractionHandlerComponent handler = GIC_GetInteractionHandler();
		if (!handler)
			return super.GetInspectTargetLookAt(targetAngles);

		UserActionContext target = handler.GIC_GetTarget();
		if (!target)
			return super.GetInspectTargetLookAt(targetAngles);

		// The player looks around: hand the view back
		if (GIC_IsLookingAround())
		{
			handler.GIC_ClearTarget();
			return 0;
		}

		ChimeraCharacter character = GetCharacter();
		vector viewPoint = character.EyePosition();
		CameraManager cameraManager = GetGame().GetCameraManager();
		if (cameraManager && cameraManager.CurrentCamera())
			viewPoint = cameraManager.CurrentCamera().GetOrigin();

		vector direction = character.VectorToLocal(target.GetOrigin() - viewPoint);
		float yaw = Math.Atan2(direction[0], direction[2]);
		float pitch = Math.Atan2(direction[1], Math.Sqrt(direction[0] * direction[0] + direction[2] * direction[2]));

		vector aiming = GetAimingComponent().GetAimingRotation();
		targetAngles = Vector(yaw - aiming[0] * Math.DEG2RAD, pitch - aiming[1] * Math.DEG2RAD, 0);

		float timeSlice = GetGame().GetWorld().GetTimeSlice();
		if (timeSlice * GIC_LOOK_RATE > GIC_LOOK_MAX_PER_FRAME)
			return GIC_LOOK_MAX_PER_FRAME / timeSlice;

		return GIC_LOOK_RATE;
	}

	//------------------------------------------------------------------------------------------------
	//! \return true if the player moves the view with the mouse or a stick
	protected bool GIC_IsLookingAround()
	{
		InputManager inputManager = GetGame().GetInputManager();
		foreach (string action : GIC_LOOK_ACTIONS)
		{
			if (Math.AbsFloat(inputManager.GetActionValue(action)) > GIC_LOOK_THRESHOLD)
				return true;
		}

		return false;
	}

	//------------------------------------------------------------------------------------------------
	//! \return the interaction handler if this is the character of the local player
	protected SCR_InteractionHandlerComponent GIC_GetInteractionHandler()
	{
		PlayerController playerController = GetGame().GetPlayerController();
		if (!playerController || playerController.GetControlledEntity() != GetOwner())
			return null;

		return SCR_InteractionHandlerComponent.Cast(playerController.FindComponent(SCR_InteractionHandlerComponent));
	}
}
