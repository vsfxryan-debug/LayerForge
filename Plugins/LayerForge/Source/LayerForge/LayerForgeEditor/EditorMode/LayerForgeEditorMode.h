// LayerForgeEditorMode.h
#pragma once

#include "CoreMinimal.h"
#include "Input/Reply.h"
#include "EditorMode.h"
#include "LayerForgeEditorMode.generated.h"

class ULayerGizmoHandler;

/**
 * Editor mode for LayerForge functionality
 */
UCLASS()
class ULayerForgeEditorMode : public UEditorMode
{
    GENERATED_BODY()

public:
    ULayerForgeEditorMode();

    // UEditorMode interface
    virtual void Enter() override;
    virtual void Exit() override;
    virtual bool RespectsSelectionMode() const override { return true; }
    virtual FName GetModeID() const override { return LayerForgeEditorModeID; }
    virtual FText GetModeDisplayName() const override { return LOCTEXT("LayerForgeModeName", "LayerForge"); }
    virtual FText GetModeTooltip() const override { return LOCTEXT("LayerForgeModeTooltip", "Create and manipulate fix layers"); }

protected:
    // Input handlers
    virtual bool MouseDown(FViewport* Viewport, int32 x, int32 y, uint32 Button) override;
    virtual bool MouseUp(FViewport* Viewport, int32 x, int32 y, uint32 Button) override;
    virtual bool MouseMove(FViewport* Viewport, int32 x, int32 y) override;
    virtual bool KeyDown(FViewport* Viewport, uint32 Key) override;
    virtual bool KeyUp(FViewport* Viewport, uint32 Key) override;

private:
    // Gizmo handler
    TUniquePtr<ULayerGizmoHandler> GizmoHandler;

    // Editor mode ID
    static FName LayerForgeEditorModeID;
};