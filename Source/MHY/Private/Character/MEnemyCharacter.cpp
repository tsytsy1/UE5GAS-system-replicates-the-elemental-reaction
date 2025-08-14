// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/MEnemyCharacter.h"
#include "Components/UI/EnemyUIComponent.h"
#include "Components/WidgetComponent.h"
#include "Widgets/MWidgetBase.h"
#include "DataAssets/StartUpData/DataAsset_StartUpDataBase.h"


AMEnemyCharacter::AMEnemyCharacter()
{
	EnemyUIComponent = CreateDefaultSubobject<UEnemyUIComponent>("EnemyUIComponent");
	
	EnemyElementWidgetComponent = CreateDefaultSubobject<UWidgetComponent>("EnemyHealthWidgetComponent");
	EnemyElementWidgetComponent->SetupAttachment(GetMesh());
}

UUIComponentBase* AMEnemyCharacter::GetUIComponent() const
{
	return EnemyUIComponent;
}

void AMEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (UMWidgetBase* ElementWidget = Cast<UMWidgetBase>(EnemyElementWidgetComponent->GetUserWidgetObject()))
	{
		ElementWidget->InitEnemyCreatedWidget(this);
	}
}

void AMEnemyCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	
	if (!CharacterStartUpData.IsNull())
	{
		if (UDataAsset_StartUpDataBase* LoadedData = CharacterStartUpData.LoadSynchronous())
		{
			int32 AbilityApplyLevel = 1;

			// Grants an Abilities
			LoadedData->GiveToAbilitySystemComponent(MAbilitySystemComponent, AbilityApplyLevel);
		}
	}
}
