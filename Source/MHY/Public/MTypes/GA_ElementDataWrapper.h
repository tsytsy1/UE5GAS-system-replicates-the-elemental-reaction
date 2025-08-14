// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "MTypes/MStructTypes.h"
#include "GA_ElementDataWrapper.generated.h"


/**
 * 
 */
UCLASS()
class MHY_API UGA_ElementDataWrapper : public UObject
{
	GENERATED_BODY()
public:
        UPROPERTY()
        FGA_Element ElementData;
};
