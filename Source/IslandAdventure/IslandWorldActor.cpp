#include "IslandWorldActor.h"
#include "ProceduralMeshComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/PostProcessComponent.h"
#include "Materials/Material.h"
#include "Materials/MaterialInterface.h"

AIslandWorldActor::AIslandWorldActor()
{
    PrimaryActorTick.bCanEverTick = false;
    Terrain = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("IslandTerrain"));
    SetRootComponent(Terrain);
    // Build collision synchronously so the pawn cannot fall through the island
    // during the first frames while async collision cooking is still pending.
    Terrain->bUseAsyncCooking = false;
    Terrain->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Terrain->SetCollisionObjectType(ECC_WorldStatic);
    Terrain->SetCollisionResponseToAllChannels(ECR_Block);
    Terrain->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);

    Ocean = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("OceanSurface"));
    Ocean->SetupAttachment(RootComponent);

    Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun"));
    Sun->SetupAttachment(RootComponent);
    Sun->SetIntensity(100000.0f);
    Sun->SetLightColor(FLinearColor(1.0f, 0.88f, 0.72f));
    Sun->SetCastShadows(true);
    Sun->SetAtmosphereSunLight(true);

    Atmosphere = CreateDefaultSubobject<USkyAtmosphereComponent>(TEXT("SkyAtmosphere"));
    Atmosphere->SetupAttachment(RootComponent);
    SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
    SkyLight->SetupAttachment(RootComponent);
    SkyLight->SetIntensity(1.0f);

    HeightFog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("CoastalAtmosphericFog"));
    HeightFog->SetupAttachment(RootComponent);
    HeightFog->SetFogDensity(0.008f);
    HeightFog->SetFogHeightFalloff(0.18f);

    PostProcess = CreateDefaultSubobject<UPostProcessComponent>(TEXT("CinematicPostProcess"));
    PostProcess->SetupAttachment(RootComponent);
    PostProcess->bUnbound = true;
    PostProcess->Settings.bOverride_AutoExposureMethod = true;
    PostProcess->Settings.AutoExposureMethod = EAutoExposureMethod::AEM_Histogram;
    PostProcess->Settings.bOverride_BloomIntensity = true;
    PostProcess->Settings.BloomIntensity = 0.30f;
    PostProcess->Settings.bOverride_VignetteIntensity = true;
    PostProcess->Settings.VignetteIntensity = 0.12f;
    PostProcess->Settings.bOverride_AmbientOcclusionIntensity = true;
    PostProcess->Settings.AmbientOcclusionIntensity = 0.8f;
}

void AIslandWorldActor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    BuildTerrain();
    BuildOcean();
    ConfigureAtmosphere();
}

