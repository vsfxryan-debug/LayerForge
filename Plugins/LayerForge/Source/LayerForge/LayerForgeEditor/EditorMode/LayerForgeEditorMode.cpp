// LayerForgeEditorMode.cpp
#include "LayerForgeEditorMode.h"
#include "LayerGizmoHandler.h"
#include "LayerForgeEditorSubsystem.h"
#include "Engine/Selection.h"
#include "Engine/World.h"
#include "Engine/Engine.h"

DEFINE_LOG_CATEGORY_STATIC(LogLayerForgeEditorMode, Log, All);

// Editor mode ID
FName ULayerForgeEditorMode::LayerForgeEditorModeID = FName("LayerForgeEditorMode");

ULayerForgeEditorMode::ULayerForgeEditorMode()
{
    // Create the gizmo handler
    GizmoHandler = MakeUnique<ULayerGizmoHandler>();
}

void ULayerForgeEditorMode::Enter()
{
    UE_LOG(LogLayerForgeEditorMode, Log, TEXT("LayerForgeEditorMode: Enter"));
    
    // Initialize the gizmo handler with the editor subsystem
    if (ULayerForgeEditorSubsystem* LayerForgeSubsystem = GEditor->GetEditorSubsystem<ULayerForgeEditorSubsystem>())
    {
        GizmoHandler->Initialize(LayerForgeSubsystem);
    }
}

void ULayerForgeEditorMode::Exit()
{
    UE_LOG(LogLayerForgeEditorMode, Log, TEXT("LayerForgeEditorMode: Exit"));
    
    // Finish any active gizmo operation
    if (GizmoHandler->IsGizmoActive())
    {
        GizmoHandler->FinishGizmo(true); // Cancelled
    }
}

bool ULayerForgeEditorMode::MouseDown(FViewport* Viewport, int32 x, int32 y, uint32 Button)
{
    // Start gizmo interaction on left mouse click
    if (Button == EKeys::LeftMouseButton)
    {
        // For now, we'll just start a translate gizmo on X axis
        // In a real implementation, we would determine the operation type based on UI state
        GizmoHandler->StartGizmo(ETransformOperationType::Translate, ETransformAxis::X);
        return true;
    }
    
    return false;
}

bool ULayerForgeEditorMode::MouseUp(FViewport* Viewport, int32 x, int32 y, uint32 Button)
{
    // Finish gizmo interaction on mouse release
    if (Button == EKeys::LeftMouseButton && GizmoHandler->IsGizmoActive())
    {
        GizmoHandler->FinishGizmo(false); // Not cancelled
        return true;
    }
    
    return false;
}

bool ULayerForgeEditorMode::MouseMove(FViewport* Viewport, int32 x, int32 y)
{
    // Update gizmo with mouse movement
    if (GizmoHandler->IsGizmoActive())
    {
        // Convert mouse movement to a value
        // In a real implementation, we would calculate the actual transform delta
        float Value = static_cast<float>(x) * 0.01f; // Simple scaling for demonstration
        GizmoHandler->UpdateGizmo(Value);
        return true;
    }
    
    return false;
}

bool ULayerForgeEditorMode::KeyDown(FViewport* Viewport, uint32 Key)
{
    // Handle keyboard shortcuts
    if (Key == EKeys::Escape && GizmoHandler->IsGizmoActive())
    {
        // Cancel gizmo operation on Escape
        GizmoHandler->FinishGizmo(true); // Cancelled
        return true;
    }
    
    return false;
}

bool ULayerForgeEditorMode::KeyUp(FViewport* Viewport, uint32 Key)
{
    return false;
}