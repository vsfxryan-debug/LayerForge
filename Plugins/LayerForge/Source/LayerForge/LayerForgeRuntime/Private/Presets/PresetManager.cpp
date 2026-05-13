// PresetManager.cpp
#include "PresetManager.h"
#include "Serialization/LayerJsonSerializer.h"
#include "Misc/Paths.h"
#include "HAL/PlatformFilemanager.h"
#include "JsonObjectConverter.h"

ULayerForgePreset::ULayerForgePreset()
{
    PresetName = FText::FromString(TEXT("New Preset"));
    PresetDescription = FText::GetEmpty();
    LayerStack = NewObject<ULayerStack>();
}

TSharedPtr<FJsonObject> ULayerForgePreset::Serialize() const
{
    TSharedPtr<FJsonObject> JsonObject = MakeShared<FJsonObject>();
    
    JsonObject->SetStringField(TEXT("PresetName"), PresetName.ToString());
    JsonObject->SetStringField(TEXT("PresetDescription"), PresetDescription.ToString());
    
    if (LayerStack.IsValid())
    {
        TSharedPtr<FJsonObject> StackJson = FLayerJsonSerializer::SerializeStack(LayerStack.Get());
        if (StackJson.IsValid())
        {
            JsonObject->SetObjectField(TEXT("LayerStack"), StackJson);
        }
    }
    
    return JsonObject;
}

bool ULayerForgePreset::Deserialize(const TSharedPtr<FJsonObject>& JsonObject)
{
    if (!JsonObject.IsValid())
    {
        return false;
    }
    
    FString NameString;
    if (JsonObject->TryGetStringField(TEXT("PresetName"), NameString))
    {
        PresetName = FText::FromString(NameString);
    }
    
    FString DescriptionString;
    if (JsonObject->TryGetStringField(TEXT("PresetDescription"), DescriptionString))
    {
        PresetDescription = FText::FromString(DescriptionString);
    }
    
    if (JsonObject->HasField(TEXT("LayerStack")))
    {
        TSharedPtr<FJsonObject> StackJson = JsonObject->GetObjectField(TEXT("LayerStack"));
        if (StackJson.IsValid())
        {
            if (!LayerStack.IsValid())
            {
                LayerStack = NewObject<ULayerStack>();
            }
            
            if (!FLayerJsonSerializer::DeserializeStack(GetTransientPackage(), LayerStack.Get(), StackJson))
            {
                return false;
            }
        }
    }
    
    return true;
}

UPresetManager::UPresetManager()
{
}

void UPresetManager::Initialize()
{
    LoadPresets();
}

TArray<TObjectPtr<ULayerForgePreset>> UPresetManager::GetAllPresets() const
{
    return Presets;
}

ULayerForgePreset* UPresetManager::GetPresetByName(const FString& Name) const
{
    for (const TObjectPtr<ULayerForgePreset>& Preset : Presets)
    {
        if (Preset.IsValid() && Preset->PresetName.EqualTo(FText::FromString(Name)))
        {
            return Preset.Get();
        }
    }
    return nullptr;
}

bool UPresetManager::AddPreset(ULayerForgePreset* Preset)
{
    if (!Preset || !Preset->IsValidLowLevel())
    {
        return false;
    }
    
    // Check if a preset with the same name already exists
    if (GetPresetByName(Preset->PresetName.ToString()))
    {
        return false; // Preset with this name already exists
    }
    
    Presets.Add(Preset);
    return true;
}

bool UPresetManager::UpdatePreset(const FString& Name, ULayerForgePreset* Preset)
{
    if (!Preset || !Preset->IsValidLowLevel())
    {
        return false;
    }
    
    // Find the existing preset
    for (int32 i = 0; i < Presets.Num(); ++i)
    {
        if (Presets[i].IsValid() && Presets[i]->PresetName.EqualTo(FText::FromString(Name)))
        {
            // Replace the preset
            Presets[i] = Preset;
            return true;
        }
    }
    
    return false; // Preset not found
}

bool UPresetManager::DeletePreset(const FString& Name)
{
    for (int32 i = 0; i < Presets.Num(); ++i)
    {
        if (Presets[i].IsValid() && Presets[i]->PresetName.EqualTo(FText::FromString(Name)))
        {
            Presets.RemoveAt(i);
            return true;
        }
    }
    return false; // Preset not found
}

bool UPresetManager::SavePresets() const
{
    TSharedPtr<FJsonObject> RootObject = MakeShared<FJsonObject>();
    TArray<TSharedPtr<FJsonObject>> PresetsArray;
    
    for (const TObjectPtr<ULayerForgePreset>& Preset : Presets)
    {
        if (Preset.IsValid())
        {
            TSharedPtr<FJsonObject> PresetJson = Preset->Serialize();
            if (PresetJson.IsValid())
            {
                PresetsArray.Add(PresetJson);
            }
        }
    }
    
    RootObject->SetArrayField(TEXT("Presets"), PresetsArray);
    
    FString JsonString;
    TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&JsonString);
    FJsonSerializer::Serialize(RootObject.ToSharedRef(), Writer);
    
    FString FilePath = GetPresetsFilePath();
    return FFileHelper::SaveStringToFile(JsonString, *FilePath);
}

