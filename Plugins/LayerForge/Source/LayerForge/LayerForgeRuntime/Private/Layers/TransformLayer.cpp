// TransformLayer.cpp
#include "TransformLayer.h"
#include "Serialization/LayerJsonSerializer.h"

UTransformLayer::UTransformLayer()
{
    // Set default values
    OperationType = ETransformOperationType::Translate;
    Axis = ETransformAxis::XYZ;
    Value = 0.0f;
    ScaleValue = FVector::OneVector;
}

FTransform UTransformLayer::EvaluateTransform() const
{
    FTransform Transform = FTransform::Identity;

    if (!IsEnabled())
    {
        return Transform;
    }

    switch (OperationType)
    {
        case ETransformOperationType::Translate:
        {
            FVector Translation = FVector::ZeroVector;
            switch (Axis)
            {
                case ETransformAxis::X: Translation.X = Value; break;
                case ETransformAxis::Y: Translation.Y = Value; break;
                case ETransformAxis::Z: Translation.Z = Value; break;
                case ETransformAxis::XYZ: 
                    Translation.X = Value;
                    Translation.Y = Value;
                    Translation.Z = Value;
                    break;
            }
            Transform.SetTranslation(Translation);
            break;
        }
        case ETransformOperationType::Rotate:
        {
            FRotator Rotation = FRotator::ZeroRotator;
            switch (Axis)
            {
                case ETransformAxis::X: Rotation.Pitch = Value; break;
                case ETransformAxis::Y: Rotation.Yaw = Value; break;
                case ETransformAxis::Z: Rotation.Roll = Value; break;
                case ETransformAxis::XYZ: 
                    Rotation.Pitch = Value;
                    Rotation.Yaw = Value;
                    Rotation.Roll = Value;
                    break;
            }
            Transform.SetRotation(Rotation.Quaternion());
            break;
        }
        case ETransformOperationType::Scale:
        {
            FVector Scale = FVector::OneVector;
            switch (Axis)
            {
                case ETransformAxis::X: Scale.X = Value; break;
                case ETransformAxis::Y: Scale.Y = Value; break;
                case ETransformAxis::Z: Scale.Z = Value; break;
                case ETransformAxis::XYZ: 
                    Scale = ScaleValue; // Use the ScaleValue vector for XYZ
                    break;
            }
            Transform.SetScale3D(Scale);
            break;
        }
    }

    return Transform;
}

TSharedPtr<FJsonObject> UTransformLayer::Serialize() const
{
    // Start with base layer serialization
    TSharedPtr<FJsonObject> JsonObject = UBaseLayer::Serialize();

    if (!JsonObject.IsValid())
    {
        JsonObject = MakeShared<FJsonObject>();
    }

    // Add transform-specific properties
    JsonObject->SetNumberField(TEXT("OperationType"), (uint8)OperationType);
    JsonObject->SetNumberField(TEXT("Axis"), (uint8)Axis);
    JsonObject->SetNumberField(TEXT("Value"), Value);
    
    // Serialize ScaleValue
    TSharedPtr<FJsonObject> ScaleJson = MakeShared<FJsonObject>();
    ScaleJson->SetNumberField(TEXT("X"), ScaleValue.X);
    ScaleJson->SetNumberField(TEXT("Y"), ScaleValue.Y);
    ScaleJson->SetNumberField(TEXT("Z"), ScaleValue.Z);
    JsonObject->SetObjectField(TEXT("ScaleValue"), ScaleJson);

    return JsonObject;
}

bool UTransformLayer::Deserialize(const TSharedPtr<FJsonObject>& JsonObject)
{
    // Start with base layer deserialization
    if (!UBaseLayer::Deserialize(JsonObject))
    {
        return false;
    }

    // Deserialize transform-specific properties
    if (JsonObject.IsValid())
    {
        uint8 OperationTypeValue = JsonObject->GetNumberField(TEXT("OperationType"));
        OperationType = static_cast<ETransformOperationType>(OperationTypeValue);
        
        uint8 AxisValue = JsonObject->GetNumberField(TEXT("Axis"));
        Axis = static_cast<ETransformAxis>(AxisValue);
        
        Value = JsonObject->GetNumberField(TEXT("Value"));
        
        // Deserialize ScaleValue
        if (JsonObject->HasField(TEXT("ScaleValue")))
        {
            TSharedPtr<FJsonObject> ScaleJson = JsonObject->GetObjectField(TEXT("ScaleValue"));
            if (ScaleJson.IsValid())
            {
                ScaleValue.X = ScaleJson->GetNumberField(TEXT("X"));
                ScaleValue.Y = ScaleJson->GetNumberField(TEXT("Y"));
                ScaleValue.Z = ScaleJson->GetNumberField(TEXT("Z"));
            }
        }
    }

    return true;
}