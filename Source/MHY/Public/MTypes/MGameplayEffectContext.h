// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"
#include "MTypes/MStructTypes.h"
#include "MGameplayEffectContext.generated.h"  

/**
 * 
 */
USTRUCT(BlueprintType)
struct MHY_API FMGameplayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()

public:
	// 反应结构体
	UPROPERTY()
	FGA_Element ElementData;

	// 网络复制相关
	virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess) override;

	virtual UScriptStruct* GetScriptStruct() const override
	{
		return FMGameplayEffectContext::StaticStruct();
	}

	// 复制当前 Context
	virtual FMGameplayEffectContext* Duplicate() const override
	{
		FMGameplayEffectContext* NewContext = new FMGameplayEffectContext();
		*NewContext = *this;
		return NewContext;
	}
};

// 支持网络序列化
template<>
struct TStructOpsTypeTraits<FMGameplayEffectContext> : public TStructOpsTypeTraitsBase2<FMGameplayEffectContext>
{
	enum
	{
		WithNetSerializer = true,  // 启用网络序列化
		WithCopy = true            // 允许复制
	};
};