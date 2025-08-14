// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GE_MEEC/MEEC_Value.h"

#include "MGameplayTags.h"
#include "GAS/MAttributeSet.h"
#include "MTypes/MGameplayEffectContext.h"



UMEEC_Value::UMEEC_Value()
{
	RelevantAttributesToCapture.Add(
		   FGameplayEffectAttributeCaptureDefinition(
			   UMAttributeSet::GetIceAccumulationAttribute(), // 属性
			   EGameplayEffectAttributeCaptureSource::Target,  // 从目标捕获
			   false                                    // 非快照模式
		   )
	   );
	RelevantAttributesToCapture.Add(
	   FGameplayEffectAttributeCaptureDefinition(
		   UMAttributeSet::GetFireAccumulationAttribute(), // 属性
		   EGameplayEffectAttributeCaptureSource::Target,  // 从目标捕获
		      false                                               // 非快照模式
	   )
   );
	RelevantAttributesToCapture.Add(
	   FGameplayEffectAttributeCaptureDefinition(
		   UMAttributeSet::GetWaterAccumulationAttribute(), // 属性
		   EGameplayEffectAttributeCaptureSource::Target,  // 从目标捕获
		    false                                           // 非快照模式
	   )
   );
	RelevantAttributesToCapture.Add(
	   FGameplayEffectAttributeCaptureDefinition(
		   UMAttributeSet::GetFrostAccumulationAttribute(), // 属性
		   EGameplayEffectAttributeCaptureSource::Target,  // 从目标捕获
		     false                                         // 非快照模式
	   )
   );
}

