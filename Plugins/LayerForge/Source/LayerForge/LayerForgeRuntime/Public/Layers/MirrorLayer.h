// MirrorLayer.h - Mirror layer for mirror operations across planes
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "BaseLayer.h"
#include "MirrorLayer.generated.h"

/**
 * Enum for mirror plane selection
 */
UENUM(BlueprintType)
enum class EMirrorPlane : uint8
{
    XY UMETA(DisplayName = "XY Plane"),
    XZ UMETA(DisplayName = "XZ Plane"),
    YZ UMETA(DisplayName = "YZ Plane"),
    Custom UMETA(DisplayName = "Custom Plane")
};

/**
 * Mirror layer that mirrors across a specified plane
 */
UCLASS(Blueprintable)
class LAYERFORGERUNTIME_API UMirrorLayer : public UBaseLayer
{
    GENERATED_BODY()

public:
    UMirrorLayer();

    // IILayer interface
    virtual FTransform EvaluateTransform() const override;

    // Serialization
    virtual TSharedPtr<FJsonObject> Serialize() const override;
    virtual bool Deserialize(const TSharedPtr<FJsonObject>& JsonObject) override;

    // Mirror properties
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mirror")
    EMirrorPlane MirrorPlane;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mirror")
    FVector PlaneNormal; // Used when MirrorPlane is Custom

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mirror")
    FVector PlanePosition; // Position of the mirror plane
};