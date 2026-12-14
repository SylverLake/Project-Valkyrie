#include "ValkyrieStaminaComponent.h"

#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"

UValkyrieStaminaComponent::UValkyrieStaminaComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
}

void UValkyrieStaminaComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UValkyrieStaminaComponent, CurrentStamina);
}

void UValkyrieStaminaComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AActor* Owner = GetOwner();
	if (!Owner || !Owner->HasAuthority())
	{
		return;
	}

	const float Now = Owner->GetWorld()->GetTimeSeconds();

	if (bWantsSprint && CurrentStamina > 0.0f)
	{
		CurrentStamina = FMath::Max(CurrentStamina - SprintDrainPerSecond * DeltaTime, 0.0f);
		LastDrainTimeSeconds = Now;
		OnRep_CurrentStamina();

		if (CurrentStamina <= 0.0f)
		{
			bWantsSprint = false;
			OnSprintDepleted.Broadcast();
		}
	}
	else if (!bWantsSprint && CurrentStamina < MaxStamina && (Now - LastDrainTimeSeconds) >= RegenDelaySeconds)
	{
		CurrentStamina = FMath::Min(CurrentStamina + RegenPerSecond * DeltaTime, MaxStamina);
		OnRep_CurrentStamina();
	}
}

bool UValkyrieStaminaComponent::CanStartSprint() const
{
	const AActor* Owner = GetOwner();
	return Owner && Owner->HasAuthority() && CurrentStamina >= MinStaminaToStartSprint;
}

void UValkyrieStaminaComponent::SetSprinting(bool bNewWantsSprint)
{
	AActor* Owner = GetOwner();
	if (!Owner || !Owner->HasAuthority())
	{
		return;
	}

	if (bNewWantsSprint && !CanStartSprint())
	{
		bNewWantsSprint = false;
	}

	if (bNewWantsSprint)
	{
		LastDrainTimeSeconds = Owner->GetWorld()->GetTimeSeconds();
	}

	bWantsSprint = bNewWantsSprint;
}

void UValkyrieStaminaComponent::OnRep_CurrentStamina()
{
	OnStaminaChanged.Broadcast(CurrentStamina);
}
