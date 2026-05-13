// LayerForgePanel.cpp
#include "LayerForgePanel.h"
#include "LayerForgeEditorSubsystem.h"
#include "Presets/PresetManager.h"
#include "Components/ComboBoxString.h"
#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "Blueprint/WidgetTree.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Engine/Engine.h"

void ULayerForgePanel::NativeConstruct()
{
    Super::NativeConstruct();

    // Bind UI events if the widgets are bound
    if (PresetComboBox)
    {
        PresetComboBox->OnSelectionChanged.AddDynamic(this, &ULayerForgePanel::OnPresetSelected);
    }
    
    if (ApplyPresetButton)
    {
        ApplyPresetButton->OnClicked.AddDynamic(this, &ULayerForgePanel::OnApplyPresetClicked);
    }
    
    if (SaveAsPresetButton)
    {
        SaveAsPresetButton->OnClicked.AddDynamic(this, &ULayerForgePanel::OnSaveAsPresetClicked);
    }
    
    // Refresh the preset list
    RefreshPresetList();
}

void ULayerForgePanel::SetEditorSubsystem(ULayerForgeEditorSubsystem* InEditorSubsystem)
{
    EditorSubsystem = InEditorSubsystem;
}

void ULayerForgePanel::SetPresetManager(UPresetManager* InPresetManager)
{
    PresetManager = InPresetManager;
}

void ULayerForgePanel::OnPresetSelected(FString SelectedItem, ESelectInfo::Type SelectionType)
{
    // Handle preset selection if needed
}

void ULayerForgePanel::OnApplyPresetClicked()
{
    ApplySelectedPreset();
}

void ULayerForgePanel::OnSaveAsPresetClicked()
{
    SaveCurrentStackAsPreset();
}

void ULayerForgePanel::RefreshPresetList()
{
    if (!PresetComboBox || !PresetManager.IsValid())
    {
        return;
    }
    
    // Clear current items
    PresetComboBox->ClearOptions();
    
    // Add all preset names to the combo box
    TArray<TObjectPtr<ULayerForgePreset>> Presets = PresetManager->GetAllPresets();
    for (const TObjectPtr<ULayerForgePreset>& Preset : Presets)
    {
        if (Preset.IsValid())
        {
            PresetComboBox->AddOption(Preset->PresetName.ToString());
        }
    }
}

void ULayerForgePanel::ApplySelectedPreset()
{
    if (!PresetComboBox || !EditorSubsystem.IsValid() || !PresetManager.IsValid())
    {
        return;
    }
    
    FString SelectedPresetName = PresetComboBox->GetSelectedOption();
    if (SelectedPresetName.IsEmpty())
    {
        return;
    }
    
    // We need to know which asset to apply the preset to
    // For now, we'll use a placeholder - in a real implementation, 
    // we would get the currently selected asset from the editor
    UObject* TargetAsset = nullptr;
    
    // TODO: Get the currently selected asset from the editor
    // For now, we'll just log that we can't apply without a target
    UE_LOG(LogLayerForge, Warning, TEXT("LayerForgePanel: Cannot apply preset - no target asset selected"));
    
    // In a real implementation:
    // ULayerForgePreset* Preset = PresetManager->GetPresetByName(SelectedPresetName);
    // if (Preset && TargetAsset)
    // {
    //     PresetManager->ApplyPresetToAsset(TargetAsset, Preset);
    // }
}

void ULayerForgePanel::SaveCurrentStackAsPreset()
{
    if (!PresetNameInput || !EditorSubsystem.IsValid() || !PresetManager.IsValid())
    {
        return;
    }
    
    FString PresetName = PresetNameInput->GetText().ToString();
    if (PresetName.IsEmpty())
    {
        UE_LOG(LogLayerForge, Warning, TEXT("LayerForgePanel: Cannot save preset - preset name is empty"));
        return;
    }
    
    // We need to know which asset's layer stack to save
    // For now, we'll use a placeholder - in a real implementation, 
    // we would get the currently selected asset from the editor
    UObject* SourceAsset = nullptr;
    
    // TODO: Get the currently selected asset from the editor
    // For now, we'll just log that we can't save without a source
    UE_LOG(LogLayerForge, Warning, TEXT("LayerForgePanel: Cannot save preset - no source asset selected"));
    
    // In a real implementation:
    // if (SourceAsset)
    // {
    //     ULayerForgePreset* NewPreset = PresetManager->CreatePresetFromAsset(SourceAsset, PresetName);
    //     if (NewPreset)
    //     {
    //         RefreshPresetList();
    //         PresetNameInput->SetText(FText::GetEmpty());
    //     }
    // }
}