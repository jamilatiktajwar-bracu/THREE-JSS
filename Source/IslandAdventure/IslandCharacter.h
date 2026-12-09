#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IslandCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USkeletalMesh;
class UAnimInstance;
class UIslandTouchHUD;

UCLASS(Config=Game)
class ISLANDADVENTURE_API AIslandCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AIslandCharacter();
    virtual void PawnClientRestart() override;
    virtual void OnConstruction(const FTransform& Transform) override;

    // Called by the native mobile HUD. Values are normalized to -1..1.
    void ApplyTouchMove(const FVector2D& Axis);
    void TouchCameraLook(const FVector2D& Delta);
    void TouchJumpPressed();
    void TouchJumpReleased();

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

    UPROPERTY(Transient)
    TObjectPtr<UIslandTouchHUD> TouchHUD;

    UPROPERTY(Config, EditDefaultsOnly, Category="Character|Imported Asset")
    TSoftObjectPtr<USkeletalMesh> HeroMeshAsset;
    UPROPERTY(Config, EditDefaultsOnly, Category="Character|Imported Asset")
    TSoftClassPtr<UAnimInstance> HeroAnimationClass;
    UPROPERTY(EditDefaultsOnly, Category="Character|Imported Asset")
    FTransform HeroMeshRelativeTransform = FTransform(FRotator(0.0f, -90.0f, 0.0f), FVector(0.0f, 0.0f, -96.0f), FVector(1.0f));

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float WalkSpeed = 420.0f;
};
