// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/MBaseCharacter.h"
#include "GAS/MAttributeSet.h"
#include "GAS/MAbilitySystemComponent.h"
#include "GameplayTags.h"

// Sets default values
AMBaseCharacter::AMBaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick		   = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	GetMesh()->bReceivesDecals = false;

	

	MAbilitySystemComponent = CreateDefaultSubobject<UMAbilitySystemComponent>("WAbilitySystemComponent");

	MAttributeSet = CreateDefaultSubobject<UMAttributeSet>("WAttributeSet");
}

void AMBaseCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (MAbilitySystemComponent)
	{
		MAbilitySystemComponent->InitAbilityActorInfo(this, this);

		ensureMsgf(!CharacterStartUpData.IsNull(), TEXT("Forgot to assign start up data to %s"), *GetName());
	}
}

UAbilitySystemComponent* AMBaseCharacter::GetAbilitySystemComponent() const 
{ 
	return GetMAbilitySystemComponent(); 
}

UUIComponentBase* AMBaseCharacter::GetUIComponent() const
{
	return nullptr;
}


