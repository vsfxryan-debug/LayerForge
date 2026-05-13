// LayerListView.cpp
#include "LayerListView.h"
#include "LayerForgeEditorSubsystem.h"
#include "Layers/BaseLayer.h"
#include "Layers/LayerStack.h"
#include "Widgets/Views/STableRow.h"
#include "Widgets/Views/STableViewBase.h"
#include "Widgets/Views/SListView.h"
#include "Widgets/SBoxPanel.h"

void SLayerListView::Construct(const FArguments& InArgs)
{
    EditorSubsystemPtr = InArgs._EditorSubsystem;

    // Set up the layer list view
    ChildSlot
    [
        SNew(SVerticalBox)

        // Layer list view
        + SVerticalBox::Slot()
        .FillHeight(1.0f)
        .Padding(2.0f)
        [
            SAssignNew(LayerListView, SListView<TWeakObjectPtr<UILayer>>)
            .ListItemsSource(&LayerItems)
            .OnGenerateRow(this, &SLayerListView::MakeLayerWidget)
            .SelectionMode(ESelectionMode::None)
            .HeaderRow
            (
                SNew(SHeaderRow)

                + SHeaderRow::Column("Enabled")
                .DefaultLabel(LOCTEXT("EnabledHeader", "Enabled"))
                .FixedWidth(24.0f)

                + SHeaderRow::Column("Solo")
                .DefaultLabel(LOCTEXT("SoloHeader", "Solo"))
                .FixedWidth(24.0f)

                + SHeaderRow::Column("Locked")
                .DefaultLabel(LOCTEXT("LockedHeader", "Locked"))
                .FixedWidth(24.0f)

                + SHeaderRow::Column("Name")
                .DefaultLabel(LOCTEXT("NameHeader", "Name"))
                .FillWidth(1.0f)
            )
        ]
    ];

    // Subscribe to layer stack modifications
    if (ULayerForgeEditorSubsystem* Subsystem = EditorSubsystemPtr.Get())
    {
        // We need to get the current layer stack somehow
        // For now, we'll just refresh periodically or when notified
        // In a full implementation, we'd bind to the OnStackModified event
    }
    
    // Initial refresh
    RefreshLayerList();
}

TSharedRef<ITableRow> SLayerListView::MakeLayerWidget(TWeakObjectPtr<UILayer> LayerItem, const TSharedRef<STableViewBase>& OwnerTable)
{
    return
        SNew(STableRow<TWeakObjectPtr<UILayer>>, OwnerTable)
        [
            SNew(SLayerWidgetRow)
            .Layer(LayerItem)
            .EditorSubsystem(EditorSubsystemPtr)
        ];
}

void SLayerListView::HandleLayerStackModified(ULayerStack* Stack, ELayerModificationType ModType)
{
    // Refresh the layer list when the stack is modified
    RefreshLayerList();
}

void SLayerListView::RefreshLayerList()
{
    LayerItems.Empty();

    if (ULayerForgeEditorSubsystem* Subsystem = EditorSubsystemPtr.Get())
    {
        // For now, we need to get the currently selected asset's layer stack
        // In a full implementation, we would track the current context
        // For this phase, we'll just show a placeholder or the first available stack
        
        // TODO: Implement proper context tracking to show the layer stack for the currently selected asset
        // For now, we'll iterate through all known assets and show the first one with layers
        for (auto& Pair : Subsystem->AssetLayerStackMap)
        {
            if (Pair.Value.IsValid() && Pair.Value->GetNumLayers() > 0)
            {
                // Add all layers from this stack to our list
                for (int32 i = 0; i < Pair.Value->GetNumLayers(); ++i)
                {
                    if (TObjectPtr<UILayer> Layer = Pair.Value->GetLayerAt(i))
                    {
                        LayerItems.Add(Layer);
                    }
                }
                break; // Just show the first stack for now
            }
        }
    }
    
    // Notify the list view that items have changed
    if (LayerListView.IsValid())
    {
        LayerListView->RequestListRefresh();
    }
}