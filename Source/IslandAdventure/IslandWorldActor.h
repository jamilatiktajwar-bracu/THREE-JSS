#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IslandWorldActor.generated.h"

class UProceduralMeshComponent;
class USkyAtmosphereComponent;
class USkyLightComponent;
class UDirectionalLightComponent;
class UExponentialHeightFogComponent;
class UPostProcessComponent;
class UMaterialInterface;

UCLASS()
class ISLANDADVENTURE_API AIslandWorldActor : public AActor
{
    GENERATED_BODY()
public:
    AIslandWorldActor();
    virtual void OnConstruction(const FTransform& Transform) override;

protected:
    UPROPERTY(VisibleAnywhere, Category="World")
    TObjectPtr<UProceduralMeshComponent> Terrain;
    UPROPERTY(VisibleAnywhere, Category="World")
    TObjectPtr<UProceduralMeshComponent> Ocean;
    UPROPERTY(VisibleAnywhere, Category="Lighting")
    TObjectPtr<UDirectionalLightComponent> Sun;
    UPROPERTY(VisibleAnywhere, Category="Lighting")
    TObjectPtr<USkyAtmosphereComponent> Atmosphere;
    UPROPERTY(VisibleAnywhere, Category="Lighting")
    TObjectPtr<USkyLightComponent> SkyLight;
    UPROPERTY(VisibleAnywhere, Category="Lighting")
    TObjectPtr<UExponentialHeightFogComponent> HeightFog;
    UPROPERTY(VisibleAnywhere, Category="Lighting")
    TObjectPtr<UPostProcessComponent> PostProcess;

    UPROPERTY(EditAnywhere, Category="Materials")
    TObjectPtr<UMaterialInterface> TerrainMaterial;
    UPROPERTY(EditAnywhere, Category="Materials")
    TObjectPtr<UMaterialInterface> OceanMaterial;
    UPROPERTY(EditAnywhere, Category="Island", meta=(ClampMin="32", ClampMax="256"))
    int32 GridResolution = 128;
    UPROPERTY(EditAnywhere, Category="Island", meta=(ClampMin="1000"))
    float IslandRadius = 12000.0f;
    UPROPERTY(EditAnywhere, Category="Island")
    float TerrainHeight = 1250.0f;

private:
    void BuildTerrain();
    void BuildOcean();
    void ConfigureAtmosphere();
};