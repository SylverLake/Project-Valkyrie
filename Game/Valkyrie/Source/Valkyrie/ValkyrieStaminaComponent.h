#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ValkyrieStaminaComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FValkyrieOnStaminaChanged, float, NewStamina);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FValkyrieOnSprintDepleted);

UCLASS(ClassGroup = (Valkyrie), meta = (BlueprintSpawnableComponent))
class VALKYRIE_API UValkyrieStaminaComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UValkyrieStaminaComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Stamina")
	float MaxStamina = 100.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Stamina")
	float SprintDrainPerSecond = 15.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Stamina")
	float RegenPerSecond = 10.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Stamina")
	float RegenDelaySeconds = 2.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Stamina")
	float MinStaminaToStartSprint = 10.0f;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentStamina, BlueprintReadOnly, Category = "Valkyrie|Stamina")
	float CurrentStamina = 100.0f;

	UPROPERTY(BlueprintAssignable, Category = "Valkyrie|Stamina")
	FValkyrieOnStaminaChanged OnStaminaChanged;

	UPROPERTY(BlueprintAssignable, Category = "Valkyrie|Stamina")
	FValkyrieOnSprintDepleted OnSprintDepleted;

	bool CanStartSprint() const;
	void SetSprinting(bool bNewWantsSprint);
	bool IsSprinting() const { return bWantsSprint; }

protected:
	UFUNCTION()
	void OnRep_CurrentStamina();

	bool bWantsSprint = false;
	float LastDrainTimeSeconds = -1000.0f;
};
