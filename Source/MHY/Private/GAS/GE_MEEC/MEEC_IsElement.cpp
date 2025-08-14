// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GE_MEEC/MEEC_IsElement.h"
#include "GAS/MAttributeSet.h"
#include "MTypes/MGameplayEffectContext.h"
#include "AbilitySystemComponent.h"
#include "MGameplayTags.h"
#include "MTypes/GA_ElementDataWrapper.h"
#include  "Abilities/GameplayAbilityTargetTypes.h"

/*struct FWDamageCapture
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(AttackPower);
	DECLARE_ATTRIBUTE_CAPTUREDEF(IceAccumulation);


	FWDamageCapture()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMAttributeSet, AttackPower, Source, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UMAttributeSet, IceAccumulation , Target, false);
		
	}
};

static const FWDamageCapture& GetDamageCapture()
{
	static FWDamageCapture DamageCapture;
	return DamageCapture;
}

*/
UMEEC_IsElement::UMEEC_IsElement()
{
	
}


void UMEEC_IsElement::Execute_Implementation(
    const FGameplayEffectCustomExecutionParameters& ExecutionParams,
    FGameplayEffectCustomExecutionOutput& OutExecutionOutput
) const
{
    Super::Execute_Implementation(ExecutionParams, OutExecutionOutput);

    // 获取目标 ASC 和 AttributeSet
    UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();

    if (!TargetASC)
    {
        UE_LOG(LogTemp, Error, TEXT("目标 ASC 或 AttributeSet 无效！"));
        return;
    }

    // 从 Context 获取自定义数据
    const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
    const FMGameplayEffectContext* MContext = static_cast<FMGameplayEffectContext*>(Spec.GetContext().Get());
    
    if (!MContext)
    {
        UE_LOG(LogTemp, Error, TEXT("自定义 Context 无效！"));
        return;
    }
    
  //在这里判断是否有元素反应，同时返回tag用于传递
        FGameplayEventData EventData;
        EventData.EventTag = IsElement(MContext->ElementData, TargetASC);
        EventData.Instigator = MContext->GetInstigator();
   
        
        // 封装自定义数据
        
        EventData.OptionalObject = NewObject<UGA_ElementDataWrapper>(GetTransientPackage());
        static_cast<UGA_ElementDataWrapper*>(EventData.OptionalObject)->ElementData = MContext->ElementData;
        
        // 6. 发送事件到目标Actor
        FScopedPredictionWindow PredictionWindow(TargetASC); // 网络预测支持
        TargetASC->HandleGameplayEvent(
            EventData.EventTag,
            &EventData
        );
}
    




FGameplayTag UMEEC_IsElement::IsElement(const FGA_Element ElementData,const  UAbilitySystemComponent* TargetASC) const
{
    //通过判断目标身上是否有cdtag，cdtag通过附着元素后添加一个带有持续时间的原gatag。
    //如果有cdtag，那么发送hit.normal.hascd，受击ga接受到这个tag后，仅进行伤害计算，而不进行元素反应相关逻辑。
	/*如果没有cdtag，那么表示该次攻击有元素附着，判断是否有元素反应发生。如果没有，那么发送hit.normal. attach。
		*受击ga受到后，添加cdtag，添加元素量，同时添加附着元素tag，has.ice，这个时候还需要判断是否已经有元素附着了，
		*如果有元素附着tag has.ice。那么只修改元素量，不添加新的衰减ge，如果没有那么才会添加新的衰减ge，从而实现衰减ge的继承。衰减ge是一个无限的，
   如果有元素反应发生，那么发生对应的元素反应事件HitReact.evaporation。然后在受击ga中减少对应的元素量，修改该次伤害数值。*/
    if (TargetASC->HasMatchingGameplayTag(ElementData.AbilityTag))
    {
        return MTags::HitReact_Normal_HasCD;
    }
	
	//冰元素攻击反应逻辑，和检测有无火水标签
	if (ElementData.Element_Type == FName(TEXT("Ice"))) 
    {
	    if(TargetASC->HasMatchingGameplayTag(MTags::State_Fire))
	    {
		    return MTags::HitReact_Melt;
	    }else if(TargetASC->HasMatchingGameplayTag(MTags::State_Water))
	    {
		    return MTags::HitReact_Freeze;
	    }
	    
	    	return MTags::HitReact_Normal_Attach;
	    
    }
	
   //火元素攻击逻辑
	if(ElementData.Element_Type== FName(TEXT("Fire")))
    {
		if(TargetASC->HasMatchingGameplayTag(MTags::State_Ice))
		{
			return MTags::HitReact_Melt;
		}else if(TargetASC->HasMatchingGameplayTag(MTags::State_Water))
		{
			return MTags::HitReact_Eva;
		}
		
		return MTags::HitReact_Normal_Attach;
		
    }

	//水元素攻击逻辑
	if(ElementData.Element_Type== FName(TEXT("Water")))
    {
		if(TargetASC->HasMatchingGameplayTag(MTags::State_Fire))
		{
			return MTags::HitReact_Eva;
		}else if(TargetASC->HasMatchingGameplayTag(MTags::State_Ice))
		{
			return MTags::HitReact_Freeze;
		}
		
			return MTags::HitReact_Normal_Attach;
		
    }
	return MTags::HitReact_Normal_HasCD;
    
}

