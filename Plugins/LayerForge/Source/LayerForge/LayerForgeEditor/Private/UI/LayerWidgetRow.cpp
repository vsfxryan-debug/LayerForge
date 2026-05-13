// LayerWidgetRow.cpp
#include "LayerWidgetRow.h"
#include "LayerForgeEditorSubsystem.h"
#include "Layers/BaseLayer.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "Framework/Commands/UIAction.h"
#include "Framework/Commands/UICommandList.h"
#include "Styling/SlateTypes.h"
#include "Widgets/Input/SSplitter.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Images.h"
#include "EditorStyleSet.h"

void SLayerWidgetRow::Construct(const FArguments& InArgs)
{
    LayerPtr = InArgs._Layer;
    EditorSubsystemPtr = InArgs._EditorSubsystem;

    ChildSlot
    [
        SNew(SHorizontalBox)

        // Eye icon (enabled/disabled toggle)
        + SHorizontalBox::Slot()
        .AutoWidth()
        .Padding(2.0f)
        [
            SNew(SCheckBox)
            .IsChecked(this, &SLayerWidgetRow::IsLayerEnabled)
            .OnCheckStateChanged(this, &SLayerWidgetRow::HandleToggleEnabled)
            .ToolTipText(LOCTEXT("ToggleEnabledTooltip", "Toggle layer enabled/disabled"))
        ]

        // Solo button (mutually exclusive)
        + SHorizontalBox::Slot()
        .AutoWidth()
        .Padding(2.0f)
        [
            SNew(SCheckBox)
            .IsChecked(this, &SLayerWidgetRow::IsLayerSoloed)
            .OnCheckStateChanged(this, &SLayerWidgetRow::HandleToggleSoloed)
            .ToolTipText(LOCTEXT("ToggleSoloedTooltip", "Toggle layer solo"))
            .Style(FEditorStyle::Get(), "ToggleButtonCheckbox")
        ]

        // Lock icon
        + SHorizontalBox::Slot()
        .AutoWidth()
        .Padding(2.0f)
        [
            SNew(SCheckBox)
            .IsChecked(this, &SLayerWidgetRow::IsLayerLocked)
            .OnCheckStateChanged(this, &SLayerWidgetRow::HandleToggleLocked)
            .ToolTipText(LOCTEXT("ToggleLockedTooltip", "Toggle layer locked"))
        ]

        // Editable name field
        + SHorizontalBox::Slot()
        .FillWidth(1.0f)
        .Padding(2.0f)
        [
            SNew(SEditableTextBox)
            .Text(this, &SLayerWidgetRow::GetLayerName)
            .OnTextCommitted(this, &SLayerWidgetRow::OnLayerNameChanged)
            .ToolTipText(LOCTEXT("EditLayerNameTooltip", "Edit layer name"))
        ]

        // Drag handle (stubbed for Phase 3 reordering)
        + SHorizontalBox::Slot()
        .AutoWidth()
        .Padding(2.0f)
        [
            SNew(SBox)
            .WidthOverride(12.0f)
            [
                SNew(SBorder)
                .BorderImage(FEditorStyle::GetBrush("NoBorder"))
                [
                    SNew(SImage)
                    .Image(FEditorStyle::GetBrush("GenericViewportClient"))
                    .ColorAndOpacity(FSlateColor::UseForeground())
                ]
            ]
        ]

        // Context menu button
        + SHorizontalBox::Slot()
        .AutoWidth()
        .Padding(2.0f)
        [
            SNew(SButton)
            .ButtonStyle(FEditorStyle::Get(), "FlatButton")
            .ToolTipText(LOCTEXT("LayerContextMenuTooltip", "Layer context menu"))
            .OnClicked(this, &SLayerWidgetRow::ShowLayerContextMenu)
            .ContentPadding(2.0f)
            [
                SNew(SImage)
                .Image(FEditorStyle::GetBrush("ComboBox.Button.Image"))
            ]
        ]
    ];
}

FReply SLayerWidgetRow::HandleToggleEnabled()
{
    if (ULayer* Layer = LayerPtr.Get())
    {
        if (ULayerForgeEditorSubsystem* Subsystem = EditorSubsystemPtr.Get())
        {
            Layer->SetEnabled(!Layer->IsEnabled());
            Subsystem->HandleLayerStackModified(Layer->GetOuter(), ELayerModificationType::LayerPropertiesChanged);
        }
    }
    return FReply::Handled();
}

