// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "Interfaces/UIInterface.h"
#include "MBaseCharacter.generated.h"

class UMAbilitySystemComponent;
class UMAttributeSet;
class UDataAsset_StartUpDataBase;
class UUIComponentBase;

UCLASS()
class MHY_API AMBaseCharacter : public ACharacter, public IAbilitySystemInterface, public IUIInterface
{
	GENERATED_BODY()

public:
	AMBaseCharacter();

	
	//~ Begin IAbilitySystemInterface Interface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//~ End IAbilitySystemInterface Interface


	
	//~ Begin IPawnUIInterface Interface
	virtual UUIComponentBase* GetUIComponent() const override;
	//~ End IPawnUIInterface Interface


protected:
	
	//~ Begin APawn Interface
	virtual void PossessedBy(AController* NewController) override;
	//~ End APawn Interface
	
	//GAS
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Default|AbilitySystem")
	TObjectPtr<UMAbilitySystemComponent> MAbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Default|AbilitySystem")
	TObjectPtr<UMAttributeSet> MAttributeSet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Default|CharacterData")
	TSoftObjectPtr<UDataAsset_StartUpDataBase> CharacterStartUpData;



public:
	//GAS
	FORCEINLINE UMAbilitySystemComponent* GetMAbilitySystemComponent() const { return MAbilitySystemComponent; }

	FORCEINLINE UMAttributeSet* GetMAttributeSet() const { return MAttributeSet; }

};
