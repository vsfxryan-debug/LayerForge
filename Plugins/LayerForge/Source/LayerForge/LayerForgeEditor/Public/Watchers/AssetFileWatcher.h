// AssetFileWatcher.h - Watches for changes to source files
#pragma once

#include "CoreMinimal.h"
#include "Delegates/Delegate.h"
#include "HAL/PlatformFilemanager.h"

/**
 * File watcher for detecting changes to asset files
 */
class LAYERFORGEDITOR_API FAssetFileWatcher
{
public:
    FAssetFileWatcher();
    ~FAssetFileWatcher();

    void StartWatching();
    void StopWatching();

    // Delegates
    DECLARE_DELEGATE_OneParam(FOnFileChanged, const FString& /*FilePath*/);
    FOnFileChanged OnFileChanged;

private:
    // Platform-specific file watching implementation
    TSharedPtr<class FDirectoryWatcher> PlatformWatcherHandle;

    // Internal callback for file system changes
    void HandleFileChanged(const FString& Directory, const FFilename& Filename);

    // AssetRegistry callbacks
    void HandleAssetAdded(const FAssetData& AssetData);
    void HandleAssetDeleted(const FAssetData& AssetData);
    void HandleAssetRenamed(const FAssetData& AssetData);
    void HandleAssetModified(const FAssetData& AssetData);

    // AssetRegistry handles
    FDelegateHandle AssetAddedHandle;
    FDelegateHandle AssetDeletedHandle;
    FDelegateHandle AssetRenamedHandle;
    FDelegateHandle AssetModifiedHandle;
};