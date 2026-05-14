// LayerForgeEditorSubsystem.cpp
#include "LayerForgeEditorSubsystem.h"
#include "LayerForgeEditorModule.h"
#include "Layers/BaseLayer.h"
#include "Layers/LayerStack.h"
#include "Serialization/LayerJsonSerializer.h"
#include "Utilities/PathUtilities.h"
#include "Watchers/AssetFileWatcher.h"
#include "Utilities/TransactionUtilities.h"
#include "Replay/LayerReplayHandler.h"
#include "Misc/Paths.h"
#include "HAL/PlatformFilemanager.h"
#include "Interfaces/ITargetPlatformManagerModule.h"
#include "Engine/Engine.h"
#include "UObject/ObjectSaveContext.h"
#include "JsonObjectConverter.h"
#include "Engine/AssetManager.h"
#include "AssetRegistry/AssetRegistryModule.h"

DEFINE_LOG_CATEGORY_STATIC(LogLayerForge, Log, All);

void ULayerForgeEditorSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    UE_LOG(LogLayerForge, Log, TEXT("LayerForgeEditorSubsystem: Initialize"));

    // Initialize file watcher
    FileWatcher = MakeUnique<FAssetFileWatcher>();
    FileWatcher->OnFileChanged.BindRaw(this, &ULayerForgeEditorSubsystem::OnAssetFileChanged);
    FileWatcher->StartWatching();

    // Initialize replay handler
    ReplayHandler = MakeUnique<ULayerReplayHandler>();

    // Initialize preset manager
    PresetManager = MakeUnique<UPresetManager>();
    PresetManager->Initialize();

    // Register for asset reimport events
    if (FAssetRegistryModule::IsAvailable())
    {
        IAssetRegistry& AssetRegistry = FAssetRegistryModule::Get().Get();
        // Note: AssetRegistry doesn't have a direct "reimported" event
        // We'll use OnAssetModified as a proxy, or we could check for specific asset types
        // For now, we'll bind to OnAssetModified and filter if needed
    }
}

void ULayerForgeEditorSubsystem::Deinitialize()
{
    UE_LOG(LogLayerForge, Log, TEXT("LayerForgeEditorSubsystem: Deinitialize"));

    // Stop file watcher
    if (FileWatcher)
    {
        FileWatcher->StopWatching();
        FileWatcher.Reset();
    }

    // Clear the map
    AssetLayerStackMap.Empty();
}

ULayerStack* ULayerForgeEditorSubsystem::GetOrCreateLayerStackForAsset(UObject* Asset)
{
    if (!Asset)
    {
        return nullptr;
    }

    // Check if we already have a layer stack for this asset
    TObjectPtr<ULayerStack>* FoundStack = AssetLayerStackMap.Find(Asset);
    if (FoundStack && FoundStack->IsValid())
    {
        return FoundStack->Get();
    }

    // Try to load from sidecar file
    ULayerStack* LoadedStack = nullptr;
    if (LoadLayerStackForAsset(Asset, LoadedStack))
    {
        AssetLayerStackMap.Add(Asset, LoadedStack);
        return LoadedStack;
    }

    // Create a new layer stack
    ULayerStack* NewStack = NewObject<ULayerStack>();
    if (NewStack)
    {
        AssetLayerStackMap.Add(Asset, NewStack);
        // Optionally, we could add a default layer here
        // NewStack->AddLayer(UBaseLayer::StaticClass());
    }

    return NewStack;
}

bool ULayerForgeEditorSubsystem::RemoveLayerStackForAsset(UObject* Asset)
{
    if (!Asset)
    {
        return false;
    }

    TObjectPtr<ULayerStack>* FoundStack = AssetLayerStackMap.Find(Asset);
    if (FoundStack && FoundStack->IsValid())
    {
        // Remove from map
        AssetLayerStackMap.Remove(Asset);
        // The object will be garbage collected unless something else references it
        return true;
    }

    return false;
}

