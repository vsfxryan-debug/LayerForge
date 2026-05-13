// LayerWidgetRow.h - A row in the layer list view
#pragma once

#include "CoreMinimal.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Widgets/SCompoundWidget.h"
#include "Layers/ILayer.h"

class ULayerForgeEditorSubsystem;

/**
 * A widget representing a single layer in the layer list
 */
class LAYERFORGEDITOR_API SLayerWidgetRow : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SLayerWidgetRow) {}
        /** The layer this row represents */
        SLATE_ARGUMENT(TWeakObjectPtr<UILayer>, Layer)
        /** The editor subsystem */
        SLATE_ARGUMENT(TWeakObjectPtr<ULayerForgeEditorSubsystem>, EditorSubsystem)
    SLATE_END_ARGS()

    /** Constructs this widget with InArgs */
    void Construct(const FArguments& InArgs);

private:
    // Callback handlers
    FReply HandleToggleEnabled();
    FReply HandleToggleSoloed();
    FReply HandleToggleLocked();
    FText GetLayerName() const;
    void OnLayerNameChanged(const FText& NewText, ETextCommit::Type CommitInfo);
    FReply ShowLayerContextMenu();

    // UI elements
    TWeakObjectPtr<UILayer> LayerPtr;
    TWeakObjectPtr<ULayerForgeEditorSubsystem> EditorSubsystemPtr;
};