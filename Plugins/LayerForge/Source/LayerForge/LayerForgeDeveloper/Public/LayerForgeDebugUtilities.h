// LayerForgeDebugUtilities.h
#pragma once

#include "CoreMinimal.h"

/**
 * Debug utilities for LayerForge (placeholder for Phase 0)
 */
class LAYERFORGDEVELOPER_API FLayerForgeDebugUtilities
{
public:
    /** Logs a debug message */
    static void LogDebugMessage(const FString& Message);

    /** Asserts a condition and logs a message if false */
    static void DebugAssert(bool Condition, const FString& Message);
};