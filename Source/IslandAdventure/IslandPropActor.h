#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IslandPropActor.generated.h"

class UStaticMeshComponent;
class UStaticMesh;
class UMaterialInterface;

/** Reusable holder for imported FBX/ glTF-converted Unreal environment assets. */
UCLASS()
class ISLANDADVENTURE_API AIslandPropActor : public AActor
{
    GENERATED_BODY()
public:
    AIslandPropActor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prop")
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category="Prop|Asset")
    TObjectPtr<UStaticMesh> StaticMeshAsset;

    UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category="Prop|Asset")
    TArray<TObjectPtr<UMaterialInterface>> MaterialOverrides;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Prop|Collision")
    TEnumAsByte<ECollisionEnabled::Type> CollisionMode = ECollisionEnabled::QueryAndPhysics;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Prop|Performance")
    bool bCastDynamicShadow = true;

    virtual void OnConstruction(const FTransform& Transform) override;
};