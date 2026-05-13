// MirrorLayer.cpp
#include "MirrorLayer.h"
#include "Serialization/LayerJsonSerializer.h"

UMirrorLayer::UMirrorLayer()
{
    // Set default values
    MirrorPlane = EMirrorPlane::XY;
    PlaneNormal = FVector::UpVector; // Default to Z axis for custom plane
    PlanePosition = FVector::ZeroVector;
}

FTransform UMirrorLayer::EvaluateTransform() const
{
    FTransform Transform = FTransform::Identity;

    if (!IsEnabled())
    {
        return Transform;
    }

    FVector Normal = PlaneNormal;
    FVector Position = PlanePosition;

    // If using a predefined plane, set the normal accordingly
    switch (MirrorPlane)
    {
        case EMirrorPlane::XY:
            Normal = FVector::ForwardVector; // Actually, XY plane normal is Z
            // Correction: XY plane normal is (0,0,1)
            Normal = FVector(0.0f, 0.0f, 1.0f);
            break;
        case EMirrorPlane::XZ:
            Normal = FVector::RightVector; // XZ plane normal is Y
            // Correction: XZ plane normal is (0,1,0)
            Normal = FVector(0.0f, 1.0f, 0.0f);
            break;
        case EMirrorPlane::YZ:
            Normal = FVector::UpVector; // YZ plane normal is X
            // Correction: YZ plane normal is (1,0,0)
            Normal = FVector(1.0f, 0.0f, 0.0f);
            break;
        case EMirrorPlane::Custom:
            // Use the custom normal and position
            break;
    }

    // Ensure the normal is normalized
    Normal.Normalize();

    // Create a reflection transform across the plane defined by Normal and Position
    // The reflection transform can be built by:
    // 1. Translate by -Position
    // 2. Reflect across the plane (which has normal now)
    // 3. Translate back by Position

    FTransform ReflectionTransform = FTransform::Identity;
    FVector TranslationToOrigin = -Position;
    ReflectionTransform.AddToTranslation(TranslationToOrigin);

    // Build the reflection matrix
    // The reflection across a plane with normal N and passing through origin is:
    // R = I - 2 * N * N^T
    // We'll build a 4x4 matrix and then convert to FTransform

    // Start with identity
    FMatrix ReflectionMatrix = FMatrix::Identity;

    // Subtract 2 * N * N^T
    for (int32 i = 0; i < 3; ++i)
    {
        for (int32 j = 0; j < 3; ++j)
        {
            ReflectionMatrix.M[i][j] -= 2.0f * Normal[i] * Normal[j];
        }
    }

    // Apply the reflection
    ReflectionTransform = ReflectionTransform.Concatenate(FTransform(ReflectionMatrix));

    // Translate back
    FVector TranslationBack = Position;
    ReflectionTransform.AddToTranslation(TranslationBack);

    // The final transform is the reflection transform
    Transform = ReflectionTransform;

    return Transform;
}

TSharedPtr<FJsonObject> UMirrorLayer::Serialize() const
{
    // Start with base layer serialization
    TSharedPtr<FJsonObject> JsonObject = UBaseLayer::Serialize();

    if (!JsonObject.IsValid())
    {
        JsonObject = MakeShared<FJsonObject>();
    }

    // Add mirror-specific properties
    JsonObject->SetNumberField(TEXT("MirrorPlane"), (uint8)MirrorPlane);
    
    // Serialize PlaneNormal
    TSharedPtr<FJsonObject> NormalJson = MakeShared<FJsonObject>();
    NormalJson->SetNumberField(TEXT("X"), PlaneNormal.X);
    NormalJson->SetNumberField(TEXT("Y"), PlaneNormal.Y);
    NormalJson->SetNumberField(TEXT("Z"), PlaneNormal.Z);
    JsonObject->SetObjectField(TEXT("PlaneNormal"), NormalJson);
    
    // Serialize PlanePosition
    TSharedPtr<FJsonObject> PositionJson = MakeShared<FJsonObject>();
    PositionJson->SetNumberField(TEXT("X"), PlanePosition.X);
    PositionJson->SetNumberField(TEXT("Y"), PlanePosition.Y);
    PositionJson->SetNumberField(TEXT("Z"), PlanePosition.Z);
    JsonObject->SetObjectField(TEXT("PlanePosition"), PositionJson);

    return JsonObject;
}

bool UMirrorLayer::Deserialize(const TSharedPtr<FJsonObject>& JsonObject)
{
    // Start with base layer deserialization
    if (!UBaseLayer::Deserialize(JsonObject))
    {
        return false;
    }

    // Deserialize mirror-specific properties
    if (JsonObject.IsValid())
    {
        uint8 MirrorPlaneValue = JsonObject->GetNumberField(TEXT("MirrorPlane"));
        MirrorPlane = static_cast<EMirrorPlane>(MirrorPlaneValue);
        
        // Deserialize PlaneNormal
        if (JsonObject->HasField(TEXT("PlaneNormal")))
        {
            TSharedPtr<FJsonObject> NormalJson = JsonObject->GetObjectField(TEXT("PlaneNormal"));
            if (NormalJson.IsValid())
            {
                PlaneNormal.X = NormalJson->GetNumberField(TEXT("X"));
                PlaneNormal.Y = NormalJson->GetNumberField(TEXT("Y"));
                PlaneNormal.Z = NormalJson->GetNumberField(TEXT("Z"));
            }
        }
        
        // Deserialize PlanePosition
        if (JsonObject->HasField(TEXT("PlanePosition")))
        {
            TSharedPtr<FJsonObject> PositionJson = JsonObject->GetObjectField(TEXT("PlanePosition"));
            if (PositionJson.IsValid())
            {
                PlanePosition.X = PositionJson->GetNumberField(TEXT("X"));
                PlanePosition.Y = PositionJson->GetNumberField(TEXT("Y"));
                PlanePosition.Z = PositionJson->GetNumberField(TEXT("Z"));
            }
        }
    }

    return true;
}