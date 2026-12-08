#include "IslandAdventureGameMode.h"

#include "IslandCharacter.h"
#include "IslandWorldActor.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/Controller.h"
#include "EngineUtils.h"

AIslandAdventureGameMode::AIslandAdventureGameMode()
{
    DefaultPawnClass = AIslandCharacter::StaticClass();
}

void AIslandAdventureGameMode::StartPlay()
{
    EnsureIslandWorld();
    Super::StartPlay();
}

void AIslandAdventureGameMode::EnsureIslandWorld()
{
    UWorld* World = GetWorld();
    if (!World || RuntimeIsland) return;

    for (TActorIterator<AIslandWorldActor> It(World); It; ++It)
    {
        RuntimeIsland = *It;
        return;
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    RuntimeIsland = World->SpawnActor<AIslandWorldActor>(
        AIslandWorldActor::StaticClass(),
        FVector::ZeroVector,
        FRotator::ZeroRotator,
        SpawnParams);
}

APlayerStart* AIslandAdventureGameMode::EnsurePlayerStart(AController* Player)
{
    UWorld* World = GetWorld();
    if (!World) return nullptr;

    // Respect a designer-authored PlayerStart whenever one exists.
    for (TActorIterator<APlayerStart> It(World); It; ++It)
    {
        if (IsValid(*It)) return *It;
    }

    if (IsValid(RuntimePlayerStart)) return RuntimePlayerStart;

    FVector StartLocation(0.0f, 0.0f, 1850.0f);
    FRotator StartRotation(0.0f, 0.0f, 0.0f);

    // If the controller already has a valid transform, use its XY position
    // but keep the pawn safely above the generated terrain.
    if (IsValid(Player) && !Player->GetPawn())
    {
        const FVector ControllerLocation = Player->GetFocalLocation();
        if (!ControllerLocation.IsNearlyZero())
        {
            StartLocation.X = ControllerLocation.X;
            StartLocation.Y = ControllerLocation.Y;
        }
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    RuntimePlayerStart = World->SpawnActor<APlayerStart>(
        APlayerStart::StaticClass(), StartLocation, StartRotation, SpawnParams);
    return RuntimePlayerStart;
}

AActor* AIslandAdventureGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
    EnsureIslandWorld();
    if (APlayerStart* Start = EnsurePlayerStart(Player))
    {
        return Start;
    }
    return Super::ChoosePlayerStart_Implementation(Player);
}