void ULayerForgeEditorSubsystem::OnAssetFileChanged(const FString& FilePath)
{
    UE_LOG(LogLayerForge, Verbose, TEXT("LayerForgeEditorSubsystem: Asset file changed: %s"), *FilePath);

    // Ignore if it's a layerforge sidecar file to avoid loops
    if (FLayerPathUtilities::IsLayerForgeSidecar(FilePath))
    {
        return;
    }

    // Find the asset that corresponds to this file
    // We assume that the file is an asset file (e.g., .uasset, .umap, etc.) or a source file (like .cpp, .h) that we want to track?
    // For now, we only care about asset files that are loaded in the editor.
    // We'll try to find the asset by its long package name.
    FString AssetLongPackageName = FLayerPathUtilities::SidecarToAssetPath(FilePath);
    if (AssetLongPackageName.IsEmpty())
    {
        // Not an asset we know about
        return;
    }

    // Try to find the loaded asset
    UObject* Asset = StaticFindObjectFast(UObject::StaticClass(), nullptr, *AssetLongPackageName);
    if (!Asset)
    {
        // Asset not loaded, we can't do anything
        return;
    }

    // Get or create the layer stack for this asset
    ULayerStack* Stack = GetOrCreateLayerStackForAsset(Asset);
    if (!Stack)
    {
        return;
    }

    // For now, we just log that we detected a change.
    // In a later phase, we might want to reload the layer stack from the sidecar if it changed on disk.
    // But note: the sidecar is written by us, so we don't expect it to change unless we are in a multi-user scenario.
    // For now, we do nothing.
}

bool ULayerForgeEditorSubsystem::ReloadAsset(UObject* Asset)
{
    if (!Asset)
    {
        UE_LOG(LogLayerForge, Warning, TEXT("LayerForgeEditorSubsystem: Cannot reload null asset"));
        return false;
    }

    // Get the layer stack for this asset
    ULayerStack* Stack = GetOrCreateLayerStackForAsset(Asset);
    if (!Stack)
    {
        UE_LOG(LogLayerForge, Warning, TEXT("LayerForgeEditorSubsystem: Could not get layer stack for asset %s"), *Asset->GetName());
        return false;
    }

    // Reload the layer stack from disk (this will load the latest version)
    ULayerStack* ReloadedStack = nullptr;
    if (!LoadLayerStackForAsset(Asset, ReloadedStack))
    {
        UE_LOG(LogLayerForge, Warning, TEXT("LayerForgeEditorSubsystem: Failed to reload layer stack for asset %s"), *Asset->GetName());
        return false;
    }

    // Update our map with the reloaded stack
    AssetLayerStackMap.Add(Asset, ReloadedStack);

    // Notify that the layer stack has been modified
    HandleLayerStackModified(ReloadedStack, ELayerModificationType::StackLoaded);

    UE_LOG(LogLayerForge, Log, TEXT("LayerForgeEditorSubsystem: Successfully reloaded asset %s"), *Asset->GetName());
    return true;
}

TSharedRef<SWidget> ULayerForgeEditorSubsystem::CreateLayerForgePanel()
{
    // Create the actual layer list view
    return SNew(SLayerListView)
        .EditorSubsystem(this);
}

void ULayerForgeEditorSubsystem::HandleLayerStackModified(ULayerStack* Stack, ELayerModificationType ModType)
{
    UE_LOG(LogLayerForge, Verbose, TEXT("LayerForgeEditorSubsystem: Layer stack modified (%d) for stack %p"), (uint8)ModType, Stack);

    // Find the asset associated with this stack
    UObject* AssociatedAsset = nullptr;
    for (auto& Pair : AssetLayerStackMap)
    {
        if (Pair.Value.Get() == Stack)
        {
            AssociatedAsset = Pair.Key;
            break;
        }
    }

    if (AssociatedAsset)
    {
        // Persist the layer stack to the sidecar file
        PersistLayerStackForAsset(AssociatedAsset, Stack);
    }
}

