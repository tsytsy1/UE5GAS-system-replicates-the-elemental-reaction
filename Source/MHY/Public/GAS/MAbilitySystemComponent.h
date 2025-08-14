// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "MAbilitySystemComponent.generated.h"
//元素量归零委托
DECLARE_MULTICAST_DELEGATE_OneParam(FOnElementDecayEnded, FName);
/**
 * 
 */
UCLASS()
class MHY_API UMAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
public:
	UMAbilitySystemComponent();
	
	virtual void BeginPlay() override;
	
	void OnAbilityInputPressed(const FGameplayTag& InInputTag);
	void OnAbilityInputReleased(const FGameplayTag& InInputTag);

	UFUNCTION(BlueprintCallable)
	bool TryActivateAbilityByTag(FGameplayTag AbilityTagToActivate);

	UFUNCTION(BlueprintCallable)
	bool TryActivateAbilityByTagExact(FGameplayTag AbilityTagToActivate);


	FGameplayAbilitySpec* FindAbilitySpecFromTag(FGameplayTag Tag) const;
	
	FGameplayTag GetElementTagByName(const FName& ElementName) const;
	
	FActiveGameplayEffectHandle GetGEHandleByName(const FName& ElementName) const;
	
	TMap<FName, FActiveGameplayEffectHandle> ElementName_GEMap;

	FOnElementDecayEnded OnElementDecayEndedDelegate;

	void HandleElementDecayEnded(FName ElementType);
private:
	

	TMap<FName, FGameplayTag> ElementName_TagMap;
	void InitializeElementName_TagMap();
};
