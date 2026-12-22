#pragma once

#include "NativeGameplayTags.h"

namespace BladeGameplayTags
{	
	
	// Ability tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Attack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Evade);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_HitReact);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Block);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Deflect);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Sprint);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Death);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_PostureBreak);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Clash);
	
	// State tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Attacking);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Attacking_Committed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Attacking_Swinging);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Blocking);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_DeflectWindow);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Evading);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_HitReacting);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Sprinting);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Dead);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_GuardLowering);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_LockedOn);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_PostureBroken);
	
	// Event tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Montage_Recover);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Montage_HitWindow_Begin);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Montage_HitWindow_End);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Montage_ComboWindow_Begin);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Montage_ComboWindow_End);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Montage_BlockCancel_End);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Montage_KnockdownLoop_Begin);
	
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Combat_HitDealt);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Combat_HitReceived);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Combat_HitReceived_Clean);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Combat_HitReceived_Blocked);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Combat_HitReceived_Deflected);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Combat_AttackDeflected);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Combat_Clash);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Combat_Death);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Combat_PostureBroken);
	
	// Input tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Input_ComboQueued);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Input_BlockPressed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Input_BlockReleased);
	
	
	// Cue tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayCue_Combat_Deflect);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayCue_Combat_Block);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayCue_Combat_Hit);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayCue_Combat_Evade);
	
	// Data Tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_Damage);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Data_PostureDamage);
}