bool UPresetManager::LoadPresets()
{
    FString FilePath = GetPresetsFilePath();
    
    // Check if the presets file exists
    if (!FPaths::FileExists(FilePath))
    {
        // No presets file yet, that's okay
        return true;
    }
    
    // Load the JSON file
    FString JsonString;
    if (!FFileHelper::LoadFileToString(JsonString, *FilePath))
    {
        UE_LOG(LogLayerForge, Error, TEXT("PresetManager: Failed to load presets file %s"), *FilePath);
        return false;
    }
    
    // Parse JSON
    TSharedPtr<FJsonObject> JsonObject;
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
    if (!FJsonSerializer::Deserialize(Reader, JsonObject) || !JsonObject.IsValid())
    {
        UE_LOG(LogLayerForge, Error, TEXT("PresetManager: Failed to parse presets JSON from %s"), *FilePath);
        return false;
    }
    
    // Deserialize presets array
    TArray<TSharedPtr<FJsonObject>> PresetsArray;
    if (!JsonObject->TryGetArrayField(TEXT("Presets"), PresetsArray))
    {
        UE_LOG(LogLayerForge, Error, TEXT("PresetManager: Failed to find Presets array in JSON"));
        return false;
    }
    
    // Clear existing presets
    Presets.Empty();
    
    // Deserialize each preset
    for (TSharedPtr<FJsonObject> PresetJson : PresetsArray)
    {
        if (!PresetJson.IsValid())
        {
            continue;
        }
        
        ULayerForgePreset* NewPreset = NewObject<ULayerForgePreset>();
        if (NewPreset && NewPreset->Deserialize(PresetJson))
        {
            Presets.Add(NewPreset);
        }
    }
    
    return true;
}

FString UPresetManager::GetPresetsFilePath() const
{
    // Store presets in the project's Saved directory
    FString SavedDir = FPaths::ProjectSavedDir();
    return FPaths::Combine(*SavedDir, TEXT("LayerForgePresets.json"));
}

ULayerForgePreset* UPresetManager::CreatePresetFromAsset(UObject* Asset, const FString& PresetName, const FString& PresetDescription)
{
    if (!Asset)
    {
        return nullptr;
    }
    
    // Get the LayerForge subsystem to retrieve the layer stack for this asset
    ULayerForgeEditorSubsystem* LayerForgeSubsystem = GEditor->GetEditorSubsystem<ULayerForgeEditorSubsystem>();
    if (!LayerForgeSubsystem)
    {
        UE_LOG(LogLayerForge, Warning, TEXT("PresetManager: Could not get LayerForgeEditorSubsystem"));
        return nullptr;
    }
    
    // Get the layer stack for this asset
    ULayerStack* Stack = LayerForgeSubsystem->GetOrCreateLayerStackForAsset(Asset);
    if (!Stack)
    {
        UE_LOG(LogLayerForge, Warning, TEXT("PresetManager: Could not get layer stack for asset %s"), *Asset->GetName());
        return nullptr;
    }
    
    // Create a new preset
    ULayerForgePreset* NewPreset = NewObject<ULayerForgePreset>();
    if (!NewPreset)
    {
        return nullptr;
    }
    
    // Set preset properties
    NewPreset->PresetName = FText::FromString(PresetName);
    if (!PresetDescription.IsEmpty())
    {
        NewPreset->PresetDescription = FText::FromString(PresetDescription);
    }
    
    // Clone the layer stack
    if (ULayerStack* ClonedStack = NewObject<ULayerStack>())
    {
        // Serialize the original stack
        TSharedPtr<FJsonObject> StackJson = FLayerJsonSerializer::SerializeStack(Stack);
        if (StackJson.IsValid())
        {
            // Deserialize into the new stack
            FLayerJsonSerializer::DeserializeStack(GetTransientPackage(), ClonedStack, StackJson);
            NewPreset->LayerStack = ClonedStack;
        }
    }
    
    // Add the preset to our collection
    if (!AddPreset(NewPreset))
    {
        // Failed to add (likely duplicate name)
        NewPreset->ConditionalBeginDestroy();
        return nullptr;
    }
    
    return NewPreset;
}

bool UPresetManager::ApplyPresetToAsset(UObject* Asset, ULayerForgePreset* Preset)
{
    if (!Asset || !Preset)
    {
        return false;
    }
    
    // Get the LayerForge subsystem
    ULayerForgeEditorSubsystem* LayerForgeSubsystem = GEditor->GetEditorSubsystem<ULayerForgeEditorSubsystem>();
    if (!LayerForgeSubsystem)
    {
        UE_LOG(LogLayerForge, Warning, TEXT("PresetManager: Could not get LayerForgeEditorSubsystem"));
        return false;
    }
    
    // Remove the existing layer stack for this asset
    LayerForgeSubsystem->RemoveLayerStackForAsset(Asset);
    
    // Clone the preset's layer stack
    if (Preset->LayerStack.IsValid())
    {
        // Serialize the preset's stack
        TSharedPtr<FJsonObject> StackJson = FLayerJsonSerializer::SerializeStack(Preset->LayerStack.Get());
        if (StackJson.IsValid())
        {
            // Create a new layer stack and deserialize the preset's stack into it
            ULayerStack* NewStack = NewObject<ULayerStack>();
            if (NewStack && FLayerJsonSerializer::DeserializeStack(GetTransientPackage(), NewStack, StackJson))
            {
                // Add the new stack to the asset
                LayerForgeSubsystem->AssetLayerStackMap.Add(Asset, NewStack);
                
                // Notify that the layer stack has been modified
                LayerForgeSubsystem->HandleLayerStackModified(NewStack, ELayerModificationType::StackLoaded);
                
                return true;
            }
        }
    }
    
    return false;
}