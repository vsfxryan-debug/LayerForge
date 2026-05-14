// LayerForgeEditorMode.h
#pragma once

#include "CoreMinimal.h"
#include "Input/Reply.h"
#include "Tools/UEdMode.h"
#include "LayerForgeEditorMode.generated.h"

class ULayerGizmoHandler;

/**
 * Editor mode for LayerForge functionality
 */
UCLASS()
class ULayerForgeEditorMode : public UEdMode
{
    GENERATED_BODY()

public:
    ULayerForgeEditorMode();

    // UEdMode interface
    virtual void Enter() override;
    virtual void Exit() override;
    virtual void CreateToolkit() override;

private:
    // Gizmo handler
    TUniquePtr<ULayerGizmoHandler> GizmoHandler;
};