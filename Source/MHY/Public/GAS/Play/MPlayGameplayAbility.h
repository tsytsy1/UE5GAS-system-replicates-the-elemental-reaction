// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/MGameplayAbility.h"
#include "MTypes/MStructTypes.h"

#include "MPlayGameplayAbility.generated.h"


class AMHYCharacter;
class AMPlayerController;
class AMActor_BallBase;


/**
 * 
 */
UCLASS()
class MHY_API UMPlayGameplayAbility : public UMGameplayAbility
{
	GENERATED_BODY()
public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData);

	UFUNCTION(BlueprintPure)
	AMHYCharacter* GetPlayCharacterFromActorInfo() ;

	UFUNCTION(BlueprintPure)
	AMPlayerController* GetMPlayerControllerFromActorInfo() ;

protected:
	virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Element")
	TSubclassOf<AMActor_BallBase> ElementBallClass;

	UPROPERTY(BlueprintReadOnly, Category = "Element")
	FGA_Element Element_Par;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> EffectClass_IsElement;

	UFUNCTION(BlueprintPure)
	FGameplayEffectSpecHandle MakeGEIsElementHandle() const;

private:
	void ParseElementFromTag(const FGameplayTag& AbilityTag);
	bool bParsedTag = false;
	
	TWeakObjectPtr<AMHYCharacter> CachedMHYCharacter;
	TWeakObjectPtr<AMPlayerController> CachedMPlayerController;
};
