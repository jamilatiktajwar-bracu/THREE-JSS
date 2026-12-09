#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "IslandTouchHUD.generated.h"

class UCanvasPanel;
class UBorder;
class UTextBlock;

/** Minimal two-finger mobile HUD: left movement zone, right camera zone, one jump control. */
UCLASS()
class ISLANDADVENTURE_API UIslandTouchHUD : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;
    virtual FReply NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
    virtual FReply NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
    virtual FReply NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;

private:
    void BuildHUD();
    void UpdateMove(const FVector2D& LocalPosition);
    bool IsJumpRegion(const FVector2D& LocalPosition, const FVector2D& Size) const;

    UPROPERTY(Transient)
    TObjectPtr<UCanvasPanel> RootCanvas;

    UPROPERTY(Transient)
    TObjectPtr<UBorder> MoveRing;

    UPROPERTY(Transient)
    TObjectPtr<UBorder> MoveKnob;

    UPROPERTY(Transient)
    TObjectPtr<UBorder> JumpButton;

    int32 MovePointer = INDEX_NONE;
    int32 LookPointer = INDEX_NONE;
    int32 JumpPointer = INDEX_NONE;
    FVector2D LastLookPosition = FVector2D::ZeroVector;
};
