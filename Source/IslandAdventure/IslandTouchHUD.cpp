#include "IslandTouchHUD.h"
#include "IslandCharacter.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "Input/Reply.h"

void UIslandTouchHUD::NativeConstruct()
{
    Super::NativeConstruct();
    BuildHUD();
}

void UIslandTouchHUD::BuildHUD()
{
    if (RootCanvas || !WidgetTree) return;

    RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("TouchHUDCanvas"));
    WidgetTree->RootWidget = RootCanvas;

    // Almost-transparent full-screen surface makes empty areas receive touch input.
    UBorder* TouchSurface = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("TouchSurface"));
    TouchSurface->SetBrushColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.001f));
    TouchSurface->SetVisibility(ESlateVisibility::Visible);
    UCanvasPanelSlot* SurfaceSlot = RootCanvas->AddChildToCanvas(TouchSurface);
    SurfaceSlot->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
    SurfaceSlot->SetOffsets(FMargin(0.0f));

    MoveRing = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("MoveRing"));
    MoveRing->SetBrushColor(FLinearColor(0.10f, 0.16f, 0.20f, 0.34f));
    MoveRing->SetPadding(FMargin(8.0f));
    UCanvasPanelSlot* MoveSlot = RootCanvas->AddChildToCanvas(MoveRing);
    MoveSlot->SetAnchors(FAnchors(0.0f, 1.0f));
    MoveSlot->SetAlignment(FVector2D(0.0f, 1.0f));
    MoveSlot->SetPosition(FVector2D(34.0f, -34.0f));
    MoveSlot->SetSize(FVector2D(154.0f, 154.0f));

    JumpButton = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("JumpButton"));
    JumpButton->SetBrushColor(FLinearColor(0.12f, 0.28f, 0.34f, 0.72f));
    JumpButton->SetPadding(FMargin(12.0f));
    UTextBlock* JumpLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("JumpLabel"));
    JumpLabel->SetText(FText::FromString(TEXT("JUMP")));
    JumpLabel->SetJustification(ETextJustify::Center);
    JumpLabel->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    JumpButton->SetContent(JumpLabel);
    UCanvasPanelSlot* JumpSlot = RootCanvas->AddChildToCanvas(JumpButton);
    JumpSlot->SetAnchors(FAnchors(1.0f, 1.0f));
    JumpSlot->SetAlignment(FVector2D(1.0f, 1.0f));
    JumpSlot->SetPosition(FVector2D(-34.0f, -38.0f));
    JumpSlot->SetSize(FVector2D(92.0f, 92.0f));
}

bool UIslandTouchHUD::IsJumpRegion(const FVector2D& P, const FVector2D& Size) const
{
    return P.X > Size.X * 0.78f && P.Y > Size.Y * 0.72f;
}

FReply UIslandTouchHUD::NativeOnTouchStarted(const FGeometry& Geometry, const FPointerEvent& Event)
{
    const FVector2D P = Geometry.AbsoluteToLocal(Event.GetScreenSpacePosition());
    const FVector2D Size = Geometry.GetLocalSize();
    const int32 Pointer = Event.GetPointerIndex();

    if (IsJumpRegion(P, Size) && JumpPointer == INDEX_NONE)
    {
        JumpPointer = Pointer;
        if (AIslandCharacter* Character = Cast<AIslandCharacter>(GetOwningPlayerPawn()))
            Character->TouchJumpPressed();
        return FReply::Handled();
    }

    if (P.X < Size.X * 0.43f && P.Y > Size.Y * 0.43f && MovePointer == INDEX_NONE)
    {
        MovePointer = Pointer;
        UpdateMove(P);
        return FReply::Handled();
    }

    if (P.X >= Size.X * 0.43f && LookPointer == INDEX_NONE)
    {
        LookPointer = Pointer;
        LastLookPosition = P;
        return FReply::Handled();
    }

    return FReply::Unhandled();
}

FReply UIslandTouchHUD::NativeOnTouchMoved(const FGeometry& Geometry, const FPointerEvent& Event)
{
    const int32 Pointer = Event.GetPointerIndex();
    const FVector2D P = Geometry.AbsoluteToLocal(Event.GetScreenSpacePosition());

    if (Pointer == MovePointer)
    {
        UpdateMove(P);
        return FReply::Handled();
    }

    if (Pointer == LookPointer)
    {
        const FVector2D Delta = P - LastLookPosition;
        LastLookPosition = P;
        if (AIslandCharacter* Character = Cast<AIslandCharacter>(GetOwningPlayerPawn()))
            Character->TouchCameraLook(Delta);
        return FReply::Handled();
    }

    return Pointer == JumpPointer ? FReply::Handled() : FReply::Unhandled();
}

FReply UIslandTouchHUD::NativeOnTouchEnded(const FGeometry& Geometry, const FPointerEvent& Event)
{
    const int32 Pointer = Event.GetPointerIndex();
    if (Pointer == MovePointer)
    {
        MovePointer = INDEX_NONE;
        if (AIslandCharacter* Character = Cast<AIslandCharacter>(GetOwningPlayerPawn()))
            Character->ApplyTouchMove(FVector2D::ZeroVector);
        return FReply::Handled();
    }
    if (Pointer == LookPointer)
    {
        LookPointer = INDEX_NONE;
        return FReply::Handled();
    }
    if (Pointer == JumpPointer)
    {
        JumpPointer = INDEX_NONE;
        if (AIslandCharacter* Character = Cast<AIslandCharacter>(GetOwningPlayerPawn()))
            Character->TouchJumpReleased();
        return FReply::Handled();
    }
    return FReply::Unhandled();
}

void UIslandTouchHUD::UpdateMove(const FVector2D& P)
{
    const FVector2D Center(GetCachedGeometry().GetLocalSize().X * 0.20f,
                           GetCachedGeometry().GetLocalSize().Y * 0.78f);
    FVector2D Axis = (P - Center) / 70.0f;
    Axis.X = FMath::Clamp(Axis.X, -1.0f, 1.0f);
    Axis.Y = FMath::Clamp(Axis.Y, -1.0f, 1.0f);
    if (Axis.SizeSquared() > 1.0f) Axis.Normalize();
    if (AIslandCharacter* Character = Cast<AIslandCharacter>(GetOwningPlayerPawn()))
        Character->ApplyTouchMove(FVector2D(Axis.X, -Axis.Y));
}
