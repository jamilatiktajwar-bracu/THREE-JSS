#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IslandCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class ISLANDADVENTURE_API AIslandCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AIslandCharacter();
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
    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float WalkSpeed = 420.0f;
    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float SprintSpeed = 680.0f;
};