// LayerJsonSerializer.h - Static utility class for JSON serialization/deserialization
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Layers/BaseLayer.h"
#include "Layers/LayerStack.h"

class FJsonObject;
class UBaseLayer;
class ULayerStack;

/**
 * Static utility class for serializing and deserializing layer data to/from JSON
 */
class LAYERFORGERUNTIME_API FLayerJsonSerializer
{
public:
    // Layer serialization
    static TSharedPtr<FJsonObject> SerializeLayer(const UBaseLayer* Layer);
    static bool DeserializeLayer(UObject* Outer, TSubclassOf<UBaseLayer> LayerClass, const TSharedPtr<FJsonObject>& JsonObject, UBaseLayer*& OutLayer);
    
    // Stack serialization
    static TSharedPtr<FJsonObject> SerializeStack(const ULayerStack* Stack);
    static bool DeserializeStack(UObject* Outer, ULayerStack*& OutStack, const TSharedPtr<FJsonObject>& JsonObject);
};