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
    // Start with identity transform
    FTransform CombinedTransform = FTransform::Identity;
    
    // Apply each layer's transform in order
    for (TObjectPtr<UILayer> Layer : Layers)
    {
        if (Layer.IsValid() && Layer->IsEnabled())
        {
            // Skip soloed layers unless this is the soloed layer
            bool bIsSoloed = Layer->IsSoloed();
            bool bAnyLayerSoloed = false;
            
            // Check if any layer is soloed
            for (TObjectPtr<UILayer> OtherLayer : Layers)
            {
                if (OtherLayer.IsValid() && OtherLayer->IsSoloed())
                {
                    bAnyLayerSoloed = true;
                    break;
                }
            }
            
            // If any layer is soloed and this layer isn't soloed, skip it
            if (bAnyLayerSoloed && !bIsSoloed)
            {
                continue;
            }
            
            // Get the layer's transform and combine it
            FTransform LayerTransform = Layer->EvaluateTransform();
            CombinedTransform = LayerTransform * CombinedTransform;
        }
    }
    
    return CombinedTransform;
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
                // Add layer class information for polymorphic deserialization
                UClass* LayerClass = Layer->GetClass();
                LayerJson->SetStringField(TEXT("LayerClass"), LayerClass->GetName());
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

        // Get the layer class from JSON for polymorphic deserialization
        FString LayerClassName;
        UClass* LayerClass = UBaseLayer::StaticClass(); // Default to base layer

        if (LayerJson->TryGetStringField(TEXT("LayerClass"), LayerClassName))
        {
            // Try to find the class by name
            LayerClass = FindObject<UClass>(ANY_PACKAGE, *LayerClassName);
            if (!LayerClass)
            {
                // Try to load it if it wasn't found
                LayerClass = LoadClass<UBaseLayer>(NULL, *LayerClassName);
            }
            
            // If still not found, fall back to base layer
            if (!LayerClass || !LayerClass->IsChildOf(UBaseLayer::StaticClass()))
            {
                LayerClass = UBaseLayer::StaticClass();
            }
        }

        // Create and deserialize the layer
        UBaseLayer* NewLayer = NewObject<UBaseLayer>(this, LayerClass);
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