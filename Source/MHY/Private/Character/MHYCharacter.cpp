// Copyright Epic Games, Inc. All Rights Reserved.

#include "Character/MHYCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "DataAssets/DataAsset_InputConfig.h"
#include "Components/Input/MInputComponent.h"
#include "MGameplayTags.h"
#include "EnhancedInputComponent.h"
#include "GAS/MAbilitySystemComponent.h"
#include "EnhancedInputSubsystems.h"
#include "DataAssets/StartUpData/DataAssets_PlayStartDA.h"
#include "InputActionValue.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// AMHYCharacter

AMHYCharacter::AMHYCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void AMHYCharacter::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();
}

void AMHYCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!CharacterStartUpData.IsNull())
	{
		if (UDataAsset_StartUpDataBase* LoadedData = CharacterStartUpData.LoadSynchronous())
		{
			int32 AbilityApplyLevel = 1;

			// Grants an Abilities
			LoadedData->GiveToAbilitySystemComponent(MAbilitySystemComponent, AbilityApplyLevel);
		}
	}
	
}

//////////////////////////////////////////////////////////////////////////
// Input

void AMHYCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	checkf(InputConfigDataAsset, TEXT("Forgot to assign a valid data asset as input config"));

	const ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

	check(Subsystem);

	Subsystem->AddMappingContext(InputConfigDataAsset->DefaultMappingContext, 0);

	UMInputComponent* MInputComponent = CastChecked<UMInputComponent>(PlayerInputComponent);

	MInputComponent->BindNativeInputAction(InputConfigDataAsset, MTags::Input_Move, ETriggerEvent::Triggered, this, &ThisClass::Move);
	MInputComponent->BindNativeInputAction(InputConfigDataAsset, MTags::Input_Look, ETriggerEvent::Triggered, this, &ThisClass::Look);
	
	MInputComponent->BindAbilityInputAction(InputConfigDataAsset, this, &ThisClass::Input_AbilityInputTriggered, &ThisClass::Input_AbilityInputCanceled);

}

void AMHYCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	
		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AMHYCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AMHYCharacter::Input_AbilityInputTriggered(FGameplayTag InInputTag)
{
	//UE_LOG(LogTemp, Warning, TEXT("Ability Activated! longInputTag: %s"), *InInputTag.ToString());
	// Debug::Print(InInputTag.ToString());
	if (!ensure(MAbilitySystemComponent)) return;
	MAbilitySystemComponent->OnAbilityInputPressed(InInputTag);
}

void AMHYCharacter::Input_AbilityInputCanceled(FGameplayTag InInputTag)
{
	//UE_LOG(LogTemp, Warning, TEXT("Ability Activated! shortInputTag: %s"), *InInputTag.ToString());
	if (!ensure(MAbilitySystemComponent)) return;
	MAbilitySystemComponent->OnAbilityInputPressed(InInputTag);
	/*if (!ensure(MAbilitySystemComponent)) return;
	MAbilitySystemComponent->OnAbilityInputReleased(InInputTag);*/
}
