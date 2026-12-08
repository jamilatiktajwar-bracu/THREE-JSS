#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "IslandAdventureGameMode.generated.h"

UCLASS()
class ISLANDADVENTURE_API AIslandAdventureGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AIslandAdventureGameMode();
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
};