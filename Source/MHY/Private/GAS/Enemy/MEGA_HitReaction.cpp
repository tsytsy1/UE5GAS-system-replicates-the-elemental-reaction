// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Enemy/MEGA_HitReaction.h"

#include "MGameplayTags.h"
#include "GAS/MAbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Character/MBaseCharacter.h"
#include "MTypes/GA_ElementDataWrapper.h"
#include "MTypes/MStructTypes.h"
#include "MTypes/MGameplayEffectContext.h"


void UMEGA_HitReaction::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                        const FGameplayAbilityActorInfo* ActorInfo, 
                                        const FGameplayAbilityActivationInfo ActivationInfo,
                                        const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    // 确保有有效的ASC
    UMAbilitySystemComponent* OwnASC =  GetMAbilitySystemComponentFromActorInfo();
    if (!OwnASC || !OwnASC->IsOwnerActorAuthoritative())
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, false,false);
        return;
    }
    AActor* SourceActor = nullptr;
    //提取数据
    if (TriggerEventData)
    {
        // 获取Instigator（来源Actor）
        SourceActor = const_cast<AActor*>(TriggerEventData->Instigator.Get());
    

        // 提取自定义数据
        const UGA_ElementDataWrapper* ElementWrapper = Cast<UGA_ElementDataWrapper>(TriggerEventData->OptionalObject);
        if (ElementWrapper)
        {
            Hit_ElementData = ElementWrapper->ElementData;
            ReactionTag = TriggerEventData->EventTag;
            Hit_ElementData.ReactionTag = TriggerEventData->EventTag;
        }
    }
    
    if(ReactionTag==MTags::HitReact_Normal_HasCD)
    {
        OnHasCDEvent( SourceActor);
    }
    else if(ReactionTag==MTags::HitReact_Normal_Attach)
    {
        OnAttachEvent( SourceActor);
    }
    else if(ReactionTag==MTags::HitReact_Eva)
    {
        OnEvaEvent(  SourceActor);
    }
    else if(ReactionTag== MTags::HitReact_Melt)
    {
        OnMeltEvent( SourceActor);
    }
    else if(ReactionTag == MTags::HitReact_Freeze)
    {
        OnFreezeEvent( SourceActor);
    }
    
    K2_EndAbility();
    
}

void UMEGA_HitReaction::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}



void UMEGA_HitReaction::OnHasCDEvent( AActor* SourceActor)
{
    //添加cdtag（持续），处理伤害（实时），处理衰减（无限）和元素附着tag（无限），处理元素量（实时）
    
    // // 处理冷却逻辑...仅进行伤害计算
    UE_LOG(LogTemp, Warning, TEXT("冷却中！"));
    UMAbilitySystemComponent* OwnASC =  GetMAbilitySystemComponentFromActorInfo();
    
 
   FGameplayEffectSpecHandle GEDamage_Handle = MakeGEHandle(EffectClass_Damage,Hit_ElementData,SourceActor);
   OwnASC->ApplyGameplayEffectSpecToTarget(*GEDamage_Handle.Data,OwnASC);
   
}