FReply SLayerWidgetRow::HandleToggleSoloed()
{
    if (ULayer* Layer = LayerPtr.Get())
    {
        if (ULayerForgeEditorSubsystem* Subsystem = EditorSubsystemPtr.Get())
        {
            // Toggle solo state
            Layer->SetSoloed(!Layer->IsSoloed());
            
            // If we're soloing this layer, unsolo all others
            if (Layer->IsSoloed())
            {
                UObject* Outer = Layer->GetOuter();
                if (Outer && Outer->IsA(ULayerStack::StaticClass()))
                {
                    ULayerStack* Stack = Cast<ULayerStack>(Outer);
                    for (int32 i = 0; i < Stack->GetNumLayers(); ++i)
                    {
                        UILayer* OtherLayer = Stack->GetLayerAt(i);
                        if (OtherLayer && OtherLayer != Layer)
                        {
                            OtherLayer->SetSoloed(false);
                        }
                    }
                }
            }
            
            Subsystem->HandleLayerStackModified(Layer->GetOuter(), ELayerModificationType::LayerPropertiesChanged);
        }
    }
    return FReply::Handled();
}

FReply SLayerWidgetRow::HandleToggleLocked()
{
    if (ULayer* Layer = LayerPtr.Get())
    {
        if (ULayerForgeEditorSubsystem* Subsystem = EditorSubsystemPtr.Get())
        {
            Layer->SetLocked(!Layer->IsLocked());
            Subsystem->HandleLayerStackModified(Layer->GetOuter(), ELayerModificationType::LayerPropertiesChanged);
        }
    }
    return FReply::Handled();
}

FText SLayerWidgetRow::GetLayerName() const
{
    if (ULayer* Layer = LayerPtr.Get())
    {
        return Layer->GetLayerName();
    }
    return FText::GetEmpty();
}

void SLayerWidgetRow::OnLayerNameChanged(const FText& NewText, ETextCommit::Type CommitInfo)
{
    if (ULayer* Layer = LayerPtr.Get())
    {
        if (ULayerForgeEditorSubsystem* Subsystem = EditorSubsystemPtr.Get())
        {
            Layer->SetLayerName(NewText);
            Subsystem->HandleLayerStackModified(Layer->GetOuter(), ELayerModificationType::LayerPropertiesChanged);
        }
    }
}

FReply SLayerWidgetRow::ShowLayerContextMenu()
{
    if (ULayer* Layer = LayerPtr.Get())
    {
        // Create a menu builder
        FMenuBuilder MenuBuilder(true, nullptr);
        
        MenuBuilder.BeginSection("LayerActions", LOCTEXT("LayerActions", "Layer Actions"));
        {
            MenuBuilder.AddMenuEntry(
                LOCTEXT("RenameLayer", "Rename"),
                LOCTEXT("RenameLayerTooltip", "Rename this layer"),
                FSlateIcon(),
                FUIAction(
                    FExecuteAction::CreateLambda([this, Layer]()
                    {
                        // TODO: Implement rename functionality
                    })
                )
            );
            
            MenuBuilder.AddMenuEntry(
                LOCTEXT("DuplicateLayer", "Duplicate"),
                LOCTEXT("DuplicateLayerTooltip", "Duplicate this layer"),
                FSlateIcon(),
                FUIAction(
                    FExecuteAction::CreateLambda([this, Layer]()
                    {
                        // TODO: Implement duplicate functionality
                    })
                )
            );
            
            MenuBuilder.AddMenuSeparator();
            
            MenuBuilder.AddMenuEntry(
                LOCTEXT("DeleteLayer", "Delete"),
                LOCTEXT("DeleteLayerTooltip", "Delete this layer"),
                FSlateIcon(),
                FUIAction(
                    FExecuteAction::CreateLambda([this, Layer]()
                    {
                        if (ULayerForgeEditorSubsystem* Subsystem = EditorSubsystemPtr.Get())
                        {
                            if (Layer && Layer->GetOuter())
                            {
                                UObject* Outer = Layer->GetOuter();
                                if (Outer && Outer->IsA(ULayerStack::StaticClass()))
                                {
                                    ULayerStack* Stack = Cast<ULayerStack>(Outer);
                                    if (Stack && Stack->RemoveLayer(Layer))
                                    {
                                        Subsystem->HandleLayerStackModified(Stack, ELayerModificationType::LayerRemoved);
                                    }
                                }
                            }
                        }
                    }),
                    FCanExecuteAction()
                )
            );
        }
        MenuBuilder.EndSection();
        
        // Generate the menu content and summon it
        TSharedRef<SWidget> MenuWidget = MenuBuilder.MakeWidget();
        FSlateApplication::Get().PushMenu(
            AsShared(),
            MenuWidget,
            FSlateApplication::Get().GetCursorPos(),
            FPopupTransitionEffect(FPopupTransitionEffect::ContextMenu)
        );
    }
    
    return FReply::Handled();
}