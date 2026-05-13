// LayerForgeEditorModule.cpp
#include "LayerForgeEditorModule.h"
#include "Layers/BaseLayer.h"
#include "Modules/ModuleManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogLayerForge, Log, All);

class FLayerForgeEditorModule : public ILayerForgeEditorModule
{
public:
    /** IModuleInterface implementation */
    virtual void StartupModule() override
    {
        UE_LOG(LogLayerForge, Log, Text("LayerForgeEditorModule: StartupModule"));
    }

    virtual void ShutdownModule() override
    {
        UE_LOG(LogLayerForge, Log, Text("LayerForgeEditorModule: ShutdownModule"));
    }
};

IMPLEMENT_MODULE(FLayerForgeEditorModule, LayerForgeEditor)