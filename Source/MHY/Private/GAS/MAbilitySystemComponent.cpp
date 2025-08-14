// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/MAbilitySystemComponent.h"
#include "MGameplayTags.h"

UMAbilitySystemComponent::UMAbilitySystemComponent()
{
	InitializeElementName_TagMap();
}

void UMAbilitySystemComponent::BeginPlay()
{
	Super::BeginPlay();
	OnElementDecayEndedDelegate.AddUObject(this, &UMAbilitySystemComponent::HandleElementDecayEnded);
}

void UMAbilitySystemComponent::OnAbilityInputPressed(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid()) return;

	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (!AbilitySpec.DynamicAbilityTags.HasTagExact(InInputTag)) continue;

		if (AbilitySpec.IsActive())
		{
			//UE_LOG(LogTemp, Warning, TEXT("gacance"));
			CancelAbilityHandle(AbilitySpec.Handle);
		}
		else
		{
			//UE_LOG(LogTemp, Warning, TEXT("gaactive"));
			TryActivateAbility(AbilitySpec.Handle);
		}
	}
}

void UMAbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid() ) return;

	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InInputTag) && AbilitySpec.IsActive())
		{
			CancelAbilityHandle(AbilitySpec.Handle);
		}
	}
}

bool UMAbilitySystemComponent::TryActivateAbilityByTag(FGameplayTag AbilityTagToActivate)
{
	ensure(AbilityTagToActivate.IsValid());

	TArray<FGameplayAbilitySpec*> FoundAbilitySpecs;
	GetActivatableGameplayAbilitySpecsByAllMatchingTags(AbilityTagToActivate.GetSingleTagContainer(), FoundAbilitySpecs);

	if (!FoundAbilitySpecs.IsEmpty())
	{
		const int32 RandomAbilityIndex		 = FoundAbilitySpecs.Num() > 1 ? FMath::RandRange(0, FoundAbilitySpecs.Num() - 1) : 0;
		FGameplayAbilitySpec* SpecToActivate = FoundAbilitySpecs[RandomAbilityIndex];

		check(SpecToActivate);

		if (!SpecToActivate->IsActive())
		{
			return TryActivateAbility(SpecToActivate->Handle);
		}
	}

	return false;
}

bool UMAbilitySystemComponent::TryActivateAbilityByTagExact(FGameplayTag AbilityTagToActivate)
{
	ensure(AbilityTagToActivate.IsValid());

	const FGameplayAbilitySpec* FoundAbilitySpec = FindAbilitySpecFromTag(AbilityTagToActivate);

	if (!FoundAbilitySpec) return false;

	return TryActivateAbility(FoundAbilitySpec->Handle);
}


FGameplayAbilitySpec* UMAbilitySystemComponent::FindAbilitySpecFromTag(FGameplayTag Tag) const
{
	for (const FGameplayAbilitySpec& Spec : ActivatableAbilities.Items)
	{
		if (Spec.Ability && Spec.Ability->AbilityTags.HasTagExact(Tag))
		{
			return const_cast<FGameplayAbilitySpec*>(&Spec);
		}
	}

	return nullptr;
}

FGameplayTag UMAbilitySystemComponent::GetElementTagByName(const FName& ElementName) const
{
	const FGameplayTag* FoundTag = ElementName_TagMap.Find(ElementName);
    
	// 如果找到则返回标签，否则返回空标签
	return FoundTag ? *FoundTag : FGameplayTag();

}

FActiveGameplayEffectHandle UMAbilitySystemComponent::GetGEHandleByName(const FName& ElementName) const
{
	const FActiveGameplayEffectHandle* FoundHandle = ElementName_GEMap.Find(ElementName);
    
	// 如果找到则返回，否则返回空
	return FoundHandle? *FoundHandle : FActiveGameplayEffectHandle();
	
}


void UMAbilitySystemComponent::HandleElementDecayEnded(FName ElementType)
{
	FActiveGameplayEffectHandle GEHandle = GetGEHandleByName(ElementType);
    
	// 2. 如果 Handle 有效，移除对应的 GE
	if (GEHandle.IsValid())
	{
		RemoveActiveGameplayEffect(GEHandle);
        
		// 3. 从映射表中移除记录
		ElementName_GEMap.Remove(ElementType);
	}
}

void UMAbilitySystemComponent::InitializeElementName_TagMap()
{
	ElementName_TagMap.Add(TEXT("Ice"), MTags::State_Ice);
	ElementName_TagMap.Add(TEXT("Fire"), MTags::State_Fire);
	ElementName_TagMap.Add(TEXT("Water"), MTags::State_Water);
	ElementName_TagMap.Add(TEXT("Frost"), MTags::State_Frost);
}
