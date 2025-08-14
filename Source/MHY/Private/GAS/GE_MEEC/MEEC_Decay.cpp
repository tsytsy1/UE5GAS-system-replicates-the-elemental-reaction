// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GE_MEEC/MEEC_Decay.h"

#include "MGameplayTags.h"
#include "GAS/MAttributeSet.h"
#include "MTypes/MGameplayEffectContext.h"

void UMEEC_Decay::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	Super::Execute_Implementation(ExecutionParams, OutExecutionOutput);

	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();
	
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	const FMGameplayEffectContext* MContext = static_cast<FMGameplayEffectContext*>(Spec.GetContext().Get());
	const FGA_Element& Data = MContext->ElementData;
	if (!MContext)
	{
		UE_LOG(LogTemp, Error, TEXT("自定义 Context 无效！"));
		return;
	}
	
	const UMAttributeSet* TargetAttributes = Cast<UMAttributeSet>(
	TargetASC->GetAttributeSet(UMAttributeSet::StaticClass()));
	// 通过 Element_Type 找到对应的属性（
	FGameplayAttribute AttributeToModify = TargetAttributes->GetAttributeByTag(MContext->ElementData.Element_Type);
	if (!AttributeToModify.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("未找到对应属性：%s"), *MContext->ElementData.Element_Type.ToString());
		return;
	}
	// 获取当前属性值
	float CurrentValue = 0.0f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
	FGameplayEffectAttributeCaptureDefinition(
	AttributeToModify,
	EGameplayEffectAttributeCaptureSource::Target,
	false
	),
	FAggregatorEvaluateParameters(),
	CurrentValue
	);

	// 5. 计算新值
	float NewValue = - 5 * MContext->ElementData.Element_Power;

	// 6. 通过 OutExecutionOutput 修改目标属性
	OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
	AttributeToModify,
	EGameplayModOp::Additive, // 或 Additive，根据需求
	NewValue
	));
}
