#include "IslandAdventureGameMode.h"
#include "IslandCharacter.h"
#include "IslandWorldActor.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"

AIslandAdventureGameMode::AIslandAdventureGameMode()
{
    DefaultPawnClass = AIslandCharacter::StaticClass();
}

void AIslandAdventureGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (GetWorld())
    {
        GetWorld()->SpawnActor<AIslandWorldActor>(AIslandWorldActor::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
        GetWorld()->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), FVector(0.0f, 0.0f, 1850.0f), FRotator::ZeroRotator);
    }
}