#include "IslandAdventureGameMode.h"
#include "IslandCharacter.h"

AIslandAdventureGameMode::AIslandAdventureGameMode()
{
    DefaultPawnClass = AIslandCharacter::StaticClass();
}