// LayerListView.h
#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Layers/ILayer.h"

class ULayerForgeEditorSubsystem;
class SLayerWidgetRow;

/**
 * A widget representing a list of layers
 */
class LAYERFORGEDITOR_API SLayerListView : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SLayerListView) {}
        /** The editor subsystem */
        SLATE_ARGUMENT(TWeakObjectPtr<ULayerForgeEditorSubsystem>, EditorSubsystem)
    SLATE_END_ARGS()

    /** Constructs this widget with InArgs */
    void Construct(const FArguments& InArgs);

private:
    // Callback handlers
    TSharedRef<ITableRow> MakeLayerWidget(TWeakObjectPtr<UILayer> LayerItem, const TSharedRef<STableViewBase>& OwnerTable);
    void HandleLayerStackModified(ULayerStack* Stack, ELayerModificationType ModType);
    void RefreshLayerList();

    // UI elements
    TWeakObjectPtr<ULayerForgeEditorSubsystem> EditorSubsystemPtr;
    TSharedPtr<STableViewBase> LayerListView;
    TWeakObjectPtr<ULayerStack> CurrentLayerStack;
};