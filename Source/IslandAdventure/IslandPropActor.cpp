#include "IslandPropActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"

AIslandPropActor::AIslandPropActor()
{
    PrimaryActorTick.bCanEverTick = false;
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ImportedEnvironmentMesh"));
    SetRootComponent(Mesh);
    Mesh->SetMobility(EComponentMobility::Static);
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));
    Mesh->SetCollisionObjectType(ECC_WorldStatic);
    Mesh->SetCollisionResponseToAllChannels(ECR_Block);
    Mesh->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

    FallbackCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("GuaranteedFallbackCollider"));
    FallbackCollider->SetupAttachment(Mesh);
    FallbackCollider->SetCollisionProfileName(TEXT("BlockAll"));
    FallbackCollider->SetCollisionObjectType(ECC_WorldStatic);
    FallbackCollider->SetCollisionResponseToAllChannels(ECR_Block);
    FallbackCollider->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    FallbackCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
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

    const ECollisionEnabled::Type EffectiveMode = CollisionMode.GetValue();
    Mesh->SetCollisionObjectType(ECC_WorldStatic);
    Mesh->SetCollisionResponseToAllChannels(ECR_Block);
    Mesh->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    Mesh->SetCollisionEnabled(EffectiveMode);
    Mesh->SetGenerateOverlapEvents(false);

    // Many imported meshes arrive without simple collision. A bounds collider
    // guarantees the player cannot walk straight through those props.
    if (FallbackCollider)
    {
        if (StaticMeshAsset)
        {
            const FBoxSphereBounds Bounds = StaticMeshAsset->GetBounds();
            const FVector Extent = Bounds.BoxExtent + FVector(ColliderPadding);
            FallbackCollider->SetRelativeLocation(Bounds.Origin);
            FallbackCollider->SetBoxExtent(Extent, false);
            FallbackCollider->SetCollisionObjectType(ECC_WorldStatic);
            FallbackCollider->SetCollisionResponseToAllChannels(ECR_Block);
            FallbackCollider->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
            FallbackCollider->SetCollisionEnabled(
                bUseBoundsFallbackCollider ? EffectiveMode : ECollisionEnabled::NoCollision);
        }
        else
        {
            FallbackCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        }
    }

    Mesh->SetCastShadow(bCastDynamicShadow);
}