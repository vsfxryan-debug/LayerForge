// AssetFileWatcher.cpp
#include "AssetFileWatcher.h"
#include "HAL/PlatformFilemanager.h"
#include "Misc/ScopeLock.h"
#include "Async/Async.h"
#include "HAL/RunnableThread.h"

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
}

void FAssetFileWatcher::StopWatching()
{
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
    if (!FLayerPathUtilities::IsLayerForgeSidecar(FilePath))
    {
        // Broadcast the change
        OnFileChanged.ExecuteIfBound(FilePath);
    }
}