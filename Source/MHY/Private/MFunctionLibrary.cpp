// Fill out your copyright notice in the Description page of Project Settings.


#include "MFunctionLibrary.h"
#include "GAS/MAbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"

bool UMFunctionLibrary::ApplyGameplayEffectSpecHandleToTargetActor(AActor* InInstigator, AActor* InTargetActor, const FGameplayEffectSpecHandle& InSpecHandle)
{
	UAbilitySystemComponent* SourceASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(InInstigator);
	UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(InTargetActor);

	FActiveGameplayEffectHandle ActiveHandle = SourceASC->ApplyGameplayEffectSpecToTarget(*InSpecHandle.Data, TargetASC);

	return ActiveHandle.WasSuccessfullyApplied();
}