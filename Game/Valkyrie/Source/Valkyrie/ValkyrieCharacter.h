#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "ValkyrieCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class UInputMappingContext;
class UValkyrieHealthComponent;
class UValkyrieStaminaComponent;

UCLASS()
class VALKYRIE_API AValkyrieCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AValkyrieCharacter();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Valkyrie|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Valkyrie|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Valkyrie|Vitals")
	TObjectPtr<UValkyrieHealthComponent> HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Valkyrie|Vitals")
	TObjectPtr<UValkyrieStaminaComponent> StaminaComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Input")
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Input")
	TObjectPtr<UInputAction> ProneAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Valkyrie|Input", meta = (ClampMin = "0"))
	int32 MappingContextPriority = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Movement", meta = (ClampMin = "0"))
	float WalkSpeed = 300.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Movement", meta = (ClampMin = "0"))
	float SprintSpeed = 500.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Movement", meta = (ClampMin = "0"))
	float CrouchSpeed = 150.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Movement", meta = (ClampMin = "0"))
	float ProneSpeed = 100.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Movement", meta = (ClampMin = "1"))
	float ProneCapsuleHalfHeight = 40.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Movement", meta = (ClampMin = "1"))
	float ProneEyeHeight = 30.0f;

	UPROPERTY(ReplicatedUsing = OnRep_Sprinting, BlueprintReadOnly, Category = "Valkyrie|Movement")
	bool bIsSprinting = false;

	UPROPERTY(ReplicatedUsing = OnRep_Prone, BlueprintReadOnly, Category = "Valkyrie|Movement")
	bool bIsProne = false;

protected:
	UFUNCTION(Server, Reliable)
	void ServerSetSprinting(bool bNewSprinting);

	UFUNCTION(Server, Reliable)
	void ServerSetProne(bool bNewProne);

	UFUNCTION()
	void OnRep_Sprinting();

	UFUNCTION()
	void OnRep_Prone();

	UFUNCTION()
	void HandleSprintDepleted();

	UFUNCTION()
	void HandleDeath(AController* InstigatedBy);

	void StartSprint();
	void StopSprint();
	void ToggleCrouch();
	void ToggleProne();
	void ApplySpeed();
	void ApplyProne();

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

	float StandingCapsuleRadius = 0.0f;
	float StandingCapsuleHalfHeight = 0.0f;
	float StandingEyeHeight = 0.0f;
};
