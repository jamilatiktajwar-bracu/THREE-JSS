#include "IslandCharacter.h"
#include "IslandTouchHUD.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include "Animation/AnimInstance.h"
#include "Engine/SkeletalMesh.h"
#include "Blueprint/UserWidget.h"

AIslandCharacter::AIslandCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    GetCapsuleComponent()->SetCollisionObjectType(ECC_Pawn);
    GetCapsuleComponent()->SetCollisionResponseToAllChannels(ECR_Block);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->BrakingDecelerationWalking = 1800.0f;
    GetCharacterMovement()->AirControl = 0.35f;
    GetCharacterMovement()->JumpZVelocity = 620.0f;
    GetCharacterMovement()->GravityScale = 1.0f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 12.0f;
    CameraBoom->bDoCollisionTest = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void AIslandCharacter::PawnClientRestart()
{
    Super::PawnClientRestart();

    // PawnClientRestart runs after local possession, so the owning controller
    // is available before the mobile HUD is created.
    if (!IsLocallyControlled() || GetNetMode() == NM_DedicatedServer || TouchHUD)
        return;

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        TouchHUD = CreateWidget<UIslandTouchHUD>(PC, UIslandTouchHUD::StaticClass());
        if (TouchHUD)
        {
            TouchHUD->AddToViewport(20);
            FInputModeGameAndUI InputMode;
            InputMode.SetHideCursorDuringCapture(true);
            PC->SetInputMode(InputMode);
            PC->bShowMouseCursor = false;
        }
    }
}

void AIslandCharacter::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    if (!HeroMeshAsset.IsNull())
    {
        if (USkeletalMesh* LoadedMesh = HeroMeshAsset.LoadSynchronous())
            GetMesh()->SetSkeletalMesh(LoadedMesh);
    }
    if (!HeroAnimationClass.IsNull())
    {
        if (UClass* LoadedAnimClass = HeroAnimationClass.LoadSynchronous())
            GetMesh()->SetAnimInstanceClass(LoadedAnimClass);
    }
    GetMesh()->SetRelativeTransform(HeroMeshRelativeTransform);
}

void AIslandCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("MoveForward", this, &AIslandCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &AIslandCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &AIslandCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &AIslandCharacter::LookUp);
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
}

void AIslandCharacter::MoveForward(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void AIslandCharacter::MoveRight(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void AIslandCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void AIslandCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }

void AIslandCharacter::ApplyTouchMove(const FVector2D& Axis)
{
    if (!Controller) return;
    const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Axis.Y);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Axis.X);
}

void AIslandCharacter::TouchCameraLook(const FVector2D& Delta)
{
    AddControllerYawInput(Delta.X * 0.075f);
    AddControllerPitchInput(-Delta.Y * 0.075f);
}

void AIslandCharacter::TouchJumpPressed() { Jump(); }
void AIslandCharacter::TouchJumpReleased() { StopJumping(); }
