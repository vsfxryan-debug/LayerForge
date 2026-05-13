// BaseLayer.h - Abstract base class providing common functionality
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "ILayer.h"
#include "BaseLayer.generated.h"

/**
 * Abstract base class for layer objects
 */
UCLASS(Abstract)
class LAYERFORGERUNTIME_API UBaseLayer : public UObject, public ILayer
{
    GENERATED_BODY()

public:
    UBaseLayer();

    // ILayer interface
    virtual FGuid GetLayerID() const override;
    virtual FText GetLayerName() const override;
    virtual void SetLayerName(const FText& NewName) override;
    virtual bool IsEnabled() const override;
    virtual void SetEnabled(bool bEnabled) override;
    virtual bool IsSoloed() const override;
    virtual void SetSoloed(bool bSoloed) override;
    virtual bool IsLocked() const override;
    virtual void SetLocked(bool bLocked) override;
    virtual FDateTime GetCreationTimestamp() const override;

    // Serialization helpers
    virtual TSharedPtr<FJsonObject> Serialize() const override;
    virtual bool Deserialize(const TSharedPtr<FJsonObject>& JsonObject) override;

protected:
    UPROPERTY()
    FGuid LayerID;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText LayerName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    uint32 bEnabled : 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    uint32 bSoloed : 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    uint32 bLocked : 1;

    UPROPERTY()
    FDateTime CreationTimestamp;
};