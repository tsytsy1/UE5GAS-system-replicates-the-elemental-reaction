// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/MBaseCharacter.h"
#include "MEnemyCharacter.generated.h"

class UUIComponentBase;
class UEnemyUIComponent;
class UWidgetComponent;
/**
 * 
 */
UCLASS()
class MHY_API AMEnemyCharacter : public AMBaseCharacter
{
	GENERATED_BODY()
public:
	AMEnemyCharacter();

	//~ Begin IPawnUIInterface Interface.
	virtual UUIComponentBase* GetUIComponent() const override;
	virtual UEnemyUIComponent* GetEnemyUIComponent() const override { return EnemyUIComponent; };
	//~ End IPawnUIInterface Interface
	
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Default|UI")
	TObjectPtr<UEnemyUIComponent> EnemyUIComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Default|UI")
	TObjectPtr<UWidgetComponent> EnemyElementWidgetComponent;

	
	virtual void PossessedBy(AController* NewController) override;
	
};
