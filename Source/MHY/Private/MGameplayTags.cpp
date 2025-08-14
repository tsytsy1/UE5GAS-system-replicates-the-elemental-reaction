// Fill out your copyright notice in the Description page of Project Settings.


#include "MGameplayTags.h"

namespace MTags
{
	//** Input Tags */
	UE_DEFINE_GAMEPLAY_TAG(Input_Move, "Input.Move");
	UE_DEFINE_GAMEPLAY_TAG(Input_Look, "Input.Look");

	UE_DEFINE_GAMEPLAY_TAG(Input_Ice_1, "Input.Ice.1");
	UE_DEFINE_GAMEPLAY_TAG(Input_Ice_2, "Input.Ice.2");

	UE_DEFINE_GAMEPLAY_TAG(Input_Fire_1, "Input.Fire.1");
	UE_DEFINE_GAMEPLAY_TAG(Input_Fire_2, "Input.Fire.2");

	UE_DEFINE_GAMEPLAY_TAG(Input_Water_1, "Input.Water.1");
	UE_DEFINE_GAMEPLAY_TAG(Input_Water_2, "Input.Water.2");

	//** GA Element **//

	UE_DEFINE_GAMEPLAY_TAG(Ability_Ice_1, "Ability.Ice.1");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Ice_2, "Ability.Ice.2");

	UE_DEFINE_GAMEPLAY_TAG(Ability_Fire_1, "Ability.Fire.1");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Fire_2, "Ability.Fire.2");

	UE_DEFINE_GAMEPLAY_TAG(Ability_Water_1, "Ability.Water.1");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Water_2, "Ability.Water.2");
	
	//** Element Reaction **//
	UE_DEFINE_GAMEPLAY_TAG(HitReact_Eva ,"HitReact.Eva");
	UE_DEFINE_GAMEPLAY_TAG(HitReact_Melt, "HitReact.Melt");
	UE_DEFINE_GAMEPLAY_TAG(HitReact_Freeze, "HitReact.Freeze");
	UE_DEFINE_GAMEPLAY_TAG(HitReact_Normal_HasCD, "HitReact.Normal.HasCD");
	UE_DEFINE_GAMEPLAY_TAG(HitReact_Normal_Attach, "HitReact.Normal.Attach");

	//** Element States//
	UE_DEFINE_GAMEPLAY_TAG(State_Ice, "State.Ice");
	UE_DEFINE_GAMEPLAY_TAG(State_Fire, "State.Fire");
	UE_DEFINE_GAMEPLAY_TAG(State_Water, "State.Water");
	UE_DEFINE_GAMEPLAY_TAG(State_Frost, "State.Frost");
	
}