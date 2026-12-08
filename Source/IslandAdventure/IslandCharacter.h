#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IslandCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USkeletalMesh;
class UAnimInstance;

UCLASS(Config=Game)
class ISLANDADVENTURE_API AIslandCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AIslandCharacter();
    virtual void OnConstruction(const FTransform& Transform) override;

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    // Configure these soft paths after importing a licensed character into Content/Characters/Hero.
    // Example: /Game/Characters/Hero/SK_Hero.SK_Hero
    UPROPERTY(Config, EditDefaultsOnly, Category="Character|Imported Asset")
    TSoftObjectPtr<USkeletalMesh> HeroMeshAsset;

    // Example: /Game/Characters/Hero/ABP_Hero.ABP_Hero_C
    UPROPERTY(Config, EditDefaultsOnly, Category="Character|Imported Asset")
    TSoftClassPtr<UAnimInstance> HeroAnimationClass;

    UPROPERTY(EditDefaultsOnly, Category="Character|Imported Asset")
    FTransform HeroMeshRelativeTransform = FTransform(FRotator(0.0f, -90.0f, 0.0f), FVector(0.0f, 0.0f, -96.0f), FVector(1.0f));

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float WalkSpeed = 420.0f;
};
