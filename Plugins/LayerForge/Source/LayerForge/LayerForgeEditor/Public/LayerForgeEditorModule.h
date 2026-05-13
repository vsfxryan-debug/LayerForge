// LayerForgeEditorModule.h
#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

/**
 * The public interface to this module
 */
class LAYERFORGEDITOR_API ILayerForgeEditorModule : public IModuleInterface
{
public:
    /** Static inline accessor for module singleton */
    static inline ILayerForgeEditorModule& Get()
    {
        return FModuleManager::LoadModuleChecked<ILayerForgeEditorModule>("LayerForgeEditor");
    }

    /** Checks if the module is loaded and ready */
    static inline bool IsAvailable()
    {
        return FModuleManager::Get().IsModuleLoaded("LayerForgeEditor");
    }
};