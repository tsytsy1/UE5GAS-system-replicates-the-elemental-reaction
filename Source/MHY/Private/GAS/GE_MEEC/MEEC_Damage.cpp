// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GE_MEEC/MEEC_Damage.h"

#include "MGameplayTags.h"
#include "Character/MEnemyCharacter.h"
#include "Components/UI/EnemyUIComponent.h"
#include "GAS/MAttributeSet.h"
#include "MTypes/MGameplayEffectContext.h"

struct FMDamageCapture
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(AttackPower);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CurrentHealth);


	FMDamageCapture()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMAttributeSet, AttackPower, Source, true);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMAttributeSet, CurrentHealth, Target, true);
	
	}
};

static const FMDamageCapture& GetDamageCapture()
{
	static FMDamageCapture DamageCapture;
	return DamageCapture;
}


UMEEC_Damage::UMEEC_Damage()
{
	RelevantAttributesToCapture.Add(GetDamageCapture().AttackPowerDef);
	RelevantAttributesToCapture.Add(GetDamageCapture().CurrentHealthDef);

}

void UMEEC_Damage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
                                          FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	Super::Execute_Implementation(ExecutionParams, OutExecutionOutput);
	
	// 从 Context 获取自定义数据

	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();
	AMEnemyCharacter* Ownactor = Cast<AMEnemyCharacter>(TargetASC->GetOwnerActor());
	UEnemyUIComponent* EnemyUIComponent = Ownactor->GetEnemyUIComponent();
	
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	const FMGameplayEffectContext* MContext = static_cast<FMGameplayEffectContext*>(Spec.GetContext().Get());
    const FGA_Element& Data = MContext->ElementData;
	if (!MContext)
	{
		UE_LOG(LogTemp, Error, TEXT("自定义 Context 无效！"));
		return;
	}
	FAggregatorEvaluateParameters EvaluateParams;
	float SourceAttackPower = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(GetDamageCapture().AttackPowerDef, EvaluateParams, SourceAttackPower);
	float TargetHealth =0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(GetDamageCapture().CurrentHealthDef, EvaluateParams, TargetHealth);

	//处理没有反应发生时候的伤害逻辑
	if(Data.ReactionTag==MTags::HitReact_Normal_Attach ||Data.ReactionTag==MTags::HitReact_Normal_HasCD|| Data.ReactionTag==MTags::HitReact_Freeze)
	{
		//广播反应和伤害
		FString ReactionTagStr = Data.ReactionTag.ToString();
		TArray<FString> Parts;
		ReactionTagStr.ParseIntoArray(Parts, TEXT("_"), true); // 按 "_" 分割字符串
    
		if (Parts.Num() > 0)
		{
			// 获取最后一个部分（如 "Attach"）
			FString LastPart = Parts.Last();
        
			// 广播 ReactionTag 的最后一部分和 SourceAttackPower
			EnemyUIComponent->OnRactionUpdate.Broadcast(FName(*LastPart), SourceAttackPower);
		}
		
		float NewHealth = TargetHealth - SourceAttackPower;
		// 设置新的生命值
		OutExecutionOutput.AddOutputModifier(
				FGameplayModifierEvaluatedData(GetDamageCapture().CurrentHealthProperty, EGameplayModOp::Override, NewHealth));
	}

	//处理有反应时候的伤害
	
	//蒸发伤害逻辑，首先该次反应是什么反应，然后由什么触发的
	if(Data.ReactionTag==MTags::HitReact_Eva)
	{
		
		
		if(Data.Element_Type==FName(TEXT("Water")))
		{
			
			SourceAttackPower *= 3; 
			float NewHealth = TargetHealth - SourceAttackPower;
			OutExecutionOutput.AddOutputModifier(
				FGameplayModifierEvaluatedData(GetDamageCapture().CurrentHealthProperty, EGameplayModOp::Override, NewHealth));

			//广播反应和伤害
			FString ReactionTagStr = Data.ReactionTag.ToString();
			TArray<FString> Parts;
			ReactionTagStr.ParseIntoArray(Parts, TEXT("_"), true); // 按 "_" 分割字符串
    
			if (Parts.Num() > 0)
			{
				// 获取最后一个部分（如 "Attach"）
				FString LastPart = Parts.Last();
        
				// 广播 ReactionTag 的最后一部分和 SourceAttackPower
				EnemyUIComponent->OnRactionUpdate.Broadcast(FName(*LastPart), SourceAttackPower);
			}
		}
		
		if(Data.Element_Type==FName(TEXT("Fire")))
		{
			
			if(TargetASC->HasMatchingGameplayTag(MTags::State_Frost))
			{
				SourceAttackPower *= 2;
			}
			SourceAttackPower *= 4; 
			float NewHealth = TargetHealth - SourceAttackPower;
			OutExecutionOutput.AddOutputModifier(
				FGameplayModifierEvaluatedData(GetDamageCapture().CurrentHealthProperty, EGameplayModOp::Override, NewHealth));

			//广播反应和伤害
			FString ReactionTagStr = Data.ReactionTag.ToString();
			TArray<FString> Parts;
			ReactionTagStr.ParseIntoArray(Parts, TEXT("_"), true); // 按 "_" 分割字符串
    
			if (Parts.Num() > 0)
			{
				// 获取最后一个部分（如 "Attach"）
				FString LastPart = Parts.Last();
        
				// 广播 ReactionTag 的最后一部分和 SourceAttackPower
				EnemyUIComponent->OnRactionUpdate.Broadcast(FName(*LastPart), SourceAttackPower);
			}
		}
	}

	//融化反应逻辑
	if(Data.ReactionTag==MTags::HitReact_Melt )
	{
		
		
		if(Data.Element_Type==FName(TEXT("Ice")))
		{
			SourceAttackPower *= 3; 
			float NewHealth = TargetHealth - SourceAttackPower;
			OutExecutionOutput.AddOutputModifier(
				FGameplayModifierEvaluatedData(GetDamageCapture().CurrentHealthProperty, EGameplayModOp::Override, NewHealth));

			//广播反应和伤害
			FString ReactionTagStr = Data.ReactionTag.ToString();
			TArray<FString> Parts;
			ReactionTagStr.ParseIntoArray(Parts, TEXT("_"), true); // 按 "_" 分割字符串
    
			if (Parts.Num() > 0)
			{
				// 获取最后一个部分（如 "Attach"）
				FString LastPart = Parts.Last();
        
				// 广播 ReactionTag 的最后一部分和 SourceAttackPower
				EnemyUIComponent->OnRactionUpdate.Broadcast(FName(*LastPart), SourceAttackPower);
			}
		}
		
		if(Data.Element_Type==FName(TEXT("Fire")))
		{
			if(TargetASC->HasMatchingGameplayTag(MTags::State_Frost))
			{
				SourceAttackPower *= 2;
			}
			SourceAttackPower *= 4; 
			float NewHealth = TargetHealth - SourceAttackPower;
			OutExecutionOutput.AddOutputModifier(
				FGameplayModifierEvaluatedData(GetDamageCapture().CurrentHealthProperty, EGameplayModOp::Override, NewHealth));

			//广播反应和伤害
			FString ReactionTagStr = Data.ReactionTag.ToString();
			TArray<FString> Parts;
			ReactionTagStr.ParseIntoArray(Parts, TEXT("_"), true); // 按 "_" 分割字符串
    
			if (Parts.Num() > 0)
			{
				// 获取最后一个部分（如 "Attach"）
				FString LastPart = Parts.Last();
        
				// 广播 ReactionTag 的最后一部分和 SourceAttackPower
				EnemyUIComponent->OnRactionUpdate.Broadcast(FName(*LastPart), SourceAttackPower);
			}
		}
	}

	
}
