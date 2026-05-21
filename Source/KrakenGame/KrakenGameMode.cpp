#include "KrakenGameMode.h"

#include "EngineUtils.h"
#include "KrakenCharacter.h"
#include "KrakenPlayerController.h"
#include "Ship.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

AKrakenGameMode::AKrakenGameMode()
{
    DefaultPawnClass = AKrakenCharacter::StaticClass();
    PlayerControllerClass = AKrakenPlayerController::StaticClass();
}

void AKrakenGameMode::RestartPlayer(AController* NewPlayer)
{
    if (NewPlayer == nullptr || NewPlayer->IsPendingKillPending())
    {
        return;
    }

    AShip* Ship = nullptr;
    for (const TActorIterator<AShip> It(GetWorld()); It;)
    {
        Ship = *It;
        break;
    }

    if (Ship)
    {
        const FTransform SpawnTransform = Ship->GetNextSpawnPoint();
        if (APawn* NewPawn = SpawnDefaultPawnAtTransform(NewPlayer, SpawnTransform))
        {
            NewPlayer->Possess(NewPawn);
        }
        else
        {
            Super::RestartPlayer(NewPlayer);
        }
    }
    else
    {
        Super::RestartPlayer(NewPlayer);
    }
}
