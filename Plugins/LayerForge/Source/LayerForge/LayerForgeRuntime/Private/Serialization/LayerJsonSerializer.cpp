// LayerJsonSerializer.cpp
#include "LayerJsonSerializer.h"
#include "JsonObjectConverter.h"

TSharedPtr<FJsonObject> FLayerJsonSerializer::SerializeLayer(const UBaseLayer* Layer)
{
    if (!Layer)
    {
        return nullptr;
    }
    return Layer->Serialize();
}

bool FLayerJsonSerializer::DeserializeLayer(UObject* Outer, TSubclassOf<UBaseLayer> LayerClass, const TSharedPtr<FJsonObject>& JsonObject, UBaseLayer*& OutLayer)
{
    if (!JsonObject.IsValid() || !LayerClass)
    {
        OutLayer = nullptr;
        return false;
    }

    OutLayer = NewObject<UBaseLayer>(Outer, LayerClass);
    if (!OutLayer)
    {
        return false;
    }

    return OutLayer->Deserialize(JsonObject);
}

TSharedPtr<FJsonObject> FLayerJsonSerializer::SerializeStack(const ULayerStack* Stack)
{
    if (!Stack)
    {
        return nullptr;
    }
    return Stack->SerializeStack();
}

bool FLayerJsonSerializer::DeserializeStack(UObject* Outer, ULayerStack*& OutStack, const TSharedPtr<FJsonObject>& JsonObject)
{
    if (!JsonObject.IsValid())
    {
        OutStack = nullptr;
        return false;
    }

    OutStack = NewObject<ULayerStack>(Outer);
    if (!OutStack)
    {
        return false;
    }

    return OutStack->DeserializeStack(JsonObject);
}