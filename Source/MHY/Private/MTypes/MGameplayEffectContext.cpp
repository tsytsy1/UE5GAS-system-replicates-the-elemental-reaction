// Fill out your copyright notice in the Description page of Project Settings.


#include "MTypes/MGameplayEffectContext.h"

bool FMGameplayEffectContext::NetSerialize(FArchive& Ar, UPackageMap* Map, bool& bOutSuccess)
{
	// 1. 先调用父类的序列化
	Super::NetSerialize(Ar, Map, bOutSuccess);

	// 2. 序列化 FGA_Element 中的 AbilityTag
	ElementData.AbilityTag.NetSerialize(Ar, Map, bOutSuccess);
	ElementData.ReactionTag.NetSerialize(Ar, Map, bOutSuccess);

	// 3. 序列化 FGA_Element 的其他成员
	Ar << ElementData.Element_Type; // FName 使用 <<
	Ar << ElementData.Element_Power; // int32 使用 <<

	bOutSuccess = true;
	return true;
}