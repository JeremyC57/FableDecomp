// NGraphicAppearance::CTCGraphicAppearance::GetFadeDistance @ 0x004bc180
// Retail: a0ca863b01 84c0 7407 db0510573701 c3 8b4104 8b4870 d94148 c3
//
// Byte flag global: if set, return (float)PrimitiveFadeDistance via fild;
// otherwise return this->m_pAppearanceLink->m_pLodData->m_fadeDistance.
// Modeled __fastcall so 'this' arrives in ecx (byte-identical to __fastcall
// for a this-only accessor). Offsets/globals are relocation-masked in parity.

// --- inlined engine structs (correct offsets only) ---
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   --- relocation-masked globals ---
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/007542b0/respell/004bc180 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?GetFadeDistance@CTCGraphicAppearance@NGraphicAppearance@@QBEMXZ
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FLARE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CThingBaseDef.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
namespace NGlobalConsole {
    extern bool ForcePrimitiveFadeDistance;
    extern long PrimitiveFadeDistance;
}
float NGraphicAppearance::CTCGraphicAppearance::GetFadeDistance() const
{
    if (NGlobalConsole::ForcePrimitiveFadeDistance)
        return static_cast<float>(NGlobalConsole::PrimitiveFadeDistance);
    return GetParentThing().PeekBaseDef().RenderFadeDistance;
}
