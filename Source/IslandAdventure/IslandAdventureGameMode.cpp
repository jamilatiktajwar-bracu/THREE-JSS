#include "IslandAdventureGameMode.h"
#include "IslandCharacter.h"
#include "IslandWorldActor.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

AIslandAdventureGameMode::AIslandAdventureGameMode()
{
    DefaultPawnClass = AIslandCharacter::StaticClass();
}

void AIslandAdventureGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName, Options, ErrorMessage);
    UWorld* World = GetWorld();
    if (!World) return;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    World->SpawnActor<AIslandWorldActor>(AIslandWorldActor::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
    World->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), FVector(0.0f, 0.0f, 1850.0f), FRotator::ZeroRotator, SpawnParams);
}