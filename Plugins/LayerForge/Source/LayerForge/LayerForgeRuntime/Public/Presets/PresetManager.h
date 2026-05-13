// PresetManager.h - Manages user presets for layer stacks
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "PresetManager.generated.h"

class ULayerStack;

/**
 * A single preset containing a layer stack and metadata
 */
UCLASS()
class LAYERFORGERUNTIME_API ULayerForgePreset : public UObject
{
    GENERATED_BODY()

public:
    ULayerForgePreset();

    // Preset metadata
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset")
    FText PresetName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preset")
    FText PresetDescription;

    // The actual layer stack
    UPROPERTY()
    TObjectPtr<ULayerStack> LayerStack;

    // Serialization
    TSharedPtr<FJsonObject> Serialize() const;
    bool Deserialize(const TSharedPtr<FJsonObject>& JsonObject);
};

/**
 * Manager for handling user presets (CRUD operations)
 */
UCLASS()
class LAYERFORGERUNTIME_API UPresetManager : public UObject
{
    GENERATED_BODY()

public:
    UPresetManager();

    /// Initialize the preset manager, loads presets from disk
    void Initialize();

    /// Get all presets
    TArray<TObjectPtr<ULayerForgePreset>> GetAllPresets() const;

    /// Get a preset by name
    ULayerForgePreset* GetPresetByName(const FString& Name) const;

    /// Add a new preset
    bool AddPreset(ULayerForgePreset* Preset);

    /// Update an existing preset
    bool UpdatePreset(const FString& Name, ULayerForgePreset* Preset);

    /// Delete a preset by name
    bool DeletePreset(const FString& Name);

    /// Save all presets to disk
    bool SavePresets() const;

    /// Load presets from disk
    bool LoadPresets();

    /// Create a preset from the current layer stack of an asset
    ULayerForgePreset* CreatePresetFromAsset(UObject* Asset, const FString& PresetName, const FString& PresetDescription = FString());

    /// Apply a preset to an asset (replaces the asset's current layer stack)
    bool ApplyPresetToAsset(UObject* Asset, ULayerForgePreset* Preset);

private:
    /// Get the path to the presets file
    FString GetPresetsFilePath() const;

    /// Internal storage of presets
    TArray<TObjectPtr<ULayerForgePreset>> Presets;
};