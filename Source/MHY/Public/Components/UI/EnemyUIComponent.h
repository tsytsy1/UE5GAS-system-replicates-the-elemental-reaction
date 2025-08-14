// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/UI/UIComponentBase.h"
#include "EnemyUIComponent.generated.h"

/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FEnemyUIDelegate, FName, Reaction, float, FloatValue);

UCLASS()
class MHY_API UEnemyUIComponent : public UUIComponentBase
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintAssignable)
	FOnPercentChangedDelegate OnCurrentHealthChanged;
	
	UPROPERTY(BlueprintAssignable)
	FOnPercentChangedDelegate OnCurrentIceChanged;

	UPROPERTY(BlueprintAssignable)
	FOnPercentChangedDelegate OnCurrentFireChanged;
	
	UPROPERTY(BlueprintAssignable)
	FOnPercentChangedDelegate OnCurrentWaterChanged;

	UPROPERTY(BlueprintAssignable)
	FOnPercentChangedDelegate OnCurrentFrostChanged;
	
	UPROPERTY(BlueprintAssignable, Category = "Enemy|UI")
	FEnemyUIDelegate OnRactionUpdate;
};
