// LayerGizmoHandler.h
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Layers/ILayer.h"
#include "LayerGizmoHandler.generated.h"

class ULayerForgeEditorSubsystem;

/**
 * Gizmo handler for creating and manipulating layers
 */
UCLASS()
class LAYERFORGEDITOR_API ULayerGizmoHandler : public UObject
{
    GENERATED_BODY()

public:
    ULayerGizmoHandler();

    /**
     * Initialize the gizmo handler
     * @param EditorSubsystem Reference to the editor subsystem
     */
    void Initialize(TWeakObjectPtr<ULayerForgeEditorSubsystem> EditorSubsystem);

    /**
     * Start the gizmo for creating a new layer
     * @param OperationType The type of operation (translate/rotate/scale/mirror)
     * @param Axis The axis to operate on
     */
    void StartGizmo(ETransformOperationType OperationType, ETransformAxis Axis);

    /**
     * Update the gizmo with a new value
     * @param Value The current value from the gizmo interaction
     */
    void UpdateGizmo(float Value);

    /**
     * Finish the gizmo interaction and create a layer
     * @param bCancelled Whether the operation was cancelled
     */
    void FinishGizmo(bool bCancelled = false);

    /**
     * Get whether the gizmo is currently active
     * @return True if gizmo is active
     */
    bool IsGizmoActive() const;

protected:
    // Callback for when the gizmo interaction ends
    FSimpleDelegate OnGizmoFinished;

private:
    // Weak reference to the editor subsystem
    TWeakObjectPtr<ULayerForgeEditorSubsystem> EditorSubsystemPtr;

    // Current gizmo state
    bool bIsActive;
    ETransformOperationType CurrentOperationType;
    ETransformAxis CurrentAxis;
    float CurrentValue;
    FVector StartPosition; // For tracking initial state
};