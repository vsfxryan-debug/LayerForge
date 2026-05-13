// PathUtilities.h - Static helper for asset/sidecar mapping
#pragma once

#include "CoreMinimal.h"

/**
 * Static helper functions for converting between asset paths and sidecar JSON paths
 */
class LAYERFORGERUNTIME_API FLayerPathUtilities
{
public:
    // Converts asset path to sidecar JSON path
    static FString AssetToSidecarPath(const FString& AssetPath);
    
    // Converts sidecar path back to asset path
    static FString SidecarToAssetPath(const FString& SidecarPath);
    
    // Checks if a file is a valid LayerForge sidecar
    static bool IsLayerForgeSidecar(const FString& FilePath);
    
    // Gets the asset name from either asset or sidecar path
    static FString GetAssetNameFromPath(const FString& FilePath);
};