void UMEGA_HitReaction::OnAttachEvent( AActor* SourceActor)
{
    //添加cdtag（持续），处理伤害（实时），处理衰减（无限）和元素附着tag（无限），处理元素量（实时）

    //添加cdtag（持续）
    UMAbilitySystemComponent* OwnASC =  GetMAbilitySystemComponentFromActorInfo();
    UE_LOG(LogTemp, Warning, TEXT("新元素附着触发！"));
    FGameplayEffectSpecHandle GECD_Handle = MakeGEHandle(EffectClass_CDTag,Hit_ElementData,SourceActor);
    if (GECD_Handle .IsValid()) {
        // 从上下文提取Tag并动态添加到GrantedTags
        FGameplayTag GA_CDTag = Hit_ElementData.AbilityTag;
        GECD_Handle.Data->DynamicGrantedTags.AddTag(GA_CDTag); 
    }
    OwnASC->ApplyGameplayEffectSpecToTarget(*GECD_Handle.Data,OwnASC);
    
    //处理伤害
    FGameplayEffectSpecHandle GEDamage_Handle = MakeGEHandle(EffectClass_Damage,Hit_ElementData,SourceActor);
    OwnASC->ApplyGameplayEffectSpecToTarget(*GEDamage_Handle.Data,OwnASC);

    //处理元素量
    FGameplayEffectSpecHandle GEValue_Handle = MakeGEHandle(EffectClass_Value,Hit_ElementData,SourceActor);
    OwnASC->ApplyGameplayEffectSpecToTarget(*GEValue_Handle.Data,OwnASC);

    //处理衰减和附着tag(假如没有找到对应元素类型的handle，那么说明还没有衰减，创建一个衰减，附着一个tag，然后将这个类型（name）存储在asc中
    //当属性集中元素衰减为0时，广播对应的name，然后asc中移除这个handle
    if(!OwnASC->GetGEHandleByName(Hit_ElementData.Element_Type).IsValid())
    {
        FGameplayEffectSpecHandle GEDecay_Handle = MakeGEHandle(EffectClass_Decay,Hit_ElementData,SourceActor);
        if (GEDecay_Handle.IsValid()) {
            // 从上下文提取Tag并动态添加到GrantedTags
            FGameplayTag GA_AttachTag = OwnASC->GetElementTagByName(Hit_ElementData.Element_Type);
            GEDecay_Handle.Data->DynamicGrantedTags.AddTag(GA_AttachTag);
            FActiveGameplayEffectHandle ActiveHandle = OwnASC->ApplyGameplayEffectSpecToTarget(*GEDecay_Handle.Data,OwnASC);
            OwnASC->ElementName_GEMap.Add(Hit_ElementData.Element_Type,ActiveHandle);
        }
    }
    
    
   /* FGameplayEffectSpecHandle GEDecay_Handle = MakeGEHandle(EffectClass_Decay,Hit_ElementData,SourceActor);
    OwnASC->ApplyGameplayEffectSpecToTarget(*GEValue_Handle.Data,OwnASC);*/
    
    
}

void UMEGA_HitReaction::OnEvaEvent( AActor* SourceActor)
{
    //添加cdtag（持续），处理伤害（实时），处理衰减（无限）和元素附着tag（无限），处理元素量（实时）
    //添加cdtag（持续），处理伤害，处理元素量，
    UE_LOG(LogTemp, Warning, TEXT("蒸发反应触发！"));

    //cd
    UMAbilitySystemComponent* OwnASC =  GetMAbilitySystemComponentFromActorInfo();
    FGameplayEffectSpecHandle GECD_Handle = MakeGEHandle(EffectClass_CDTag,Hit_ElementData,SourceActor);
    if (GECD_Handle .IsValid()) {
        // 从上下文提取Tag并动态添加到GrantedTags
        FGameplayTag GA_CDTag = Hit_ElementData.AbilityTag;
        GECD_Handle.Data->DynamicGrantedTags.AddTag(GA_CDTag); 
    }
    OwnASC->ApplyGameplayEffectSpecToTarget(*GECD_Handle.Data,OwnASC);

    //处理伤害
    FGameplayEffectSpecHandle GEDamage_Handle = MakeGEHandle(EffectClass_Damage,Hit_ElementData,SourceActor);
    OwnASC->ApplyGameplayEffectSpecToTarget(*GEDamage_Handle.Data,OwnASC);

    
    //处理元素量
    FGameplayEffectSpecHandle GEValue_Handle = MakeGEHandle(EffectClass_Value,Hit_ElementData,SourceActor);
    OwnASC->ApplyGameplayEffectSpecToTarget(*GEValue_Handle.Data,OwnASC);
  
   
}

void UMEGA_HitReaction::OnMeltEvent( AActor* SourceActor)
{
    UE_LOG(LogTemp, Warning, TEXT("融化反应触发！"));
   
    //cd
    UMAbilitySystemComponent* OwnASC =  GetMAbilitySystemComponentFromActorInfo();
    FGameplayEffectSpecHandle GECD_Handle = MakeGEHandle(EffectClass_CDTag,Hit_ElementData,SourceActor);
    if (GECD_Handle .IsValid()) {
        // 从上下文提取Tag并动态添加到GrantedTags
        FGameplayTag GA_CDTag = Hit_ElementData.AbilityTag;
        GECD_Handle.Data->DynamicGrantedTags.AddTag(GA_CDTag); 
    }
    OwnASC->ApplyGameplayEffectSpecToTarget(*GECD_Handle.Data,OwnASC);

    //处理伤害
    FGameplayEffectSpecHandle GEDamage_Handle = MakeGEHandle(EffectClass_Damage,Hit_ElementData,SourceActor);
    OwnASC->ApplyGameplayEffectSpecToTarget(*GEDamage_Handle.Data,OwnASC);

    
    //处理元素量
    FGameplayEffectSpecHandle GEValue_Handle = MakeGEHandle(EffectClass_Value,Hit_ElementData,SourceActor);
    OwnASC->ApplyGameplayEffectSpecToTarget(*GEValue_Handle.Data,OwnASC);
   
}

