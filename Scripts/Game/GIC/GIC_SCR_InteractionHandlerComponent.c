//------------------------------------------------------------------------------------------------
//! Steps through the interaction points of an inspected item (magazine, fire mode, muzzle, optic, ...).
//!
//! The engine selects the point closest to a reference point, in vanilla the center of the view on the item.
//! While a point is targeted, the reference point is the targeted point and SCR_CharacterControllerComponent
//! turns the view to it. The target is dropped when the player looks around or the point disappears.
//! Everything here is local to the player.
modded class SCR_InteractionHandlerComponent
{
	protected static const string GIC_ACTION_NEXT = "GIC_NextPoint";
	protected static const string GIC_ACTION_PREVIOUS = "GIC_PreviousPoint";

	// Contexts must not be kept (see GetNearbyAvailableContextList), so remember where to find the target
	protected IEntity m_GIC_TargetEntity;
	protected int m_iGIC_TargetIndex = -1;
	protected ref array<IEntity> m_aGIC_TargetOnly = {};

	//------------------------------------------------------------------------------------------------
	//! \return the targeted interaction point or null
	UserActionContext GIC_GetTarget()
	{
		if (!m_GIC_TargetEntity || !m_aCollectedEntities.Contains(m_GIC_TargetEntity))
			return null;

		ActionsManagerComponent manager = ActionsManagerComponent.Cast(m_GIC_TargetEntity.FindComponent(ActionsManagerComponent));
		if (!manager)
			return null;

		array<UserActionContext> contexts = {};
		manager.GetContextList(contexts);
		if (!contexts.IsIndexValid(m_iGIC_TargetIndex))
			return null;

		return contexts[m_iGIC_TargetIndex];
	}

	//------------------------------------------------------------------------------------------------
	void GIC_ClearTarget()
	{
		m_GIC_TargetEntity = null;
		m_iGIC_TargetIndex = -1;
	}

	//------------------------------------------------------------------------------------------------
	//! \return true if the local player inspects something with an interaction point to step to
	bool GIC_CanCycle()
	{
		array<IEntity> entities = {};
		array<int> indices = {};
		return GIC_CollectPoints(entities, indices) > 0;
	}

	//------------------------------------------------------------------------------------------------
	//! Target the next or previous point. Next goes from the muzzle to the stock, both wrap around.
	//! Continues from the point that is selected right now, no matter how it was selected.
	//! \param[in] step 1 for the next point, -1 for the previous one
	void GIC_TargetStep(int step)
	{
		array<IEntity> entities = {};
		array<int> indices = {};
		int count = GIC_CollectPoints(entities, indices);
		if (count == 0)
		{
			GIC_ClearTarget();
			return;
		}

		UserActionContext current = GIC_GetTarget();
		if (!current)
			current = GetCurrentContext();

		// Without a selected point start at the muzzle or, backwards, at the stock
		int next;
		if (step < 0)
			next = count - 1;

		for (int i = 0; i < count; i++)
		{
			if (current && GIC_GetContext(entities[i], indices[i]) == current)
			{
				next = (i + step + count) % count;
				break;
			}
		}

		m_GIC_TargetEntity = entities[next];
		m_iGIC_TargetIndex = indices[next];
	}

	//------------------------------------------------------------------------------------------------
	protected static UserActionContext GIC_GetContext(notnull IEntity entity, int index)
	{
		ActionsManagerComponent manager = ActionsManagerComponent.Cast(entity.FindComponent(ActionsManagerComponent));
		array<UserActionContext> contexts = {};
		manager.GetContextList(contexts);
		return contexts[index];
	}

	//------------------------------------------------------------------------------------------------
	//! Find all points of the inspected item with an action to show, sorted from the muzzle to the stock
	//! \param[out] entities owner of each point
	//! \param[out] indices index of each point in the context list of its owner
	//! \return number of points
	protected int GIC_CollectPoints(notnull array<IEntity> entities, notnull array<int> indices)
	{
		ChimeraCharacter character = ChimeraCharacter.Cast(m_ControlledEntity);
		if (!character || !character.GetCharacterController())
			return 0;

		IEntity inspected = character.GetCharacterController().GetInspectEntity();
		if (!inspected || !GIC_IsInspecting(character))
			return 0;

		array<float> positions = {};
		array<UserActionContext> contexts = {};
		foreach (IEntity entity : m_aCollectedEntities)
		{
			if (!entity || entities.Contains(entity))
				continue;

			ActionsManagerComponent manager = ActionsManagerComponent.Cast(entity.FindComponent(ActionsManagerComponent));
			if (!manager)
				continue;

			manager.GetContextList(contexts);
			foreach (int index, UserActionContext context : contexts)
			{
				if (!GIC_IsSelectable(context, character))
					continue;

				float position = inspected.CoordToLocal(context.GetOrigin())[2];
				int at;
				while (at < positions.Count() && positions[at] >= position)
				{
					at++;
				}

				positions.InsertAt(position, at);
				entities.InsertAt(entity, at);
				indices.InsertAt(index, at);
			}
		}

		return entities.Count();
	}

	//------------------------------------------------------------------------------------------------
	//! The inspection goes on for a few seconds after the character passes out or dies, that does not count
	protected static bool GIC_IsInspecting(notnull ChimeraCharacter character)
	{
		CharacterControllerComponent controller = character.GetCharacterController();
		return controller && controller.GetInspect() && controller.GetLifeState() == ECharacterLifeState.ALIVE;
	}

	//------------------------------------------------------------------------------------------------
	//! \return true if the point faces the player and has an action to show
	protected static bool GIC_IsSelectable(notnull UserActionContext context, notnull ChimeraCharacter user)
	{
		// E.g. a fire selector on the far side of the weapon
		if (!context.IsOmnidirectional() && !context.IsInVisibilityAngle(user.EyePosition()))
			return false;

		array<BaseUserAction> actions = {};
		context.GetActionsList(actions);
		foreach (BaseUserAction action : actions)
		{
			if (action && action.CanBeShown(user))
				return true;
		}

		return false;
	}

	//------------------------------------------------------------------------------------------------
	override void GetOverrideListReferencePoint(IEntity owner, out vector referencePoint)
	{
		super.GetOverrideListReferencePoint(owner, referencePoint);

		UserActionContext target = GIC_GetTarget();
		if (target)
			referencePoint = target.GetOrigin();
	}

	//------------------------------------------------------------------------------------------------
	//! Points of different parts can overlap (muzzle and bayonet), so offer only the part with the target
	override array<IEntity> GetManualOverrideList(IEntity owner, out vector referencePoint)
	{
		array<IEntity> entities = super.GetManualOverrideList(owner, referencePoint);
		if (!GIC_GetTarget())
			return entities;

		m_aGIC_TargetOnly.Clear();
		m_aGIC_TargetOnly.Insert(m_GIC_TargetEntity);
		return m_aGIC_TargetOnly;
	}

	//------------------------------------------------------------------------------------------------
	protected override void OnPostFrame(IEntity owner, IEntity controlledEntity, float timeSlice)
	{
		super.OnPostFrame(owner, controlledEntity, timeSlice);

		// The collected entities are up to date now
		UserActionContext target = GIC_GetTarget();
		ChimeraCharacter character = ChimeraCharacter.Cast(controlledEntity);
		if (!target || !character || !GIC_IsInspecting(character) || !GIC_IsSelectable(target, character))
			GIC_ClearTarget();

		if (m_bIsPerforming)
			return;

		InputManager inputManager = GetGame().GetInputManager();
		if (inputManager.GetActionTriggered(GIC_ACTION_NEXT))
			GIC_TargetStep(1);
		else if (inputManager.GetActionTriggered(GIC_ACTION_PREVIOUS))
			GIC_TargetStep(-1);
	}
}
