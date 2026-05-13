// TransactionUtilities.h - Helper functions for undo/redo integration
#pragma once

#include "CoreMinimal.h"

/**
 * Utility functions for integrating with Unreal Engine's transaction system
 */
namespace LayerForgeTransactionUtils
{
    /**
     * Executes a lambda within an editor transaction
     * @param ContextObject Object to associate with the transaction (can be nullptr)
     * @param TransactionDescription Description of the transaction for the undo history
     * @param Lambda Lambda to execute within the transaction
     */
    template<typename LambdaType>
    static void BeginLayerTransaction(UObject* ContextObject, const FText& TransactionDescription, LambdaType&& Lambda)
    {
        if (GEditor && GEditor->IsTransactionEnabled())
        {
            GEditor->BeginTransaction(TransactionDescription);
            Lambda();
            GEditor->EndTransaction();
        }
        else
        {
            // If there's no editor or transactions are disabled, just execute the lambda
            Lambda();
        }
    }
}