#ifndef FABLE_ENGINE_CDISPLAYENGINEINIT_H
#define FABLE_ENGINE_CDISPLAYENGINEINIT_H
// CDisplayEngineInit: the parameters of the CDisplayEngine constructor. Members, order and access from the class records of Ego_r.pdb and FableWin.pdb; 0x24 bytes.
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT
#endif
#include "engine/CPixelFormat.h"
class CMainGameComponent;
class CGameDefinitionManager;
class CPlayerManager;
class CWorld;
class CGraphicDataBank;
class CMeshDataBank;
class CDisplayEngineInit {
public:
    CDisplayEngineInit();                                                // 0x00419270
    const CMainGameComponent*     Component;                             // +0x00
    const CGameDefinitionManager* DefinitionManager;                     // +0x04
    const CPlayerManager*         PlayerManager;                         // +0x08
    const CWorld*                 World;                                 // +0x0c
    const CGraphicDataBank*       MainGraphicBank;                       // +0x10
    unsigned long                 Width;                                 // +0x14
    unsigned long                 Height;                                // +0x18
    CPixelFormat                  PixelFormat;                           // +0x1c
    CMeshDataBank*                MeshBank;                              // +0x20
};
FABLE_STATIC_ASSERT(sizeof(CDisplayEngineInit) == 0x24);
#endif // FABLE_ENGINE_CDISPLAYENGINEINIT_H
