#include "ValkyrieCharacter.h"

#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "LocalPlayer.h"
#include "Net/UnrealNetwork.h"
#include "ValkyrieGameModeBase.h"
#include "ValkyrieHealthComponent.h"
#include "ValkyrieStaminaComponent.h"

AValkyrieCharacter::AValkyrieCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	bUseControllerRotationYaw = true;
	bCanCrouch = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	HealthComponent = CreateDefaultSubobject<UValkyrieHealthComponent>(TEXT("HealthComponent"));
	StaminaComponent = CreateDefaultSubobject<UValkyrieStaminaComponent>(TEXT("StaminaComponent"));

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->MaxWalkSpeedCrouched = CrouchSpeed;
}

void AValkyrieCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AValkyrieCharacter, bIsSprinting);
	DOREPLIFETIME(AValkyrieCharacter, bIsProne);
}

void AValkyrieCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (const APlayerController* PC = Cast<APlayerController>(Controller))
	{
		if (const ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
			{
				if (DefaultMappingContext)
				{
					Subsystem->AddMappingContext(DefaultMappingContext, MappingContextPriority);
				}
			}
		}
	}

	StandingCapsuleRadius = GetCapsuleComponent()->GetUnscaledCapsuleRadius();
	StandingCapsuleHalfHeight = GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
	StandingEyeHeight = BaseEyeHeight;

	if (StaminaComponent)
	{
		StaminaComponent->OnSprintDepleted.AddDynamic(this, &AValkyrieCharacter::HandleSprintDepleted);
	}

	if (HealthComponent)
	{
		HealthComponent->OnDeath.AddDynamic(this, &AValkyrieCharacter::HandleDeath);
	}
}

void AValkyrieCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AValkyrieCharacter::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AValkyrieCharacter::Look);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &AValkyrieCharacter::StartSprint);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &AValkyrieCharacter::StopSprint);
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, this, &AValkyrieCharacter::ToggleCrouch);
		EnhancedInputComponent->BindAction(ProneAction, ETriggerEvent::Started, this, &AValkyrieCharacter::ToggleProne);
	}
}

void AValkyrieCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (Axis.IsNearlyZero() || !Controller)
	{
		return;
	}

	const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, Axis.Y);
	AddMovementInput(RightDirection, Axis.X);
}

void AValkyrieCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (Axis.IsNearlyZero())
	{
		return;
	}

	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);
}

void AValkyrieCharacter::StartSprint()
{
	ServerSetSprinting(true);
}

void AValkyrieCharacter::StopSprint()
{
	ServerSetSprinting(false);
}

void AValkyrieCharacter::ServerSetSprinting_Implementation(bool bNewSprinting)
{
	if (bNewSprinting && (bIsProne || GetCharacterMovement()->bWantsToCrouch || !StaminaComponent || !StaminaComponent->CanStartSprint()))
	{
		bNewSprinting = false;
	}

	bIsSprinting = bNewSprinting;
	StaminaComponent->SetSprinting(bNewSprinting);
	ApplySpeed();
}

void AValkyrieCharacter::ToggleCrouch()
{
	if (bIsProne)
	{
		return;
	}

	if (GetCharacterMovement()->bWantsToCrouch)
	{
		UnCrouch();
	}
	else
	{
		Crouch();
	}
}

void AValkyrieCharacter::ToggleProne()
{
	ServerSetProne(!bIsProne);
}

void AValkyrieCharacter::ServerSetProne_Implementation(bool bNewProne)
{
	if (bNewProne == bIsProne)
	{
		return;
	}

	if (bNewProne)
	{
		UnCrouch();
		if (bIsSprinting)
		{
			bIsSprinting = false;
			if (StaminaComponent)
			{
				StaminaComponent->SetSprinting(false);
			}
		}
	}

	bIsProne = bNewProne;
	ApplyProne();
	ApplySpeed();
}

void AValkyrieCharacter::OnRep_Sprinting()
{
	ApplySpeed();
}

void AValkyrieCharacter::OnRep_Prone()
{
	ApplyProne();
	ApplySpeed();
}

void AValkyrieCharacter::HandleSprintDepleted()
{
	if (GetOwner() && GetOwner()->HasAuthority())
	{
		bIsSprinting = false;
		ApplySpeed();
	}
}

void AValkyrieCharacter::HandleDeath(AController* InstigatedBy)
{
	if (!HasAuthority())
	{
		return;
	}

	GetCharacterMovement()->StopMovementImmediately();

	if (AValkyrieGameModeBase* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<AValkyrieGameModeBase>() : nullptr)
	{
		GameMode->NotifyPlayerDeath(InstigatedBy, GetController());
	}
}

void AValkyrieCharacter::ApplySpeed()
{
	float NewSpeed = WalkSpeed;
	if (bIsSprinting && !bIsProne && !GetCharacterMovement()->bWantsToCrouch)
	{
		NewSpeed = SprintSpeed;
	}
	else if (bIsProne)
	{
		NewSpeed = ProneSpeed;
	}

	GetCharacterMovement()->MaxWalkSpeed = NewSpeed;
	GetCharacterMovement()->MaxWalkSpeedCrouched = CrouchSpeed;
}

void AValkyrieCharacter::ApplyProne()
{
	if (bIsProne)
	{
		GetCapsuleComponent()->SetCapsuleSize(StandingCapsuleRadius, ProneCapsuleHalfHeight);
		BaseEyeHeight = ProneEyeHeight;
	}
	else
	{
		GetCapsuleComponent()->SetCapsuleSize(StandingCapsuleRadius, StandingCapsuleHalfHeight);
		BaseEyeHeight = StandingEyeHeight;
	}
}
