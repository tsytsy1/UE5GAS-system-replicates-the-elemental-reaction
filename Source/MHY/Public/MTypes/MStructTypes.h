// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "MStructTypes.generated.h" 
/**
 * 
 */
USTRUCT(BlueprintType) 
struct FGA_Element
{
	GENERATED_BODY()
	
	UPROPERTY()
	FGameplayTag AbilityTag ;

	UPROPERTY()
	FGameplayTag ReactionTag ;
	
	UPROPERTY(BlueprintReadOnly, Category = "Element")
	FName Element_Type = "Ice";
	
	UPROPERTY(BlueprintReadOnly, Category = "Element")
	int32 Element_Power = 1 ;
};