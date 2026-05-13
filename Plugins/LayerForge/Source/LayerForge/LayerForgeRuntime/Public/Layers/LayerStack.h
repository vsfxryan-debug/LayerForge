// LayerStack.h - Container for managing ordered layers
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "ILayer.h"
#include "LayerStack.generated.h"

UENUM()
enum class ELayerModificationType : uint8
{
    LayerAdded,
    LayerRemoved,
    LayerMoved,
    LayerPropertiesChanged
};

/**
 * Container for managing ordered layers
 */
UCLASS()
class LAYERFORGERUNTIME_API ULayerStack : public UObject
{
    GENERATED_BODY()

public:
    ULayerStack();

    // Layer management
    UILayer* AddLayer(TSubclassOf<UBaseLayer> LayerClass);
    bool RemoveLayer(UILayer* Layer);
    bool MoveLayer(int32 FromIndex, int32 ToIndex);
    int32 GetLayerIndex(UILayer* Layer) const;
    int32 GetNumLayers() const;
    UILayer* GetLayerAt(int32 Index) const;

    // Stack evaluation
    FTransform EvaluateStackTransform() const;

    // Serialization
    TSharedPtr<FJsonObject> SerializeStack() const;
    bool DeserializeStack(const TSharedPtr<FJsonObject>& JsonObject);

    // Events
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStackModified, ULayerStack*, Stack, ELayerModificationType, ModType);
    UPROPERTY(BlueprintAssignable)
    FOnStackModified OnStackModified;

protected:
    UPROPERTY()
    TArray<TObjectPtr<UILayer>> Layers;

    // Helper for calculating combined transform
    FTransform CalculateCombinedTransform(int32 StartIndex, int32 EndIndex) const;
};