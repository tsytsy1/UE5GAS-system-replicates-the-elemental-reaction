// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/MAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "Interfaces/UIInterface.h"
#include "Components/UI/UIComponentBase.h"
#include "Components/UI/EnemyUIComponent.h"

UMAttributeSet::UMAttributeSet()
{
	InitCurrentHealth(100.f);
	InitMaxHealth(100.f);
	InitCurrentMana(100.f);
	InitMaxMana(100.f);
	InitAttackPower(1.0f);

	InitIceAccumulation(0.0f);
	InitMaxIceAccumulation(100.f);

	InitFireAccumulation(0.0f);
	InitMaxFireAccumulation(100.0f);
	
	InitWaterAccumulation(0.0f);
	InitMaxWaterAccumulation(100.0f);
	
	InitFrostAccumulation(0.0f);
	InitMaxFrostAccumulation(100.f);
	
	InitializeTagAttributeMap();
	
	
}

void UMAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	if (!CachedPawnUIInterface.IsValid())
	{
		CachedPawnUIInterface = TWeakInterfacePtr<IUIInterface>(Data.Target.GetAvatarActor());
	}
	
	checkf(CachedPawnUIInterface.IsValid(), TEXT("%s didn't implement IPawnUIInterface"), *Data.Target.GetAvatarActor()->GetName());
	UUIComponentBase* PawnUIComponent = CachedPawnUIInterface->GetUIComponent();
	checkf(PawnUIComponent, TEXT("Couldn't extract a PawnUIComponent from %s"), *Data.Target.GetAvatarActor()->GetName());
	
	UAbilitySystemComponent* BaseASC = GetOwningAbilitySystemComponent();
	UMAbilitySystemComponent* OwnASC = Cast<UMAbilitySystemComponent>(BaseASC);
	
	if (Data.EvaluatedData.Attribute == GetCurrentHealthAttribute())
	{
		if(UEnemyUIComponent* EnemyUIComponent = CachedPawnUIInterface->GetEnemyUIComponent())
		{
			const float NewCurrentHealth = FMath::Clamp(GetCurrentHealth(), 0.f, GetMaxHealth());
			SetCurrentHealth(NewCurrentHealth);

			EnemyUIComponent->OnCurrentHealthChanged.Broadcast(GetCurrentHealth());
		}

	
	}

	if (Data.EvaluatedData.Attribute == GetIceAccumulationAttribute())
	{
		if(UEnemyUIComponent* EnemyUIComponent = CachedPawnUIInterface->GetEnemyUIComponent())
		{
			const float NewIceAccumulation = FMath::Clamp(GetIceAccumulation(), 0.f, GetMaxIceAccumulation());
			SetIceAccumulation(NewIceAccumulation);

			EnemyUIComponent->OnCurrentIceChanged.Broadcast(GetIceAccumulation() );
			if(OwnASC && NewIceAccumulation<=0.f )
			{
				OwnASC->OnElementDecayEndedDelegate.Broadcast(FName(TEXT("Ice")));
			}
		}
		
	}

	if (Data.EvaluatedData.Attribute == GetFireAccumulationAttribute())
	{
		if(UEnemyUIComponent* EnemyUIComponent = CachedPawnUIInterface->GetEnemyUIComponent())
		{
			const float NewFireAccumulation = FMath::Clamp(GetFireAccumulation(), 0.f, GetMaxFireAccumulation());
			SetFireAccumulation(NewFireAccumulation);

			EnemyUIComponent->OnCurrentFireChanged.Broadcast(GetFireAccumulation() );
			
			if(OwnASC && NewFireAccumulation<=0.f )
			{
				OwnASC->OnElementDecayEndedDelegate.Broadcast(FName(TEXT("Fire")));
			}
		}
	}

	if (Data.EvaluatedData.Attribute == GetWaterAccumulationAttribute())
	{
		if(UEnemyUIComponent* EnemyUIComponent = CachedPawnUIInterface->GetEnemyUIComponent())
		{
			const float NewWaterAccumulation = FMath::Clamp(GetWaterAccumulation(), 0.f, GetMaxWaterAccumulation());
			SetWaterAccumulation(NewWaterAccumulation);

			EnemyUIComponent->OnCurrentWaterChanged.Broadcast(GetWaterAccumulation() );

			if(OwnASC && NewWaterAccumulation<=0.f )
			{
				OwnASC->OnElementDecayEndedDelegate.Broadcast(FName(TEXT("Water")));
			}
		}
	}


	if (Data.EvaluatedData.Attribute == GetFrostAccumulationAttribute())
	{
		if(UEnemyUIComponent* EnemyUIComponent = CachedPawnUIInterface->GetEnemyUIComponent())
		{
			const float NewFrostAccumulation = FMath::Clamp(GetFrostAccumulation(), 0.f, GetMaxFrostAccumulation());
			SetFrostAccumulation(NewFrostAccumulation);

			EnemyUIComponent->OnCurrentFrostChanged.Broadcast(GetFrostAccumulation() );

			
			if(OwnASC && NewFrostAccumulation<=0.f )
			{
				OwnASC->OnElementDecayEndedDelegate.Broadcast(FName(TEXT("Frost")));
			}
		}
	}
	
	
}



FGameplayAttribute UMAttributeSet::GetAttributeByTag(FName Element) const
{
	return ElementAttributeMap.FindRef(Element);
}

void UMAttributeSet::InitializeTagAttributeMap()
{
	ElementAttributeMap.Add(
		  FName(TEXT("Ice")),
		   GetIceAccumulationAttribute()
	   );

	ElementAttributeMap.Add(
	  FName(TEXT("Fire")),
	   GetFireAccumulationAttribute()
   );
	
	ElementAttributeMap.Add(
	  FName(TEXT("Water")),
	   GetWaterAccumulationAttribute()
   );
	
	ElementAttributeMap.Add(
	  FName(TEXT("Frost")),
	   GetFrostAccumulationAttribute()
   );
}
