#include "ValkyrieGameModeBase.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"
#include "ValkyrieCharacter.h"

AValkyrieGameModeBase::AValkyrieGameModeBase()
{
	DefaultPawnClass = AValkyrieCharacter::StaticClass();
}

void AValkyrieGameModeBase::NotifyPlayerDeath(AController* InstigatedBy, AController* DeadController)
{
	if (!HasAuthority() || !DeadController)
	{
		return;
	}

	if (APawn* DeadPawn = DeadController->GetPawn())
	{
		DeadController->UnPossess();
		DeadPawn->Destroy();
	}

	FTimerDelegate RespawnDelegate;
	RespawnDelegate.BindUObject(this, &AValkyrieGameModeBase::RespawnPlayer, DeadController);

	FTimerHandle RespawnTimerHandle;
	GetWorldTimerManager().SetTimer(RespawnTimerHandle, RespawnDelegate, RespawnDelaySeconds, false);
}

void AValkyrieGameModeBase::RespawnPlayer(AController* DeadController)
{
	if (DeadController)
	{
		RestartPlayer(DeadController);
	}
}
