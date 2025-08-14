// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/Enemy/MEnemyGameplayAbility.h"
#include "MTypes/MStructTypes.h"

#include "MEGA_HitReaction.generated.h"

class UGameplayEffect;

struct FGA_Element;

/**
 * 
 */
UCLASS()
class MHY_API UMEGA_HitReaction : public UMEnemyGameplayAbility
{
	GENERATED_BODY()
public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData);
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

protected:
	//持续时间ge处理tag
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> EffectClass_CDTag;

	//无限ge处理衰减
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> EffectClass_Decay;

	//实时ge处理元素量
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> EffectClass_Value;

	//实时ge处理伤害
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> EffectClass_Damage;

	
	//回调函数
	UFUNCTION()
	void OnHasCDEvent( AActor* SourceActor);

	UFUNCTION()
	void OnAttachEvent( AActor* SourceActor);
	
	UFUNCTION()
	void OnEvaEvent( AActor* SourceActor);

	UFUNCTION()
	void OnMeltEvent( AActor* SourceActor);

	UFUNCTION()
	void OnFreezeEvent( AActor* SourceActor);


	UFUNCTION(BlueprintPure)
	FGameplayEffectSpecHandle MakeGEHandle(TSubclassOf<UGameplayEffect> EffectClass, FGA_Element ElementData,AActor* SourceActor) const;

	//反应tag，数据，源目标，当前asc

	FGameplayTag ReactionTag;
	FGA_Element Hit_ElementData;


private:

};
