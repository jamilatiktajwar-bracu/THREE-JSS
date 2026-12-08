#include "IslandPropActor.h"

#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "PhysicsEngine/BodySetup.h"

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
    Mesh->SetGenerateOverlapEvents(false);

    FallbackCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("BoundsFallbackCollider"));
    FallbackCollider->SetupAttachment(Mesh);
    FallbackCollider->SetCollisionProfileName(TEXT("BlockAll"));
    FallbackCollider->SetCollisionObjectType(ECC_WorldStatic);
    FallbackCollider->SetCollisionResponseToAllChannels(ECR_Block);
    FallbackCollider->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    FallbackCollider->SetGenerateOverlapEvents(false);
    FallbackCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AIslandPropActor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    if (!Mesh) return;

    if (StaticMeshAsset) Mesh->SetStaticMesh(StaticMeshAsset);
    UStaticMesh* EffectiveMesh = Mesh->GetStaticMesh();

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

    if (FallbackCollider)
    {
        bool bHasSimpleCollision = false;
        if (EffectiveMesh)
        {
            if (const UBodySetup* BodySetup = EffectiveMesh->GetBodySetup())
            {
                bHasSimpleCollision = BodySetup->AggGeom.GetElementCount() > 0;
            }
        }

        // Prefer authored UCX/simple collision. Use a bounds box only when
        // the imported mesh has no simple collision, avoiding duplicate
        // overlapping blockers around correctly-authored assets.
        const bool bNeedsFallback = bUseBoundsFallbackCollider && !bHasSimpleCollision
            && EffectiveMode != ECollisionEnabled::NoCollision;

        if (EffectiveMesh && bNeedsFallback)
        {
            const FBoxSphereBounds Bounds = EffectiveMesh->GetBounds();
            FallbackCollider->SetRelativeLocation(Bounds.Origin);
            FallbackCollider->SetBoxExtent(Bounds.BoxExtent + FVector(ColliderPadding), false);
            FallbackCollider->SetCollisionObjectType(ECC_WorldStatic);
            FallbackCollider->SetCollisionResponseToAllChannels(ECR_Block);
            FallbackCollider->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
            FallbackCollider->SetCollisionEnabled(EffectiveMode);
        }
        else
        {
            FallbackCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        }
    }

    Mesh->SetCastShadow(bCastDynamicShadow);
}
