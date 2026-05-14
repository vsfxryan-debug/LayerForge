// TransformLayer.h - Transform layer for translate/rotate/scale operations
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "BaseLayer.h"
#include "TransformLayer.generated.h"

/**
 * Enum for transform operation types
 */
UENUM(BlueprintType)
enum class ETransformOperationType : uint8
{
    Translate UMETA(DisplayName = "Translate"),
    Rotate UMETA(DisplayName = "Rotate"),
    Scale UMETA(DisplayName = "Scale")
};

/**
 * Enum for axis selection
 */
UENUM(BlueprintType)
enum class ETransformAxis : uint8
{
    X UMETA(DisplayName = "X"),
    Y UMETA(DisplayName = "Y"),
    Z UMETA(DisplayName = "Z"),
    XYZ UMETA(DisplayName = "XYZ")
};

/**
 * Transform layer that applies translate/rotate/scale operations
 */
UCLASS(Blueprintable)
class LAYERFORGERUNTIME_API UTransformLayer : public UBaseLayer
{
    GENERATED_BODY()

public:
    UTransformLayer();

    // IILayer interface
    virtual FTransform EvaluateTransform() const override;

    // Serialization
    virtual TSharedPtr<FJsonObject> Serialize() const override;
    virtual bool Deserialize(const TSharedPtr<FJsonObject>& JsonObject) override;

    // Transform properties
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Transform")
    ETransformOperationType OperationType;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Transform")
    ETransformAxis Axis;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Transform")
    float Value;

    // For scale operation, we might want a vector instead of a single value
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Transform")
    FVector ScaleValue;
};