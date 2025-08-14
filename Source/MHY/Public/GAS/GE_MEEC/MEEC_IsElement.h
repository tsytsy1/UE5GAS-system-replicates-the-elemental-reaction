// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "MEEC_IsElement.generated.h"

struct FGA_Element;

class UAbilitySystemComponent;
/**
 * 
 */
UCLASS()
class MHY_API UMEEC_IsElement : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()
	
	UMEEC_IsElement();

	virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;

	FGameplayTag IsElement(const FGA_Element ElementData,const UAbilitySystemComponent* TargetASC)const ;
};
