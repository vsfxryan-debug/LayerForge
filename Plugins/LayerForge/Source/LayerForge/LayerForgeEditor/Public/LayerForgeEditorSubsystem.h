// LayerForgeEditorSubsystem.h - Central editor subsystem
#pragma once

#include "CoreMinimal.h"
#include "Engine/EngineTypes.h"
#include "Engine/EngineBaseTypes.h"
#include "Subsystems/EditorSubsystem.h"
#include "Layers/LayerStack.h"
#include "Watchers/AssetFileWatcher.h"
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

    // UI integration
    TSharedRef<SWidget> CreateLayerForgePanel();

protected:
    // Internal data structures
    TMap<UObject*, TObjectPtr<ULayerStack>> AssetLayerStackMap;

    // File watcher handle
    TUniquePtr<FAssetFileWatcher> FileWatcher;

    // Helper methods
    void HandleLayerStackModified(ULayerStack* Stack, ELayerModificationType ModType);
    void PersistLayerStackForAsset(UObject* Asset, ULayerStack* Stack);
    bool LoadLayerStackForAsset(UObject* Asset, ULayerStack*& OutStack);
};