#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IslandCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USkeletalMesh;
class UAnimInstance;

UCLASS()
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
    void StartSprint();
    void StopSprint();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, Category="Character|Imported Asset")
    TObjectPtr<USkeletalMesh> HeroMeshAsset;
    UPROPERTY(EditDefaultsOnly, Category="Character|Imported Asset")
    TSubclassOf<UAnimInstance> HeroAnimationClass;
    UPROPERTY(EditDefaultsOnly, Category="Character|Imported Asset")
    FTransform HeroMeshRelativeTransform = FTransform(FRotator(0.0f, -90.0f, 0.0f), FVector(0.0f, 0.0f, -96.0f), FVector(1.0f));

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float WalkSpeed = 420.0f;
    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float SprintSpeed = 680.0f;
};