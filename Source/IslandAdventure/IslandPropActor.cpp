#include "IslandPropActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"

AIslandPropActor::AIslandPropActor()
{
    PrimaryActorTick.bCanEverTick = false;
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ImportedEnvironmentMesh"));
    SetRootComponent(Mesh);
    Mesh->SetMobility(EComponentMobility::Static);
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));
}

void AIslandPropActor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    if (!Mesh) return;
    if (StaticMeshAsset) Mesh->SetStaticMesh(StaticMeshAsset);
    for (int32 Index = 0; Index < MaterialOverrides.Num(); ++Index)
    {
        if (MaterialOverrides[Index]) Mesh->SetMaterial(Index, MaterialOverrides[Index]);
    }
    Mesh->SetCollisionEnabled(CollisionMode);
    Mesh->SetCastShadow(bCastDynamicShadow);
    Mesh->bUseDefaultCollision = true;
}