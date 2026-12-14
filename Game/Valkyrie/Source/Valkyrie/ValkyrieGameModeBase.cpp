#include "ValkyrieGameModeBase.h"
#include "ValkyrieCharacter.h"

AValkyrieGameModeBase::AValkyrieGameModeBase()
{
	DefaultPawnClass = AValkyrieCharacter::StaticClass();
}