void UMEEC_Value::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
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
	
	const UMAttributeSet* TargetAttributes = Cast<UMAttributeSet>(TargetASC->GetAttributeSet(UMAttributeSet::StaticClass()));

	//处理单纯附着逻辑
	if(Data.ReactionTag==MTags::HitReact_Normal_Attach)
	{
		// 通过 Element_Type 找到对应的属性（
		FGameplayAttribute AttributeToModify = TargetAttributes->GetAttributeByTag(MContext->ElementData.Element_Type);
		float CurrentValue =  AttributeToModify.GetNumericValue(TargetAttributes);
		
		if (!AttributeToModify.IsValid())
		{
			UE_LOG(LogTemp, Error, TEXT("未找到对应属性：%s"), *MContext->ElementData.Element_Type.ToString());
			return;
		}
		
		UE_LOG(LogTemp, Warning, TEXT("附着中的当前值:%.1f"),CurrentValue);

		//计算新值
		float NewValue = FMath::Max(CurrentValue, 50 * MContext->ElementData.Element_Power);

		// 通过 OutExecutionOutput 修改目标属性
		OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
		AttributeToModify,
		EGameplayModOp::Override, // 或 Additive，根据需求
		NewValue
		));
	}

	//处理蒸发反应逻辑
	if(Data.ReactionTag==MTags::HitReact_Eva)
	{
		if(Data.Element_Type==FName(TEXT("Water")))
		{
			// 获取当前属性值
			const FGameplayAttribute FireAccumulationAttr = TargetAttributes->GetFireAccumulationAttribute();
			float Multiplier = 0.25f;
		
			float CurrentValue =  FireAccumulationAttr.GetNumericValue(TargetAttributes);

			//计算新值
			float NewValue = CurrentValue - 50 * Multiplier * MContext->ElementData.Element_Power;

			// 通过 OutExecutionOutput 修改目标属性
			OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
			FireAccumulationAttr,
			EGameplayModOp::Override, // 或 Additive，根据需求
			NewValue
			));
		}
		
		if(Data.Element_Type==FName(TEXT("Fire")))
		{
			// 获取当前属性值
			const FGameplayAttribute WaterAccumulationAttr =  TargetAttributes->GetWaterAccumulationAttribute();
			float Multiplier = 0.5f;
	
			float CurrentValue =  WaterAccumulationAttr.GetNumericValue(TargetAttributes);

			//计算新值
			float NewValue = CurrentValue - 50 * Multiplier * MContext->ElementData.Element_Power;

			// 通过 OutExecutionOutput 修改目标属性
			OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
			WaterAccumulationAttr,
			EGameplayModOp::Override, // 或 Additive，根据需求
			NewValue
			));
		}
	
	}

	//融化反应逻辑
	if(Data.ReactionTag==MTags::HitReact_Melt )
	{
		if(Data.Element_Type==FName(TEXT("Ice")))
		{
			// 获取当前属性值
			const FGameplayAttribute FireAccumulationAttr = TargetAttributes->GetFireAccumulationAttribute();
			float Multiplier = 0.25f;
			
			float CurrentValue =  FireAccumulationAttr.GetNumericValue(TargetAttributes);

			//计算新值
			float NewValue = CurrentValue - 50 * Multiplier * MContext->ElementData.Element_Power;

			// 通过 OutExecutionOutput 修改目标属性
			OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
			FireAccumulationAttr,
			EGameplayModOp::Override, // 或 Additive，根据需求
			NewValue
			));
		}
		
		if(Data.Element_Type==FName(TEXT("Fire")))
		{
			// 获取当前属性值
			const FGameplayAttribute IceAccumulationAttr =  TargetAttributes->GetIceAccumulationAttribute();
			float Multiplier = 0.5f;
			
			float CurrentValue =  IceAccumulationAttr.GetNumericValue(TargetAttributes);


			//计算新值
			float NewValue = CurrentValue - 50 * Multiplier * MContext->ElementData.Element_Power;

			// 通过 OutExecutionOutput 修改目标属性
			OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
			IceAccumulationAttr,
			EGameplayModOp::Override, // 或 Additive，根据需求
			NewValue
			));
		}
		

	}

	//冻结反应逻辑
	if(Data.ReactionTag==MTags::HitReact_Freeze )
	{
		
		if(Data.Element_Type==FName(TEXT("Ice")))
		{
			// 获取当前属性值
			const FGameplayAttribute WaterAccumulationAttr =  TargetAttributes->GetWaterAccumulationAttribute();
			float Multiplier = 1.f;
		
			float CurrentValue =  WaterAccumulationAttr.GetNumericValue(TargetAttributes);
			
			UE_LOG(LogTemp, Warning, TEXT("当前值:%.1f"),CurrentValue);
			//计算新值
			float NewValue = CurrentValue ;
			UE_LOG(LogTemp, Warning, TEXT("[冻结反应]生成冻元素:%.1f"),NewValue);
			
			const FGameplayAttribute FrostAccumulationAttr =  TargetAttributes->GetFrostAccumulationAttribute();
			
			// 通过 OutExecutionOutput 修改目标属性
			OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
			 FrostAccumulationAttr,
			EGameplayModOp::Override, // 或 Additive，根据需求
			NewValue
			));
		}
		
		if(Data.Element_Type==FName(TEXT("Water")))
		{
			// 获取当前属性值
			const FGameplayAttribute IceAccumulationAttr =  TargetAttributes->GetIceAccumulationAttribute();
			float CurrentIceValue = TargetAttributes->GetIceAccumulation();
			
			UE_LOG(LogTemp, Warning, TEXT("当前值:%.1f"),CurrentIceValue);
			
	
			float CurrentValue =  IceAccumulationAttr.GetNumericValue(TargetAttributes);
			
			UE_LOG(LogTemp, Warning, TEXT("当前值:%.1f"),CurrentValue);
			//计算新值
			float NewValue = CurrentValue;
			UE_LOG(LogTemp, Warning, TEXT("[冻结反应]生成冻元素:%.1f"),NewValue);

			const FGameplayAttribute FrostAccumulationAttr =  TargetAttributes->GetFrostAccumulationAttribute();
			
			// 通过 OutExecutionOutput 修改目标属性
			OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
			 FrostAccumulationAttr,
			EGameplayModOp::Override, // 或 Additive，根据需求
			NewValue
			));
		}

	}
	
}
