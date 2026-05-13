// LayerReplayHandler.h - Handles replaying layer stacks onto assets
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "LayerReplayHandler.generated.h"

class ULayerStack;
class UObject;

/**
 * Handler for evaluating and applying layer stack transforms to assets
 */
UCLASS()
class LAYERFORGEDITOR_API ULayerReplayHandler : public UObject
{
    GENERATED_BODY()

public:
    ULayerReplayHandler();

    /**
     * Applies the given layer stack to the specified asset
     * @param Asset The asset to apply the layer stack to
     * @param Stack The layer stack to apply
     * @return True if successful, false otherwise
     */
    bool ReplayLayerStack(UObject* Asset, ULayerStack* Stack);

    /**
     * Called when an asset has been reimported/reloaded
     * @param Asset The asset that was reimported
     */
    void OnAssetReimported(UObject* Asset);
};
