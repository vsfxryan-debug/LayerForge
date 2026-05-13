// LayerForgeTypes.h - Common type definitions for LayerForge
#pragma once

#include "CoreMinimal.h"

/**
 * Enumeration for layer types (to be expanded in later phases)
 */
UENUM(BlueprintType)
namespace ELayerType
{
    enum Type
    {
        Invalid,
        Transform,
        // Add more layer types as needed
    };
}

/**
 * Flags for layer properties
 */
enum class ELayerFlags : uint8
{
    None        = 0,
    Enabled     = 1 << 0,
    Soloed      = 1 << 1,
    Locked      = 1 << 2,
    Visible     = 1 << 3,
};

/**
 * Helper functions for ELayerFlags
 */
inline ELayerFlags operator|(ELayerFlags A, ELayerFlags B)
{
    return static_cast<ELayerFlags>(static_cast<uint8>(A) | static_cast<uint8>(B));
}

inline ELayerFlags operator&(ELayerFlags A, ELayerFlags B)
{
    return static_cast<ELayerFlags>(static_cast<uint8>(A) & static_cast<uint8>(B));
}

inline ELayerFlags& operator|=(ELayerFlags& A, ELayerFlags B)
{
    A = A | B;
    return A;
}

inline ELayerFlags& operator&=(ELayerFlags& A, ELayerFlags B)
{
    A = A & B;
    return A;
}

inline ELayerFlags operator~(ELayerFlags A)
{
    return static_cast<ELayerFlags>(~static_cast<uint8>(A));
}