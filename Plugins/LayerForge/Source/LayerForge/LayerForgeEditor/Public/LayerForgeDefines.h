// LayerForgeDefines.h - Module defines and export macros for LayerForgeEditor
#pragma once

#ifdef LAYERFORGEDITOR_EXPORTS
    #define LAYERFORGEDITOR_API __declspec(dllexport)
#else
    #define LAYERFORGEDITOR_API __declspec(dllimport)
#endif