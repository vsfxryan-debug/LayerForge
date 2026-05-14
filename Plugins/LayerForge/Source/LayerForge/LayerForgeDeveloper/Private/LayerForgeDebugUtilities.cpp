// LayerForgeDebugUtilities.cpp
#include "LayerForgeDebugUtilities.h"
#include "Misc/OutputDeviceNull.h"
#include "Misc/MessageLog.h"

void FLayerForgeDebugUtilities::LogDebugMessage(const FString& Message)
{
    UE_LOG(LogTemp, Verbose, TEXT("%s"), *Message);
}

void FLayerForgeDebugUtilities::DebugAssert(bool Condition, const FString& Message)
{
    if (!Condition)
    {
        UE_LOG(LogTemp, Error, TEXT("Assertion failed: %s"), *Message);
    }
}