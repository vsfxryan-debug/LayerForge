// LayerStack.cpp
#include "LayerStack.h"
#include "BaseLayer.h"
#include "JsonObjectConverter.h"

ULayerStack::ULayerStack()
{
}

UILayer* ULayerStack::AddLayer(TSubclassOf<UBaseLayer> LayerClass)
{
    if (!LayerClass)
    {
        return nullptr;
    }

    UBaseLayer* NewLayer = NewObject<UBaseLayer>(this, LayerClass);
    if (!NewLayer)
    {
        return nullptr;
    }

    Layers.Add(NewLayer);
    OnStackModified.Broadcast(this, ELayerModificationType::LayerAdded);
    return NewLayer;
}

bool ULayerStack::RemoveLayer(UILayer* Layer)
{
    if (!Layer)
    {
        return false;
    }

    int32 Index = Layers.Find(Layer);
    if (Index == INDEX_NONE)
    {
        return false;
    }

    Layers.RemoveAt(Index);
    OnStackModified.Broadcast(this, ELayerModificationType::LayerRemoved);
    return true;
}

bool ULayerStack::MoveLayer(int32 FromIndex, int32 ToIndex)
{
    if (FromIndex < 0 || FromIndex >= Layers.Num() || ToIndex < 0 || ToIndex >= Layers.Num())
    {
        return false;
    }

    if (FromIndex == ToIndex)
    {
        return true;
    }

    TObjectPtr<UILayer> LayerToMove = Layers[FromIndex];
    Layers.RemoveAt(FromIndex);
    Layers.Insert(LayerToMove, ToIndex);

    OnStackModified.Broadcast(this, ELayerModificationType::LayerMoved);
    return true;
}

int32 ULayerStack::GetLayerIndex(UILayer* Layer) const
{
    if (!Layer)
    {
        return INDEX_NONE;
    }
    return Layers.Find(Layer);
}

int32 ULayerStack::GetNumLayers() const
{
    return Layers.Num();
}

UILayer* ULayerStack::GetLayerAt(int32 Index) const
{
    if (Index < 0 || Index >= Layers.Num())
    {
        return nullptr;
    }
    return Layers[Index];
}

FTransform ULayerStack::EvaluateStackTransform() const
{
    // For now, we return an identity transform.
    // In a later phase, we will evaluate the transforms of the layers and combine them.
    return FTransform::Identity;
}

TSharedPtr<FJsonObject> ULayerStack::SerializeStack() const
{
    TSharedPtr<FJsonObject> RootObject = MakeShared<FJsonObject>();
    TArray<TSharedPtr<FJsonObject>> LayersArray;

    for (TObjectPtr<UILayer> Layer : Layers)
    {
        if (Layer.IsValid())
        {
            TSharedPtr<FJsonObject> LayerJson = Layer->Serialize();
            if (LayerJson.IsValid())
            {
                LayersArray.Add(LayerJson);
            }
        }
    }

    RootObject->SetArrayField(TEXT("Layers"), LayersArray);
    return RootObject;
}

bool ULayerStack::DeserializeStack(const TSharedPtr<FJsonObject>& JsonObject)
{
    if (!JsonObject.IsValid())
    {
        return false;
    }

    TArray<TSharedPtr<FJsonObject>> LayersArray;
    if (!JsonObject->TryGetArrayField(TEXT("Layers"), LayersArray))
    {
        return false;
    }

    // Clear existing layers
    Layers.Empty();

    for (TSharedPtr<FJsonObject> LayerJson : LayersArray)
    {
        if (!LayerJson.IsValid())
        {
            continue;
        }

        // We don't have the specific layer class here, so we default to UBaseLayer.
        // In a more advanced system, we would store the class type in the JSON.
        UBaseLayer* NewLayer = NewObject<UBaseLayer>(this, UBaseLayer::StaticClass());
        if (NewLayer && NewLayer->Deserialize(LayerJson))
        {
            Layers.Add(NewLayer);
        }
    }

    OnStackModified.Broadcast(this, ELayerModificationType::LayerPropertiesChanged);
    return true;
}

FTransform ULayerStack::CalculateCombinedTransform(int32 StartIndex, int32 EndIndex) const
{
    // Placeholder: In the future, we will combine transforms from StartIndex to EndIndex.
    // For now, return identity.
    return FTransform::Identity;
}