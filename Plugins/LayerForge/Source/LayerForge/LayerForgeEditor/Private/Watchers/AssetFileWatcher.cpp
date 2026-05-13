// AssetFileWatcher.cpp
#include "AssetFileWatcher.h"
#include "HAL/PlatformFilemanager.h"
#include "Misc/ScopeLock.h"
#include "Async/Async.h"
#include "HAL/RunnableThread.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetRegistry/AssetData.h"
#include "Engine/AssetManager.h"

FAssetFileWatcher::FAssetFileWatcher()
    : PlatformWatcherHandle(nullptr)
{
}

FAssetFileWatcher::~FAssetFileWatcher()
{
    StopWatching();
}

void FAssetFileWatcher::StartWatching()
{
    // We'll watch the project's content directory for changes
    FString ContentDir = FPaths::ProjectContentDir();
    PlatformWatcherHandle = FModuleManager::LoadModuleChecked<IFilesystemModule>("Filesystem").GetPlatformFile().GetDirectoryWatcher();

    if (PlatformWatcherHandle.IsValid())
    {
        // Register a callback for when files change
        PlatformWatcherHandle->RegisterDirectoryChangedCallback_Handle(
            ContentDir,
            FDirectoryChanged::FDelegate::CreateRaw(this, &FAssetFileWatcher::HandleFileChanged),
            false, // bWatchTree - we want to watch recursively? For now, just the top level.
            true   // bWatchTree - actually, we do want to watch the tree because assets can be in subfolders
        );
    }

    // Also register for AssetRegistry events to catch .uasset and .umap changes
    if (FAssetRegistryModule::IsAvailable())
    {
        IAssetRegistry& AssetRegistry = FAssetRegistryModule::Get().Get();
        AssetAddedHandle = AssetRegistry.OnAssetAdded().AddRaw(this, &FAssetFileWatcher::HandleAssetAdded);
        AssetDeletedHandle = AssetRegistry.OnAssetDeleted().AddRaw(this, &FAssetFileWatcher::HandleAssetDeleted);
        AssetRenamedHandle = AssetRegistry.OnAssetRenamed().AddRaw(this, &FAssetFileWatcher::HandleAssetRenamed);
        AssetModifiedHandle = AssetRegistry.OnAssetModified().AddRaw(this, &FAssetFileWatcher::HandleAssetModified);
    }
}

void FAssetFileWatcher::StopWatching()
{
    // Unregister AssetRegistry events
    if (FAssetRegistryModule::IsAvailable())
    {
        IAssetRegistry& AssetRegistry = FAssetRegistryModule::Get().Get();
        AssetRegistry.OnAssetAdded().Remove(AssetAddedHandle);
        AssetRegistry.OnAssetDeleted().Remove(AssetDeletedHandle);
        AssetRegistry.OnAssetRenamed().Remove(AssetRenamedHandle);
        AssetRegistry.OnAssetModified().Remove(AssetModifiedHandle);
    }

    if (PlatformWatcherHandle.IsValid())
    {
        PlatformWatcherHandle->UnregisterDirectoryChangedCallback_Handle(PlatformWatcherHandle.ToSharedRef());
        PlatformWatcherHandle.Reset();
    }
}

void FAssetFileWatcher::HandleFileChanged(const FString& Directory, const FFilename& Filename)
{
    // Construct the full file path
    FString FilePath = FPaths::Combine(Directory, Filename);

    // Only process if it's a file we care about (e.g., not a .layerforge.json file itself to avoid loops)
    // Also ignore .uasset and .umap files as they are handled via AssetRegistry
    if (!FLayerPathUtilities::IsLayerForgeSidecar(FilePath) &&
        !FilePath.EndsWith(TEXT(".uasset"), ESearchCase::IgnoreCase) &&
        !FilePath.EndsWith(TEXT(".umap"), ESearchCase::IgnoreCase))
    {
        // Broadcast the change
        OnFileChanged.ExecuteIfBound(FilePath);
    }
}

void FAssetFileWatcher::HandleAssetAdded(const FAssetData& AssetData)
{
    HandleAssetRegistryEvent(AssetData);
}

void FAssetFileWatcher::HandleAssetDeleted(const FAssetData& AssetData)
{
    HandleAssetRegistryEvent(AssetData);
}

void FAssetFileWatcher::HandleAssetRenamed(const FAssetData& AssetData)
{
    HandleAssetRegistryEvent(AssetData);
}

void FAssetFileWatcher::HandleAssetModified(const FAssetData& AssetData)
{
    HandleAssetRegistryEvent(AssetData);
}

void FAssetFileWatcher::HandleAssetRegistryEvent(const FAssetData& AssetData)
{
    // We only care about modifications to assets (add, delete, rename, modify) but we want to trigger on the asset file changing.
    // For simplicity, we'll treat all these events as a potential change to the asset's source file.
    // We'll get the asset's file path and broadcast it.
    FString AssetPath = AssetData.ObjectPath.ToString();
    // Convert the asset path to a long package name and then to a filename?
    // Actually, we want the source file path (e.g., .uasset) but note that the asset data might not have the disk path.
    // We can use the AssetData to get the package name and then convert to a file path.
    // However, note that the AssetRegistry gives us the asset in the content browser, which is the .uasset file.
    // We can get the filename from the ObjectPath.

    // The ObjectPath is like: /Game/MyFolder/MyAsset.MyAsset
    // We want to convert that to a file path: /Game/MyFolder/MyAsset.uasset
    // But note: the AssetData might not be for a uasset? We'll assume it is for now.

    // Remove the asset name after the dot if present (e.g., .MyAsset) and add .uasset
    FString PackageName = AssetPath;
    int32 DotIndex = PackageName.FindLast('.');
    if (DotIndex != INDEX_NONE)
    {
        PackageName = PackageName.Left(DotIndex);
    }

    FString FilePath = FPaths::ConvertRelativePathToFull(FPaths::ProjectContentDir() / (PackageName + TEXT(".uasset")));

    // Only process if it's a file we care about (e.g., not a .layerforge.json file itself to avoid loops)
    if (!FLayerPathUtilities::IsLayerForgeSidecar(FilePath))
    {
        // Broadcast the change
        OnFileChanged.ExecuteIfBound(FilePath);
    }
}