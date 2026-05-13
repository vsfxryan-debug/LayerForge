// LayerGizmoHandler.cpp
#include "LayerGizmoHandler.h"
#include "LayerForgeEditorSubsystem.h"
#include "Layers/BaseLayer.h"
#include "Layers/TransformLayer.h"
#include "Layers/MirrorLayer.h"
#include "Engine/World.h"
#include "Engine/Engine.h"

ULayerGizmoHandler::ULayerGizmoHandler()
    : bIsActive(false)
    , CurrentOperationType(ETransformOperationType::Translate)
    , CurrentAxis(ETransformAxis::XYZ)
    , CurrentValue(0.0f)
{
}

void ULayerGizmoHandler::Initialize(TWeakObjectPtr<ULayerForgeEditorSubsystem> EditorSubsystem)
{
    EditorSubsystemPtr = EditorSubsystem;
}

void ULayerGizmoHandler::StartGizmo(ETransformOperationType OperationType, ETransformAxis Axis)
{
    if (EditorSubsystemPtr.IsValid())
    {
        bIsActive = true;
        CurrentOperationType = OperationType;
        CurrentAxis = Axis;
        CurrentValue = 0.0f;
        
        // Store initial state if needed
        // In a real implementation, we would get the current selection and store initial positions
        
        UE_LOG(LogLayerForge, Log, TEXT("LayerGizmoHandler: Started gizmo for operation %d on axis %d"), (uint8)OperationType, (uint8)Axis);
    }
}

void ULayerGizmoHandler::UpdateGizmo(float Value)
{
    if (bIsActive)
    {
        CurrentValue = Value;
        // In a real implementation, we would update the gizmo preview here
    }
}

void ULayerGizmoHandler::FinishGizmo(bool bCancelled)
{
    if (!bIsActive || !EditorSubsystemPtr.IsValid())
    {
        return;
    }
    
    if (!bCancelled)
    {
        // Create a new layer based on the gizmo interaction
        UObject* TargetAsset = nullptr;
        
        // TODO: Get the currently selected asset from the editor
        // For now, we'll just log that we can't create without a target
        
        if (TargetAsset)
        {
            ULayerStack* Stack = EditorSubsystemPtr->GetOrCreateLayerStackForAsset(TargetAsset);
            if (Stack)
            {
                UBaseLayer* NewLayer = nullptr;
                
                // Determine which type of layer to create based on operation type
                if (CurrentOperationType == ETransformOperationType::Translate || 
                    CurrentOperationType == ETransformOperationType::Rotate || 
                    CurrentOperationType == ETransformOperationType::Scale)
                {
                    // Create a transform layer
                    UTransformLayer* TransformLayer = NewObject<UTransformLayer>();
                    if (TransformLayer)
                    {
                        TransformLayer->OperationType = CurrentOperationType;
                        TransformLayer->Axis = CurrentAxis;
                        TransformLayer->Value = CurrentValue;
                        NewLayer = TransformLayer;
                    }
                }
                else
                {
                    // For mirror operations, we would create a UMirrorLayer
                    // But since we're focusing on Phase 1, we'll stick to transform layers for now
                    UE_LOG(LogLayerForge, Warning, TEXT("LayerGizmoHandler: Mirror operations not fully implemented in Phase 1"));
                }
                
                if (NewLayer)
                {
                    // Give the layer a default name
                    FString LayerName = FString::Printf(TEXT("%s %d"), 
                        *UEnum::GetValueAsString(CurrentOperationType), 
                        Stack->GetNumLayers() + 1);
                    NewLayer->SetLayerName(FText::FromString(LayerName));
                    
                    // Add the layer to the stack
                    if (Stack->AddLayer(NewLayer->GetClass()))
                    {
                        // Notify that the layer stack has been modified
                        EditorSubsystemPtr->HandleLayerStackModified(Stack, ELayerModificationType::LayerAdded);
                        
                        UE_LOG(LogLayerForge, Log, TEXT("LayerGizmoHandler: Created layer %s"), *LayerName);
                    }
                    else
                    {
                        UE_LOG(LogLayerForge, Error, TEXT("LayerGizmoHandler: Failed to add layer to stack"));
                        NewLayer->ConditionalBeginDestroy();
                    }
                }
            }
        }
        else
        {
            UE_LOG(LogLayerForge, Warning, TEXT("LayerGizmoHandler: Cannot create layer - no target asset selected"));
        }
    }
    else
    {
        UE_LOG(LogLayerForge, Log, TEXT("LayerGizmoHandler: Gizmo operation cancelled"));
    }
    
    // Reset gizmo state
    bIsActive = false;
}

bool ULayerGizmoHandler::IsGizmoActive() const
{
    return bIsActive;
}