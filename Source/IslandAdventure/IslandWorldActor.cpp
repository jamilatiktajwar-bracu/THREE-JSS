#include "IslandWorldActor.h"
#include "ProceduralMeshComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/PostProcessComponent.h"
#include "Materials/Material.h"

AIslandWorldActor::AIslandWorldActor()
{
    PrimaryActorTick.bCanEverTick = false;
    Terrain = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("IslandTerrain"));
    SetRootComponent(Terrain);
    Terrain->bUseAsyncCooking = true;
    Ocean = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("OceanSurface"));
    Ocean->SetupAttachment(RootComponent);
    Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun"));
    Sun->SetupAttachment(RootComponent);
    Sun->SetIntensity(12.0f);
    Sun->SetLightColor(FLinearColor(1.0f, 0.84f, 0.68f));
    Sun->SetCastShadows(true);
    Atmosphere = CreateDefaultSubobject<USkyAtmosphereComponent>(TEXT("SkyAtmosphere"));
    Atmosphere->SetupAttachment(RootComponent);
    SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
    SkyLight->SetupAttachment(RootComponent);
    SkyLight->SetIntensity(1.0f);
    SkyLight->bRealTimeCapture = true;
    HeightFog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("CoastalAtmosphericFog"));
    HeightFog->SetupAttachment(RootComponent);
    HeightFog->SetFogDensity(0.012f);
    HeightFog->SetFogHeightFalloff(0.18f);
    PostProcess = CreateDefaultSubobject<UPostProcessComponent>(TEXT("CinematicPostProcess"));
    PostProcess->SetupAttachment(RootComponent);
    PostProcess->bUnbound = true;
    PostProcess->Settings.bOverride_AutoExposureMethod = true;
    PostProcess->Settings.AutoExposureMethod = EAutoExposureMethod::AEM_Histogram;
    PostProcess->Settings.bOverride_BloomIntensity = true;
    PostProcess->Settings.BloomIntensity = 0.35f;
    PostProcess->Settings.bOverride_VignetteIntensity = true;
    PostProcess->Settings.VignetteIntensity = 0.18f;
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
    Vertices.Reserve((N+1)*(N+1));
    UVs.Reserve((N+1)*(N+1));
    Colors.Reserve((N+1)*(N+1));
    const float Step = (IslandRadius * 2.0f) / N;
    for (int32 Y=0; Y<=N; ++Y)
    {
        for (int32 X=0; X<=N; ++X)
        {
            const float PX = -IslandRadius + X*Step;
            const float PY = -IslandRadius + Y*Step;
            const float R = FMath::Sqrt(PX*PX + PY*PY) / IslandRadius;
            const float Edge = FMath::Clamp((1.0f-R)/0.30f, 0.0f, 1.0f);
            const float Broad = FMath::PerlinNoise2D(FVector2D(PX*0.00016f, PY*0.00016f));
            const float Detail = FMath::PerlinNoise2D(FVector2D(PX*0.00062f+19.0f, PY*0.00062f-7.0f));
            const float Ridge = FMath::Pow(FMath::Max(0.0f, FMath::Sin(PX*0.00021f + Broad*2.0f)), 2.0f);
            const float Z = FMath::Max(-90.0f, Edge * (TerrainHeight*(0.42f + Broad*0.16f + Detail*0.035f + Ridge*0.10f)) - 55.0f);
            Vertices.Add(FVector(PX, PY, Z));
            UVs.Add(FVector2D((float)X/N*8.0f, (float)Y/N*8.0f));
            const float SlopeTint = FMath::Clamp((Z+90.0f)/TerrainHeight, 0.0f, 1.0f);
            Colors.Add(FLinearColor(0.72f+SlopeTint*0.12f, 0.78f+SlopeTint*0.12f, 0.64f+SlopeTint*0.16f, 1.0f));
        }
    }
    for (int32 Y=0; Y<N; ++Y)
        for (int32 X=0; X<N; ++X)
        {
            const int32 A=Y*(N+1)+X, B=A+1, C=A+(N+1), D=C+1;
            Triangles.Append({A,C,B,B,C,D});
        }
    Normals.SetNum(Vertices.Num());
    for (int32 Y=0; Y<=N; ++Y)
        for (int32 X=0; X<=N; ++X)
        {
            const int32 I=Y*(N+1)+X;
            const int32 L=Y*(N+1)+FMath::Max(0,X-1);
            const int32 R=Y*(N+1)+FMath::Min(N,X+1);
            const int32 D=FMath::Max(0,Y-1)*(N+1)+X;
            const int32 U=FMath::Min(N,Y+1)*(N+1)+X;
            const FVector DX=Vertices[R]-Vertices[L];
            const FVector DY=Vertices[U]-Vertices[D];
            Normals[I]=FVector::CrossProduct(DX,DY).GetSafeNormal();
        }
    Terrain->ClearAllMeshSections();
    Terrain->CreateMeshSection_LinearColor(0,Vertices,Triangles,Normals,UVs,Colors,Tangents,true);
    Terrain->SetMaterial(0,UMaterial::GetDefaultMaterial(MD_Surface));
    Terrain->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
}

void AIslandWorldActor::BuildOcean()
{
    if (!Ocean) return;
    const float Half=IslandRadius*2.8f;
    TArray<FVector> V={FVector(-Half,-Half,-120),FVector(Half,-Half,-120),FVector(-Half,Half,-120),FVector(Half,Half,-120)};
    TArray<int32> T={0,1,2,2,1,3};
    TArray<FVector> N={FVector(0,0,1),FVector(0,0,1),FVector(0,0,1),FVector(0,0,1)};
    TArray<FVector2D> U={FVector2D(0,0),FVector2D(16,0),FVector2D(0,16),FVector2D(16,16)};
    TArray<FLinearColor> C={FLinearColor(0.018f,0.20f,0.25f,1),FLinearColor(0.018f,0.20f,0.25f,1),FLinearColor(0.018f,0.20f,0.25f,1),FLinearColor(0.018f,0.20f,0.25f,1)};
    TArray<FProcMeshTangent> Tan;
    Ocean->ClearAllMeshSections();
    Ocean->CreateMeshSection_LinearColor(0,V,T,N,U,C,Tan,false);
    Ocean->SetMaterial(0,UMaterial::GetDefaultMaterial(MD_Surface));
    Ocean->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AIslandWorldActor::ConfigureAtmosphere()
{
    if (Sun) Sun->SetAtmosphereSunLight(true);
    if (SkyLight) SkyLight->RecaptureSky();
}