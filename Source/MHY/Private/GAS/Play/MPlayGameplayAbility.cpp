// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Play/MPlayGameplayAbility.h"
#include "Character/MHYCharacter.h"
#include "Controllers/MPlayerController.h"
#include "Items/MActor_BallBase.h"
#include "GAS/MAbilitySystemComponent.h"
#include "MTypes/MGameplayEffectContext.h"

void UMPlayGameplayAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	//UE_LOG(LogTemp, Warning, TEXT("bParsedTag: %s"), bParsedTag? TEXT("True") : TEXT("False"));

	// 检测存在
	if (!ElementBallClass)
	{
		UE_LOG(LogTemp, Error, TEXT("ElementBallClass is not set in %s"), *GetName());
		return;
	}


	AMHYCharacter* Character = GetPlayCharacterFromActorInfo();
	if (!Character)
	{
		return;
	}

	AMPlayerController* PlayerController = GetMPlayerControllerFromActorInfo();
	if (!PlayerController)
	{
		return;
	}

	// 生成球位置
	FVector SpawnLocation = Character->GetActorLocation() + Character->GetActorForwardVector() * 100.0f;
	FRotator SpawnRotation = Character->GetActorRotation();

	// 设置参数
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = Character;
	SpawnParams.Instigator = Character;

	// 生成球体
	AMActor_BallBase* Elementball = GetWorld()->SpawnActor<AMActor_BallBase>(ElementBallClass, SpawnLocation, SpawnRotation, SpawnParams);
	Elementball->SetGEIsElementHandle(MakeGEIsElementHandle());
	EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
	
}

FGameplayEffectSpecHandle UMPlayGameplayAbility::MakeGEIsElementHandle() const
{
	ensure(EffectClass_IsElement);
    
	const UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	AActor* AvatarActor = GetAvatarActorFromActorInfo();

	// 创建自定义 Context
	FMGameplayEffectContext* MContext = new FMGameplayEffectContext();
	MContext->ElementData = Element_Par;
    
	// 初始化 ContextHandle
	FGameplayEffectContextHandle ContextHandle(MContext); // 直接构造
	
	ContextHandle.AddSourceObject(AvatarActor);
	ContextHandle.AddInstigator(AvatarActor, AvatarActor);

	// 创建 EffectSpec
	FGameplayEffectSpecHandle EffectSpecHandle = ASC->MakeOutgoingSpec(EffectClass_IsElement, GetAbilityLevel(), ContextHandle);
	/*UE_LOG(LogTemp, Error, TEXT("ga中对应的属性：%s"), *MContext->ElementData.Element_Type.ToString());
	UE_LOG(LogTemp, Error, TEXT("ga中对应的属性量：%d"), MContext->ElementData.Element_Power);
	UE_LOG(LogTemp, Error, TEXT("ga中对应的ga名称：%s"), *MContext->ElementData.AbilityTag.ToString());*/
	return EffectSpecHandle;
}


void UMPlayGameplayAbility::OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnAvatarSet(ActorInfo, Spec);
	//UE_LOG(LogTemp, Warning, TEXT("bParsedTag: %s"), bParsedTag? TEXT("True") : TEXT("False"));

	if (!bParsedTag && Spec.Ability->AbilityTags.Num() > 0)
	{
		ParseElementFromTag(Spec.Ability->AbilityTags.First());
		bParsedTag = true;
	}
}


void UMPlayGameplayAbility::ParseElementFromTag(const FGameplayTag& AbilityTag)
{
	
	static const TCHAR* Delimiter = TEXT(".");
	FString TagStr = AbilityTag.ToString();
	TArray<FString> Parts;
	TagStr.ParseIntoArray(Parts, Delimiter, true);
	Element_Par.AbilityTag = AbilityTag;

	if (Parts.Num() >= 3)
	{
		Element_Par.Element_Type = FName(*Parts[1]);
		Element_Par.Element_Power = static_cast<int8>(FCString::Atoi(*Parts[2]));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid Ability Tag format: %s"), *TagStr);
	}
}

AMHYCharacter* UMPlayGameplayAbility::GetPlayCharacterFromActorInfo() 
{
	if(!CachedMHYCharacter.IsValid())
	{
		CachedMHYCharacter = Cast<AMHYCharacter>(CurrentActorInfo->AvatarActor);
	}
	return CachedMHYCharacter.IsValid()?CachedMHYCharacter.Get():nullptr;
	
}

AMPlayerController* UMPlayGameplayAbility::GetMPlayerControllerFromActorInfo()
{
	if(!CachedMPlayerController.IsValid())
	{
		CachedMPlayerController = Cast<AMPlayerController>(CurrentActorInfo->PlayerController);
	}
	return CachedMPlayerController.IsValid()?CachedMPlayerController.Get():nullptr;
	
}