void AIslandWorldActor::BuildTerrain()
{
    if (!Terrain) return;
    const int32 N = FMath::Clamp(GridResolution, 32, 256);
    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;
    TArray<FProcMeshTangent> Tangents;
    Vertices.Reserve((N + 1) * (N + 1));
    UVs.Reserve((N + 1) * (N + 1));
    Colors.Reserve((N + 1) * (N + 1));

    const float Step = (IslandRadius * 2.0f) / N;
    for (int32 Y = 0; Y <= N; ++Y)
    {
        for (int32 X = 0; X <= N; ++X)
        {
            const float PX = -IslandRadius + X * Step;
            const float PY = -IslandRadius + Y * Step;
            const float Radius01 = FMath::Sqrt(PX * PX + PY * PY) / IslandRadius;
            const float Coast = FMath::Clamp((1.0f - Radius01) / 0.30f, 0.0f, 1.0f);
            const float Broad = FMath::PerlinNoise2D(FVector2D(PX * 0.00016f, PY * 0.00016f));
            const float Detail = FMath::PerlinNoise2D(FVector2D(PX * 0.00062f + 19.0f, PY * 0.00062f - 7.0f));
            const float Ridge = FMath::Pow(FMath::Max(0.0f, FMath::Sin(PX * 0.00021f + Broad * 2.0f)), 2.0f);
            const float Elevation = Coast * TerrainHeight * (0.42f + Broad * 0.16f + Detail * 0.035f + Ridge * 0.10f) - 55.0f;
            const float Z = FMath::Max(-90.0f, Elevation);
            Vertices.Add(FVector(PX, PY, Z));
            UVs.Add(FVector2D(static_cast<float>(X) / N * 8.0f, static_cast<float>(Y) / N * 8.0f));
            const float BeachMask = 1.0f - FMath::Clamp((Z + 35.0f) / 180.0f, 0.0f, 1.0f);
            const float HeightMask = FMath::Clamp(Z / FMath::Max(1.0f, TerrainHeight), 0.0f, 1.0f);
            Colors.Add(FLinearColor(BeachMask, HeightMask, 1.0f - BeachMask, 1.0f));
        }
    }

    for (int32 Y = 0; Y < N; ++Y)
    {
        for (int32 X = 0; X < N; ++X)
        {
            const int32 A = Y * (N + 1) + X;
            const int32 B = A + 1;
            const int32 C = A + (N + 1);
            const int32 D = C + 1;
            Triangles.Add(A); Triangles.Add(B); Triangles.Add(C);
            Triangles.Add(B); Triangles.Add(D); Triangles.Add(C);
        }
    }

    Normals.SetNum(Vertices.Num());
    for (int32 Y = 0; Y <= N; ++Y)
    {
        for (int32 X = 0; X <= N; ++X)
        {
            const int32 I = Y * (N + 1) + X;
            const int32 L = Y * (N + 1) + FMath::Max(0, X - 1);
            const int32 R = Y * (N + 1) + FMath::Min(N, X + 1);
            const int32 D = FMath::Max(0, Y - 1) * (N + 1) + X;
            const int32 U = FMath::Min(N, Y + 1) * (N + 1) + X;
            Normals[I] = FVector::CrossProduct(Vertices[R] - Vertices[L], Vertices[U] - Vertices[D]).GetSafeNormal();
        }
    }

    Terrain->ClearAllMeshSections();
    Terrain->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, Tangents, true);
    Terrain->SetMaterial(0, TerrainMaterial ? TerrainMaterial.Get() : UMaterial::GetDefaultMaterial(MD_Surface));
    Terrain->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Terrain->SetCollisionObjectType(ECC_WorldStatic);
    Terrain->SetCollisionResponseToAllChannels(ECR_Block);
    Terrain->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
}

void AIslandWorldActor::BuildOcean()
{
    if (!Ocean) return;
    const float Half = IslandRadius * 2.8f;
    TArray<FVector> Vertices = {
        FVector(-Half, -Half, -120.0f), FVector(Half, -Half, -120.0f),
        FVector(-Half, Half, -120.0f), FVector(Half, Half, -120.0f)
    };
    TArray<int32> Triangles = {0, 1, 2, 2, 1, 3};
    TArray<FVector> Normals(4, FVector(0, 0, 1));
    TArray<FVector2D> UVs = {FVector2D(0, 0), FVector2D(16, 0), FVector2D(0, 16), FVector2D(16, 16)};
    TArray<FLinearColor> Colors(4, FLinearColor(0.018f, 0.20f, 0.25f, 1.0f));
    TArray<FProcMeshTangent> Tangents;
    Ocean->ClearAllMeshSections();
    Ocean->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, Tangents, false);
    Ocean->SetMaterial(0, OceanMaterial ? OceanMaterial.Get() : UMaterial::GetDefaultMaterial(MD_Surface));
    Ocean->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Ocean->SetCastShadow(false);
}

void AIslandWorldActor::ConfigureAtmosphere()
{
    if (SkyLight && GetWorld() && GetWorld()->IsGameWorld()) SkyLight->RecaptureSky();
}