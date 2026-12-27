// CEngine::SetSeaBodyToRender(CCharString name) -- hand the name (by value) to the sea-body manager's inline SetName, which copies it into its name member at +0x27c
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B23F00, length 57 bytes.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (the inlined SetName's by-value parameter, built in the 4-byte local), CCharString::operator=
// @ 0x0099EFB0 (on the member @ 0x01436E54 + 0x27c), ~CCharString @ 0x0099EAE0 twice: the inlined parameter's copy, then the by-value argument (callee-destroyed,
// `lea ecx,[esp+8]`). A non-static member whose `this` is unused with one by-value argument (`ret 4`).
class CCharString { public:
    void* m_pStringData;
    CCharString(const CCharString& other);         // 0x0099EC30
    ~CCharString();                                // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
};

class CEngineWaterRenderer { public:
    unsigned char _pad[0x27c];
    CCharString   SeaBodyToRender;                 // +0x27c
    void SetSeaBodyToRender(CCharString name) { SeaBodyToRender = name; }   // inlined: the by-value parameter becomes the local copy
};
namespace NEngineInternal { extern CEngineWaterRenderer* GPWaterRenderer; }   // 0x01436E54

// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CIEngine (its engine header under the landed
// define block below, copied from the landed includer 00/b2/CIEngine_UpdateDebugOverlay_00b23620.cpp). CEngine stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CIENGINE
#include "engine/CIEngine.h"

class CEngine : public CIEngine  { public:
    void SetSeaBodyToRender(CCharString name);   // a member (`ret 4` pops the by-value argument), `this` unused
};

void CEngine::SetSeaBodyToRender(CCharString name)
{
    NEngineInternal::GPWaterRenderer->SetSeaBodyToRender(name);
}