void ULayerForgeEditorSubsystem::PersistLayerStackForAsset(UObject* Asset, ULayerStack* Stack)
{
    if (!Asset || !Stack)
    {
        return;
    }

    // Get the sidecar path for the asset
    FString AssetLongPackageName;
    if (Asset->GetOutermost() && Asset->GetOutermost()->GetName())
    {
        AssetLongPackageName = Asset->GetOutermost()->GetFullName();
        // Remove the leading "None/" if present
        AssetLongPackageName.ReplaceInline(TEXT("None/"), TEXT(""));
    }
    else
    {
        // Fallback to using the asset's name and outer
        AssetLongPackageName = Asset->GetPathName();
    }

    FString SidecarPath = FLayerPathUtilities::AssetToSidecarPath(AssetLongPackageName);

    // Serialize the stack to JSON
    TSharedPtr<FJsonObject> JsonObject = FLayerJsonSerializer::SerializeStack(Stack);
    if (!JsonObject.IsValid())
    {
        UE_LOG(LogLayerForge, Error, TEXT("LayerForgeEditorSubsystem: Failed to serialize layer stack for asset %s"), *AssetLongPackageName);
        return;
    }

    // Convert JSON object to string
    FString JsonString;
    TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&JsonString);
    FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);

    // Save to file
    FFileHelper::SaveStringToFile(JsonString, *SidecarPath);
    UE_LOG(LogLayerForge, Log, TEXT("LayerForgeEditorSubsystem: Saved layer stack for asset %s to %s"), *AssetLongPackageName, *SidecarPath);
}

bool ULayerForgeEditorSubsystem::LoadLayerStackForAsset(UObject* Asset, ULayerStack*& OutStack)
{
    if (!Asset)
    {
        OutStack = nullptr;
        return false;
    }

    // Get the sidecar path for the asset
    FString AssetLongPackageName = Asset->GetPathName();
    FString SidecarPath = FLayerPathUtilities::AssetToSidecarPath(AssetLongPackageName);

    // Check if the sidecar file exists
    if (!FPaths::FileExists(SidecarPath))
    {
        OutStack = nullptr;
        return false;
    }

    // Load the JSON file
    FString JsonString;
    if (!FFileHelper::LoadFileToString(JsonString, *SidecarPath))
    {
        UE_LOG(LogLayerForge, Error, TEXT("LayerForgeEditorSubsystem: Failed to load layer stack sidecar file %s"), *SidecarPath);
        OutStack = nullptr;
        return false;
    }

    // Parse JSON
    TSharedPtr<FJsonObject> JsonObject;
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
    if (!FJsonSerializer::Deserialize(Reader, JsonObject) || !JsonObject.IsValid())
    {
        UE_LOG(LogLayerForge, Error, TEXT("LayerForgeEditorSubsystem: Failed to parse layer stack JSON from %s"), *SidecarPath);
        OutStack = nullptr;
        return false;
    }

    // Deserialize to layer stack
    OutStack = NewObject<ULayerStack>();
    if (!OutStack)
    {
        UE_LOG(LogLayerForge, Error, TEXT("LayerForgeEditorSubsystem: Failed to create layer stack object for asset %s"), *AssetLongPackageName);
        return false;
    }

    if (!FLayerJsonSerializer::DeserializeStack(GetTransientPackage(), OutStack, JsonObject))
    {
        UE_LOG(LogLayerForge, Error, TEXT("LayerForgeEditorSubsystem: Failed to deserialize layer stack from JSON for asset %s"), *AssetLongPackageName);
        OutStack = nullptr;
        return false;
    }

    UE_LOG(LogLayerForge, Log, TEXT("LayerForgeEditorSubsystem: Loaded layer stack for asset %s from %s"), *AssetLongPackageName, *SidecarPath);
    return true;
}

ULayerForgePreset* ULayerForgeEditorSubsystem::CreatePresetFromAsset(UObject* Asset, const FString& PresetName, const FString& PresetDescription)
{
    if (!PresetManager.IsValid())
    {
        UE_LOG(LogLayerForge, Warning, TEXT("LayerForgeEditorSubsystem: Preset manager not initialized"));
        return nullptr;
    }
    
    return PresetManager->CreatePresetFromAsset(Asset, PresetName, PresetDescription);
}

bool ULayerForgeEditorSubsystem::ApplyPresetToAsset(UObject* Asset, ULayerForgePreset* Preset)
{
    if (!PresetManager.IsValid())
    {
        UE_LOG(LogLayerForge, Warning, TEXT("LayerForgeEditorSubsystem: Preset manager not initialized"));
        return false;
    }
    
    return PresetManager->ApplyPresetToAsset(Asset, Preset);
}