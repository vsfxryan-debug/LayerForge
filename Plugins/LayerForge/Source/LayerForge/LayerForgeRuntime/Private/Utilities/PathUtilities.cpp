// PathUtilities.cpp
#include "PathUtilities.h"
#include "Misc/Paths.h"
#include "HAL/PlatformFilemanager.h"
#include "Packages/PackageName.h"

FString FLayerPathUtilities::AssetToSidecarPath(const FString& AssetPath)
{
    // Convert long package name to filename if possible
    FString Filename;
    if (FPackageName::TryConvertLongPackageNameToFilename(AssetPath, Filename))
    {
        return Filename + TEXT(".layerforge.json");
    }
    // Fallback: treat AssetPath as a file path and append extension
    return AssetPath + TEXT(".layerforge.json");
}

FString FLayerPathUtilities::SidecarToAssetPath(const FString& SidecarPath)
{
    // Remove the .layerforge.json extension
    FString AssetPath = SidecarPath;
    AssetPath.RemoveFromEnd(TEXT(".layerforge.json"));

    // Try to convert filename to long package name
    FString LongPackageName;
    if (FPackageName::TryConvertFilenameToLongPackageName(AssetPath, LongPackageName))
    {
        return LongPackageName;
    }
    // Fallback: return the path without extension
    return AssetPath;
}

bool FLayerPathUtilities::IsLayerForgeSidecar(const FString& FilePath)
{
    return FilePath.EndsWith(TEXT(".layerforge.json"), ESearchCase::IgnoreCase);
}

FString FLayerPathUtilities::GetAssetNameFromPath(const FString& FilePath)
{
    // Extract filename without extension
    FString Filename = FPaths::GetCleanFilename(FilePath);
    Filename.RemoveFromEnd(TEXT(".layerforge.json"));
    return FPaths::GetBaseFilename(Filename, false);
}