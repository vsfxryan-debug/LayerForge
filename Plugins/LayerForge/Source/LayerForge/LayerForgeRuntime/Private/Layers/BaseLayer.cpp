// BaseLayer.cpp
#include "BaseLayer.h"
#include "JsonObjectConverter.h"

UBaseLayer::UBaseLayer()
{
    LayerID = FGuid::NewGuid();
    LayerName = FText::FromString(TEXT("New Layer"));
    bEnabled = true;
    bSoloed = false;
    bLocked = false;
    CreationTimestamp = FDateTime::UtcNow();
}

FGuid UBaseLayer::GetLayerID() const
{
    return LayerID;
}

FText UBaseLayer::GetLayerName() const
{
    return LayerName;
}

void UBaseLayer::SetLayerName(const FText& NewName)
{
    LayerName = NewName;
}

bool UBaseLayer::IsEnabled() const
{
    return bEnabled;
}

void UBaseLayer::SetEnabled(bool bEnabled)
{
    this->bEnabled = bEnabled;
}

bool UBaseLayer::IsSoloed() const
{
    return bSoloed;
}

void UBaseLayer::SetSoloed(bool bSoloed)
{
    this->bSoloed = bSoloed;
}

bool UBaseLayer::IsLocked() const
{
    return bLocked;
}

void UBaseLayer::SetLocked(bool bLocked)
{
    this->bLocked = bLocked;
}

FDateTime UBaseLayer::GetCreationTimestamp() const
{
    return CreationTimestamp;
}

TSharedPtr<FJsonObject> UBaseLayer::Serialize() const
{
    TSharedPtr<FJsonObject> JsonObject = MakeShared<FJsonObject>();
    JsonObject->SetStringField(TEXT("LayerID"), LayerID.ToString(EGuidFormats::DigitsWithHyphensInBraces));
    JsonObject->SetStringField(TEXT("LayerName"), LayerName.ToString());
    JsonObject->SetBoolField(TEXT("Enabled"), bEnabled);
    JsonObject->SetBoolField(TEXT("Soloed"), bSoloed);
    JsonObject->SetBoolField(TEXT("Locked"), bLocked);
    JsonObject->SetStringField(TEXT("CreationTimestamp"), CreationTimestamp.ToString());
    return JsonObject;
}

bool UBaseLayer::Deserialize(const TSharedPtr<FJsonObject>& JsonObject)
{
    if (!JsonObject.IsValid())
    {
        return false;
    }

    FString GuidString;
    if (JsonObject->TryGetStringField(TEXT("LayerID"), GuidString))
    {
        LayerID = FGuid(GuidString);
    }

    FString NameString;
    if (JsonObject->TryGetStringField(TEXT("LayerName"), NameString))
    {
        LayerName = FText::FromString(NameString);
    }

    JsonObject->TryGetBoolField(TEXT("Enabled"), bEnabled);
    JsonObject->TryGetBoolField(TEXT("Soloed"), bSoloed);
    JsonObject->TryGetBoolField(TEXT("Locked"), bLocked);

    FString TimestampString;
    if (JsonObject->TryGetStringField(TEXT("CreationTimestamp"), TimestampString))
    {
        FDateTime ParseResult;
        if (FDateTime::Parse(TimestampString, ParseResult))
        {
            CreationTimestamp = ParseResult;
        }
    }

    return true;
}