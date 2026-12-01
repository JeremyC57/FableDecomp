// CGameScriptInterface::GetRegionName() const -- the loaded region's name, or the empty string when no region is loaded
// Leaf: ?GetRegionName@CGameScriptInterface@@UBEABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0088E340. World (+0x04), the virtual ?PeekWorldMap@CWorld@@UBEABVCWorldMap@@XZ (slot 13, +0x34),
//   ?GetLoadedRegion@CWorldMap@@QBEJXZ (0x004FB150); when it is positive, PeekWorldMap again, the const
//   ?GetRegion@CWorldMap@@QBEABVCRegion@@J@Z (0x004FC180) and the inline CRegion::GetName (Name, +0x18); else CCharString::NullString
//   (0x013BD804; Ego_d.pdb PUB32 ?NullString@CCharString@@2V1@A, was a typed-in address until wfb1).
// wfh4 (F-WB1-WORLDMAP, 2026-12-01): ported onto engine/CWorld.h / engine/CWorldMap.h / engine/CRegion.h; no row-local class.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_NULLSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CWorld.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"

const CCharString& CGameScriptInterface::GetRegionName() const
{
    long region = World->PeekWorldMap().GetLoadedRegion();
    if (region > 0)
        return World->PeekWorldMap().GetRegion(region).GetName();
    return CCharString::NullString;
}
