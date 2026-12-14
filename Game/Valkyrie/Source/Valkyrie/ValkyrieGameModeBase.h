#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ValkyrieGameModeBase.generated.h"

UCLASS()
class VALKYRIE_API AValkyrieGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AValkyrieGameModeBase();

	void NotifyPlayerDeath(AController* InstigatedBy, AController* DeadController);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Valkyrie|Respawn", meta = (ClampMin = "0"))
	float RespawnDelaySeconds = 3.0f;

protected:
	void RespawnPlayer(AController* DeadController);
};
