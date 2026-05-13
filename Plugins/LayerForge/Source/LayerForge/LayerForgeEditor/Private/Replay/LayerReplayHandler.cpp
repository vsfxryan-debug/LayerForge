// LayerReplayHandler.cpp
#include "LayerReplayHandler.h"
#include "LayerForgeEditorSubsystem.h"
#include "Layers/BaseLayer.h"
#include "Layers/LayerStack.h"
#include "Engine/Engine.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"

ULayerReplayHandler::LayerReplayHandler()
{
}

bool ULayerReplayHandler::ReplayLayerStack(UObject* Asset, ULayerStack* Stack)
{
    if (!Asset || !Stack)
    {
        UE_LOG(LogLayerForge, Warning, TEXT("LayerReplayHandler: Invalid asset or layer stack"));
        return false;
    }

    // Evaluate the combined transform from the layer stack
    FTransform CombinedTransform = Stack->EvaluateStackTransform();
    
    // Apply the transform to the asset
    bool bSuccess = ApplyTransformToAsset(Asset, CombinedTransform);
    
    if (bSuccess)
    {
        UE_LOG(LogLayerForge, Log, TEXT("LayerReplayHandler: Successfully applied layer stack to asset %s"), *Asset->GetName());
    }
    else
    {
        UE_LOG(LogLayerForge, Error, TEXT("LayerReplayHandler: Failed to apply layer stack to asset %s"), *Asset->GetName());
    }
    
    return bSuccess;
}

void ULayerReplayHandler::OnAssetReimported(UObject* Asset)
{
    if (!Asset)
    {
        return;
    }

    // Get the LayerForge subsystem to retrieve the layer stack for this asset
    ULayerForgeEditorSubsystem* LayerForgeSubsystem = GEditor->GetEditorSubsystem<ULayerForgeEditorSubsystem>();
    if (!LayerForgeSubsystem)
    {
        UE_LOG(LogLayerForge, Warning, TEXT("LayerReplayHandler: Could not get LayerForgeEditorSubsystem"));
        return;
    }

    // Get the layer stack for this asset
    ULayerStack* Stack = LayerForgeSubsystem->GetOrCreateLayerStackForAsset(Asset);
    if (!Stack)
    {
        UE_LOG(LogLayerForge, Warning, TEXT("LayerReplayHandler: Could not get layer stack for asset %s"), *Asset->GetName());
        return;
    }

    // Replay the layer stack onto the asset
    ReplayLayerStack(Asset, Stack);
}

bool ULayerReplayHandler::ApplyTransformToAsset(UObject* Asset, const FTransform& Transform)
{
    // Handle different types of assets
    if (UStaticMesh* StaticMesh = Cast<UStaticMesh>(Asset))
    {
        // For static meshes, we need to modify the import settings or rebuild?
        // Actually, for runtime visualization, we might want to apply to instances
        // But for now, we'll log that we can't directly modify the static mesh asset
        UE_LOG(LogLayerForge, Warning, TEXT("LayerReplayHandler: Direct transform application to static mesh assets not implemented"));
        return false;
    }
    else if (USkeletalMesh* SkeletalMesh = Cast<USkeletalMesh>(Asset))
    {
        // Similar issue for skeletal meshes
        UE_LOG(LogLayerForge, Warning, TEXT("LayerReplayHandler: Direct transform application to skeletal mesh assets not implemented"));
        return false;
    }
    else if (AActor* Actor = Cast<AActor>(Asset))
    {
        // Apply transform to actor
        Actor->SetActorTransform(Transform);
        return true;
    }
    else if (USceneComponent* Component = Cast<USceneComponent>(Asset))
    {
        // Apply transform to component
        Component->SetWorldTransform(Transform);
        return true;
    }
    else
    {
        UE_LOG(LogLayerForge, Warning, TEXT("LayerReplayHandler: Unsupported asset type for transform application: %s"), *Asset->GetClass()->GetName());
        return false;
    }
}