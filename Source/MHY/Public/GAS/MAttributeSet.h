// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "GAS/MAbilitySystemComponent.h"
#include "MAttributeSet.generated.h"

class IUIInterface;
/**
 * 
 */
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName)           \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName)               \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName)               \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)


UCLASS()
class MHY_API UMAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UMAttributeSet();
	
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	
	UPROPERTY(BlueprintReadOnly, Category = "Health")
	FGameplayAttributeData CurrentHealth;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, CurrentHealth)

	UPROPERTY(BlueprintReadOnly, Category = "Health")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, MaxHealth)

	UPROPERTY(BlueprintReadOnly, Category = "Mana")
	FGameplayAttributeData CurrentMana;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, CurrentMana)

	UPROPERTY(BlueprintReadOnly, Category = "Mana")
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, MaxMana)

	UPROPERTY(BlueprintReadOnly, Category = "Damage")
	FGameplayAttributeData AttackPower;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, AttackPower)
	
	//冰
	UPROPERTY(BlueprintReadOnly, Category = "Element")
	FGameplayAttributeData IceAccumulation;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, IceAccumulation)

	UPROPERTY(BlueprintReadOnly, Category = "Element")
	FGameplayAttributeData MaxIceAccumulation;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, MaxIceAccumulation)
	
	//火
	UPROPERTY(BlueprintReadOnly, Category = "Element")
	FGameplayAttributeData FireAccumulation;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, FireAccumulation)

	UPROPERTY(BlueprintReadOnly, Category = "Element")
	FGameplayAttributeData MaxFireAccumulation;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, MaxFireAccumulation)

	//水
	UPROPERTY(BlueprintReadOnly, Category = "Element")
	FGameplayAttributeData WaterAccumulation;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, WaterAccumulation)

	UPROPERTY(BlueprintReadOnly, Category = "Element")
	FGameplayAttributeData MaxWaterAccumulation;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, MaxWaterAccumulation)
	
	//冻
	UPROPERTY(BlueprintReadOnly, Category = "Element")
	FGameplayAttributeData FrostAccumulation;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, FrostAccumulation)

	UPROPERTY(BlueprintReadOnly, Category = "Element")
	FGameplayAttributeData MaxFrostAccumulation;
	ATTRIBUTE_ACCESSORS(UMAttributeSet, MaxFrostAccumulation)

	
	

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	FGameplayAttribute GetAttributeByTag(FName Element) const;
	
protected:

	
private:
	TMap<FName, FGameplayAttribute> ElementAttributeMap;
	void InitializeTagAttributeMap();

	TWeakInterfacePtr<IUIInterface> CachedPawnUIInterface;
	
	mutable TWeakObjectPtr<UMAbilitySystemComponent> CachedCustomASC;
	
};
