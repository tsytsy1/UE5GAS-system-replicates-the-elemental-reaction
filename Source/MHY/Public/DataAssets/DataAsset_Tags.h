// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTags.h"
#include "DataAsset_Tags.generated.h"

/**
 * 
 */
UCLASS()
class MHY_API UDataAsset_Tags : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly)
	TMap<FGameplayTag, FLinearColor> TagToColorMap;
	
};
