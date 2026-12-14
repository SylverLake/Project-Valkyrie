#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ValkyrieHealthComponent.generated.h"

class AController;
class UDamageType;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FValkyrieOnHealthChanged, float, NewHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FValkyrieOnDeath, AController*, InstigatedBy);

UCLASS(ClassGroup = (Valkyrie), meta = (BlueprintSpawnableComponent))
class VALKYRIE_API UValkyrieHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UValkyrieHealthComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Health")
	float MaxHealth = 100.0f;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentHealth, BlueprintReadOnly, Category = "Valkyrie|Health")
	float CurrentHealth = 100.0f;

	UPROPERTY(BlueprintAssignable, Category = "Valkyrie|Health")
	FValkyrieOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Valkyrie|Health")
	FValkyrieOnDeath OnDeath;

	bool IsDead() const { return bIsDead; }

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void HandleTakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);

	UFUNCTION()
	void OnRep_CurrentHealth();

	bool bIsDead = false;
};
