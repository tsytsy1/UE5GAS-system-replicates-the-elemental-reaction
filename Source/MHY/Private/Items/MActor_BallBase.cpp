// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/MActor_BallBase.h"
#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "MFunctionLibrary.h"
#include "Character/MEnemyCharacter.h"
#include "MGameplayTags.h"
#include "AbilitySystemBlueprintLibrary.h"

// Sets default values
AMActor_BallBase::AMActor_BallBase()
{
	PrimaryActorTick.bCanEverTick = true;

	PrimaryActorTick.bCanEverTick = false;

	ProjectileCollisionBox = CreateDefaultSubobject<UBoxComponent>("ProjectileCollisionBox");
	SetRootComponent(ProjectileCollisionBox);
	ProjectileCollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ProjectileCollisionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	ProjectileCollisionBox->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	ProjectileCollisionBox->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	ProjectileCollisionBox->OnComponentHit.AddUniqueDynamic(this, &ThisClass::OnProjectileHit);
	ProjectileCollisionBox->OnComponentBeginOverlap.AddUniqueDynamic(this, &ThisClass::OnProjectileBeginOverlap);

	BallMesh = CreateDefaultSubobject<UStaticMeshComponent>("BallMeshComponent");
	BallMesh->SetupAttachment(GetRootComponent());

	ProjectileMovementComp						   = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovementComponent");
	ProjectileMovementComp->InitialSpeed		   = 700.f;
	ProjectileMovementComp->MaxSpeed			   = 900.f;
	ProjectileMovementComp->Velocity			   = FVector(1.f, 0.f, 0.f);
	ProjectileMovementComp->ProjectileGravityScale = 0.f;

	InitialLifeSpan = 4.f;
}

// Called when the game starts or when spawned
void AMActor_BallBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AMActor_BallBase::OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	APawn* HitPawn = Cast<AMEnemyCharacter>(OtherActor);

	if (!HitPawn )
	{
		Destroy();
		return;
	}
	
	if (GEIsElementHandle.IsValid())
	{
		// Handle 有效，可以安全使用
		const bool bWasApplied = UMFunctionLibrary::ApplyGameplayEffectSpecHandleToTargetActor(
			GetInstigator(), 
			HitPawn, 
			GEIsElementHandle
		);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("GEIsElementHandle 无效！"));
	}
	
	Destroy();
}

void AMActor_BallBase::OnProjectileBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
}

void AMActor_BallBase::HandleApplyProjectileDamage(APawn* InHitPawn, const FGameplayEventData& InPayload)
{
}




