#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "KrakenGameMode.generated.h"

UCLASS()
class KRAKENGAME_API AKrakenGameMode : public AGameMode
{
    GENERATED_BODY()

public:
    AKrakenGameMode();

    virtual void RestartPlayer(AController* NewPlayer) override;
};
