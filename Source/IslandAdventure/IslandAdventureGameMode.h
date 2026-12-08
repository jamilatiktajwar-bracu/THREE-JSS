#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "IslandAdventureGameMode.generated.h"

class AController;
class APlayerStart;
class AIslandWorldActor;

UCLASS()
class ISLANDADVENTURE_API AIslandAdventureGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AIslandAdventureGameMode();

    /** Spawn runtime world content only after the map has entered play. */
    virtual void StartPlay() override;

protected:
    /** Provide a safe fallback start even when the map has no authored PlayerStart. */
    virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

private:
    void EnsureIslandWorld();
    APlayerStart* EnsurePlayerStart(AController* Player);

    UPROPERTY(Transient)
    TObjectPtr<AIslandWorldActor> RuntimeIsland;

    UPROPERTY(Transient)
    TObjectPtr<APlayerStart> RuntimePlayerStart;
};
