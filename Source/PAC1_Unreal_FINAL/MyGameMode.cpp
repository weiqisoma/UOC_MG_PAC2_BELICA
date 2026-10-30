#include "MyGameMode.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Pawn.h"

AMyGameMode::AMyGameMode()
{
    static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClass(
        TEXT("/Game/BP_PlayerCharacter")
    );

    if (PlayerPawnClass.Class != nullptr)
    {
        DefaultPawnClass = PlayerPawnClass.Class;
    }
}