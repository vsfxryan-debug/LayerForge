// LayerForgeDebugUtilities.cpp
#include "LayerForgeDebugUtilities.h"
#include "Misc/OutputDeviceNull.h"

void FLayerForgeDebugUtilities::LogDebugMessage(const FString& Message)
{
    UE_LOG(LogLayerForge, Verbose, TEXT("%s"), *Message);
}

void FLayerForgeDebugUtilities::DebugAssert(bool Condition, const FString& Message)
{
    if (!Condition)
    {
        UE_LOG(LogLayerForge, Error, TEXT("Assertion failed: %s"), *Message);
    }
}