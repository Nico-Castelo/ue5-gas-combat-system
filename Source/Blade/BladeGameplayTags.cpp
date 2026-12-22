#include "BladeGameplayTags.h"

namespace BladeGameplayTags
{
	UE_DEFINE_GAMEPLAY_TAG(Ability, "Ability");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Attack, "Ability.Attack");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Evade, "Ability.Evade");
	UE_DEFINE_GAMEPLAY_TAG(Ability_HitReact, "Ability.HitReact");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Block, "Ability.Block");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Deflect, "Ability.Deflect");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Sprint, "Ability.Sprint");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Death, "Ability.Death");
	UE_DEFINE_GAMEPLAY_TAG(Ability_PostureBreak, "Ability.PostureBreak");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Clash, "Ability.Clash");
	
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Attacking, "State.Attacking", "Entire attack lifecycle");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Attacking_Committed, "State.Attacking.Committed", "Attack is committed so it cannot be cancelled until this tag is over");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Attacking_Swinging, "State.Attacking.Swinging", "Loose tag owned by the attack ability while its hit window is open.");
	UE_DEFINE_GAMEPLAY_TAG(State_Blocking, "State.Blocking");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_DeflectWindow, "State.DeflectWindow", "A recent block press allows deflection while guarding.");
	UE_DEFINE_GAMEPLAY_TAG(State_Evading, "State.Evading");
	UE_DEFINE_GAMEPLAY_TAG(State_HitReacting, "State.HitReacting");
	UE_DEFINE_GAMEPLAY_TAG(State_Sprinting, "State.Sprinting");
	UE_DEFINE_GAMEPLAY_TAG(State_Dead, "State.Dead");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_GuardLowering, "State.GuardLowering", "Loose tag owned by the block ability from the release of the button until the guard ends. The guard still blocks, but the abp is already lowering the sword");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_LockedOn, "State.LockedOn", "Loose tag owned by LockOn component while target is locked. Drives the strafe rotation, the abp and directional dodge");
	UE_DEFINE_GAMEPLAY_TAG(State_PostureBroken, "State.PostureBroken");
	
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Montage_Recover, "Event.Montage.Recover", "Sent from the attack montage when recovery starts. The attack ability clears the committed state, opening the cancel window");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Montage_HitWindow_Begin, "Event.Montage.HitWindow.Begin", "Trace component is now activated");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Montage_HitWindow_End, "Event.Montage.HitWindow.End", "Trace component is now deactivated");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Montage_ComboWindow_Begin, "Event.Montage.ComboWindow.Begin", "The combo window is now open. The attack ability will queue the next combo if input is received");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Montage_ComboWindow_End, "Event.Montage.ComboWindow.End", "The combo window is now closed. The attack ability will ignore any combo input received");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Montage_BlockCancel_End, "Event.Montage.BlockCancel.End", "Closes the early attack cancellation window for a new block press");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Montage_KnockdownLoop_Begin, "Event.Montage.KnockdownLoop.Begin", "Starts the knockdown for executions");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Combat_HitDealt, "Event.Combat.HitDealt", "Sent to the attacker's own ASC when their weapon trace confirms a hit. Consumed by the attack ability to apply damage.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Combat_HitReceived, "Event.Combat.HitReceived", "Parent of the hit received events. Listen to it to react to any hit, whatever its result.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Combat_HitReceived_Clean, "Event.Combat.HitReceived.Clean", "Sent to the victim's ASC when a hit lands clean. Triggers the hit react ability.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Combat_HitReceived_Blocked, "Event.Combat.HitReceived.Blocked", "Sent to the victim's ASC when they block a hit. The block ability plays its hit reaction.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Combat_HitReceived_Deflected, "Event.Combat.HitReceived.Deflected", "Sent to the victim's ASC when they deflect a hit. The deflect ability plays its hit reaction.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Combat_AttackDeflected, "Event.Combat.AttackDeflected", "Sent to the attacker's ASC when their hit is deflected.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Combat_Clash, "Event.Combat.Clash", "Sent to both ASCs when two swinging attacks meet.");
	UE_DEFINE_GAMEPLAY_TAG(Event_Combat_Death, "Event.Combat.Death");
	UE_DEFINE_GAMEPLAY_TAG(Event_Combat_PostureBroken, "Event.Combat.PostureBroken");
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Input_ComboQueued, "Event.Input.ComboQueued", "Sent when a combo input is queued.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Input_BlockPressed, "Event.Input.BlockPressed", "Sent when block is pressed but not hold");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Input_BlockReleased, "Event.Input.BlockReleased", "Sent when block is released. The block ability lowers the guard a short delay later");
	
	UE_DEFINE_GAMEPLAY_TAG(GameplayCue_Combat_Deflect, "GameplayCue.Combat.Deflect");
	UE_DEFINE_GAMEPLAY_TAG(GameplayCue_Combat_Block, "GameplayCue.Combat.Block");
	UE_DEFINE_GAMEPLAY_TAG(GameplayCue_Combat_Hit, "GameplayCue.Combat.Hit");
	UE_DEFINE_GAMEPLAY_TAG(GameplayCue_Combat_Evade, "GameplayCue.Combat.Evade");
	
	UE_DEFINE_GAMEPLAY_TAG(Data_Damage, "Data.Damage");
	UE_DEFINE_GAMEPLAY_TAG(Data_PostureDamage, "Data.PostureDamage");
}
