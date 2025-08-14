// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/MWidgetBase.h"
#include "Interfaces/UIInterface.h"
void UMWidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (IUIInterface* PawnUIInterface = Cast<IUIInterface>(GetOwningPlayerPawn()))
	{
		if (UPlayUIComponent* HeroUIComponent = PawnUIInterface->GetPlayUIComponent())
		{
			BP_OnOwningHeroUIComponentInitialized(HeroUIComponent);
		}
	}
}

void UMWidgetBase::InitEnemyCreatedWidget(AActor* OwningEnemyActor)
{
	if (IUIInterface* PawnUIInterface = Cast<IUIInterface>(OwningEnemyActor))
	{
		UEnemyUIComponent* EnemyUIComponent = PawnUIInterface->GetEnemyUIComponent();

		checkf(EnemyUIComponent, TEXT("Failed to extract an EnemyUIComponent from %s"), *OwningEnemyActor->GetActorNameOrLabel());

		BP_OnOwningEnemyUIComponentInitialized(EnemyUIComponent);
	}
}
