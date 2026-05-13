// LayerForgeEditorSubsystem.h - Central editor subsystem
#pragma once

#include "CoreMinimal.h"
#include "Engine/EngineTypes.h"
#include "Engine/EngineBaseTypes.h"
#include "Subsystems/EditorSubsystem.h"
#include "Layers/LayerStack.h"
#include "Watchers/AssetFileWatcher.h"
#include "Replay/LayerReplayHandler.h"
#include "Presets/PresetManager.h"
#include "LayerForgeEditorSubsystem.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogLayerForge, Log, All);

/**
 * Central subsystem for managing LayerForge functionality
 */
UCLASS()
class LAYERFORGEDITOR_API ULayerForgeEditorSubsystem : public UEditorSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    // Public API
    ULayerStack* GetOrCreateLayerStackForAsset(UObject* Asset);
    bool RemoveLayerStackForAsset(UObject* Asset);

    // File watching callbacks
    void OnAssetFileChanged(const FString& FilePath);

    // Manual reload functionality
    UFUNCTION(BlueprintCallable, Category = "LayerForge")
    bool ReloadAsset(UObject* Asset);

    // Preset functionality
    UFUNCTION(BlueprintCallable, Category = "LayerForge")
    ULayerForgePreset* CreatePresetFromAsset(UObject* Asset, const FString& PresetName, const FString& PresetDescription = FString());

    UFUNCTION(BlueprintCallable, Category = "LayerForge")
    bool ApplyPresetToAsset(UObject* Asset, ULayerForgePreset* Preset);

    // UI integration
    TSharedRef<SWidget> CreateLayerForgePanel();

protected:
    // Internal data structures
    TMap<UObject*, TObjectPtr<ULayerStack>> AssetLayerStackMap;

    // File watcher handle
    TUniquePtr<FAssetFileWatcher> FileWatcher;

    // Replay handler
    TUniquePtr<ULayerReplayHandler> ReplayHandler;

    // Preset manager
    TUniquePtr<UPresetManager> PresetManager;

    // Helper methods
    void HandleLayerStackModified(ULayerStack* Stack, ELayerModificationType ModType);
    void PersistLayerStackForAsset(UObject* Asset, ULayerStack* Stack);
    bool LoadLayerStackForAsset(UObject* Asset, ULayerStack*& OutStack);
};