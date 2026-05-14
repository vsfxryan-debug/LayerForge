// ILayer.h - Abstract base interface
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ILayer.generated.h"

UINTERFACE(MinimalAPI)
class UILayer : public UInterface
{
    GENERATED_BODY()
};

/**
 * Interface for layer objects
 */
class LAYERFORGERUNTIME_API IILayer
{
    GENERATED_IINTERFACE_BODY()

public:
    // Core properties
    virtual FGuid GetLayerID() const = 0;
    virtual FText GetLayerName() const = 0;
    virtual void SetLayerName(const FText& NewName) = 0;
    virtual bool IsEnabled() const = 0;
    virtual void SetEnabled(bool bEnabled) = 0;
    virtual bool IsSoloed() const = 0;
    virtual void SetSoloed(bool bSoloed) = 0;
    virtual bool IsLocked() const = 0;
    virtual void SetLocked(bool bLocked) = 0;
    virtual FDateTime GetCreationTimestamp() const = 0;

    // Transform evaluation
    virtual FTransform EvaluateTransform() const = 0;

    // Serialization
    virtual TSharedPtr<FJsonObject> Serialize() const = 0;
    virtual bool Deserialize(const TSharedPtr<FJsonObject>& JsonObject) = 0;
};