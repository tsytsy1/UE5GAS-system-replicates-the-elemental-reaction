// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/StartUpData/DataAsset_StartUpDataBase.h"
#include "GameplayTagContainer.h"
#include "DataAssets_PlayStartDA.generated.h"

class UMGameplayAbility;
class UMAbilitySystemComponent;

USTRUCT(BlueprintType)
struct FMHeroAbilitySet
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "Input"))
	FGameplayTag InputTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "Input"))
	TSubclassOf<UMGameplayAbility> AbilityToGrant;

	bool IsValid() const; //{ return InputTag.IsValid() && AbilityToGrant; }
};
/**
 * 
 */
UCLASS()
class MHY_API UDataAssets_PlayStartDA : public UDataAsset_StartUpDataBase
{
	GENERATED_BODY()
	
public:
	virtual void GiveToAbilitySystemComponent(UMAbilitySystemComponent* InASCToGive, int32 ApplyLevel = 1) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData", meta = (TitleProperty="InputTag"))
	TArray<FMHeroAbilitySet> MPStartUpAbilitySets;
};
