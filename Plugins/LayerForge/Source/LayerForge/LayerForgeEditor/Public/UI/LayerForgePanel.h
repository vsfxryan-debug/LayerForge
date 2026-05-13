// LayerForgePanel.h
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LayerForgePanel.generated.h"

class ULayerForgeEditorSubsystem;
class UPresetManager;

/**
 * Main panel for LayerForge functionality
 */
UCLASS()
class LAYERFORGEDITOR_API ULayerForgePanel : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;

    /** Set the editor subsystem */
    UFUNCTION(BlueprintCallable, Category = "LayerForge")
    void SetEditorSubsystem(ULayerForgeEditorSubsystem* InEditorSubsystem);

    /** Set the preset manager */
    UFUNCTION(BlueprintCallable, Category = "LayerForge")
    void SetPresetManager(UPresetManager* InPresetManager);

protected:
    // UI elements
    UPROPERTY(meta = (BindWidget))
    class UComboBoxString* PresetComboBox;

    UPROPERTY(meta = (BindWidget))
    class UButton* ApplyPresetButton;

    UPROPERTY(meta = (BindWidget))
    class UButton* SaveAsPresetButton;

    UPROPERTY(meta = (BindWidget))
    class UEditableTextBox* PresetNameInput;

    // Internal data
    TWeakObjectPtr<ULayerForgeEditorSubsystem> EditorSubsystem;
    TWeakObjectPtr<UPresetManager> PresetManager;

    // Event handlers
    UFUNCTION()
    void OnPresetSelected(FString SelectedItem, ESelectInfo::Type SelectionType);

    UFUNCTION()
    void OnApplyPresetClicked();

    UFUNCTION()
    void OnSaveAsPresetClicked();

    // Helper functions
    void RefreshPresetList();
    void ApplySelectedPreset();
    void SaveCurrentStackAsPreset();
};