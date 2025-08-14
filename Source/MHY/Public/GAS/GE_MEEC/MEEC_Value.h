// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "MEEC_Value.generated.h"

/**
 * 
 */
UCLASS()
class MHY_API UMEEC_Value : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()
	
public:
	UMEEC_Value();
	virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;

};
