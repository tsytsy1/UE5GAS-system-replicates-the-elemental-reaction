// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/DataAsset_InputConfig.h"
#include "EnhancedInputComponent.h"
#include "MInputComponent.generated.h"

/**
 * 
 */
UCLASS()
class MHY_API UMInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
	
public:
	template <class UserObject, typename CallbackFunc>
	void BindNativeInputAction(const UDataAsset_InputConfig* InInputConfig, const FGameplayTag& InInputTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Func);

	template <class UserObject, typename CallbackFunc>
	void BindAbilityInputAction(const UDataAsset_InputConfig* InInputConfig, UserObject* ContextObject, CallbackFunc InputPressedFunc, CallbackFunc InputReleasedFunc);
};

template <class UserObject, typename CallbackFunc>
inline void UMInputComponent::BindNativeInputAction(const UDataAsset_InputConfig* InInputConfig, const FGameplayTag& InInputTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Func)
{
	checkf(InInputConfig, TEXT("Input config data asset is null, can not proceed with binding"));

	if (UInputAction* FoundAction = InInputConfig->FindNativeInputActionByTag(InInputTag)) { BindAction(FoundAction, TriggerEvent, ContextObject, Func); }
}


template <class UserObject, typename CallbackFunc>
inline void UMInputComponent::

	BindAbilityInputAction(const UDataAsset_InputConfig* InInputConfig, UserObject* ContextObject, CallbackFunc InputTriggeredFunc, CallbackFunc InputCanceledFunc)
{
	UE_LOG(LogTemp, Warning, TEXT("BindAbilityInputAction called! Config: %s"), 
		InInputConfig ? *InInputConfig->GetName() : TEXT("NULL"));
	checkf(InInputConfig, TEXT("Input config data asset is null, can not proceed with binding"));

	for (const FMInputActionConfig& AbilityInputActionConfig : InInputConfig->AbilityInputActions)
	{
		if (!AbilityInputActionConfig.IsValid()) continue;
		UE_LOG(LogTemp, Warning, TEXT("Binding Triggered action for InputTag: %s"), 
				   *AbilityInputActionConfig.InputTagLong.ToString());
		BindAction(AbilityInputActionConfig.InputAction, ETriggerEvent::Triggered, ContextObject, InputTriggeredFunc, AbilityInputActionConfig.InputTagLong);
		UE_LOG(LogTemp, Warning, TEXT("Binding cancled action for InputTag: %s"), 
		   *AbilityInputActionConfig.InputTagLong.ToString());
		BindAction(AbilityInputActionConfig.InputAction, ETriggerEvent::Canceled, ContextObject, InputCanceledFunc, AbilityInputActionConfig.InputTagShort);
	}
}