void UMEGA_HitReaction::OnFreezeEvent( AActor* SourceActor)
{
    UE_LOG(LogTemp, Warning, TEXT("冻结反应触发！"));
    
    //添加cdtag（持续），处理伤害（实时），处理衰减（无限）和元素附着tag（无限），处理元素量（实时）
    //添加cd，处理衰减（无限）和元素附着tag（无限），处理元素量（实时）
    //cd
    UMAbilitySystemComponent* OwnASC =  GetMAbilitySystemComponentFromActorInfo();
    FGameplayEffectSpecHandle GECD_Handle = MakeGEHandle(EffectClass_CDTag,Hit_ElementData,SourceActor);
    if (GECD_Handle .IsValid()) {
        // 从上下文提取Tag并动态添加到GrantedTags
        FGameplayTag GA_CDTag = Hit_ElementData.AbilityTag;
        GECD_Handle.Data->DynamicGrantedTags.AddTag(GA_CDTag); 
    }
    OwnASC->ApplyGameplayEffectSpecToTarget(*GECD_Handle.Data,OwnASC);
    

    //处理伤害
    FGameplayEffectSpecHandle GEDamage_Handle = MakeGEHandle(EffectClass_Damage,Hit_ElementData,SourceActor);
    OwnASC->ApplyGameplayEffectSpecToTarget(*GEDamage_Handle.Data,OwnASC);

    //处理元素量
    FGameplayEffectSpecHandle GEValue_Handle = MakeGEHandle(EffectClass_Value,Hit_ElementData,SourceActor);
    OwnASC->ApplyGameplayEffectSpecToTarget(*GEValue_Handle.Data,OwnASC);

    //处理衰减
    Hit_ElementData.Element_Type = FName(TEXT("Frost"));
    if(!OwnASC->GetGEHandleByName(Hit_ElementData.Element_Type).IsValid())
    {
        FGameplayEffectSpecHandle GEDecay_Handle = MakeGEHandle(EffectClass_Decay,Hit_ElementData,SourceActor);
        if (GEDecay_Handle.IsValid()) {
            // 从上下文提取Tag并动态添加到GrantedTags
            FGameplayTag GA_AttachTag = OwnASC->GetElementTagByName(Hit_ElementData.Element_Type);
            GEDecay_Handle.Data->DynamicGrantedTags.AddTag(GA_AttachTag);
            FActiveGameplayEffectHandle ActiveHandle = OwnASC->ApplyGameplayEffectSpecToTarget(*GEDecay_Handle.Data,OwnASC);
            OwnASC->ElementName_GEMap.Add(Hit_ElementData.Element_Type,ActiveHandle);
        }
    }
   
}

FGameplayEffectSpecHandle UMEGA_HitReaction::MakeGEHandle(TSubclassOf<UGameplayEffect> EffectClass,
    FGA_Element ElementData,AActor* SourceActor) const
{
   // UE_LOG(LogTemp, Warning, TEXT("制作gehandle"));
    ensure(SourceActor);
    ensure(EffectClass);
    UAbilitySystemComponent* OwnASC = GetAbilitySystemComponentFromActorInfo();
    
    // 创建自定义 Context
    FMGameplayEffectContext* MContext = new FMGameplayEffectContext();
    MContext->ElementData = ElementData;
    
    // 初始化 ContextHandle
    FGameplayEffectContextHandle ContextHandle(MContext); // 直接构造
	
    ContextHandle.AddSourceObject(SourceActor);
    ContextHandle.AddInstigator(SourceActor, SourceActor);
   

    // 创建 EffectSpec
    FGameplayEffectSpecHandle EffectSpecHandle = OwnASC->MakeOutgoingSpec(EffectClass, GetAbilityLevel(), ContextHandle);
    //UE_LOG(LogTemp, Warning, TEXT("制作完了gehandle"));
    return EffectSpecHandle;
}

