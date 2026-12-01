// CDisplayEngine::WorldUpdate() -- count down the initial-fade readiness (stopping the progress display and clearing its two strings when it reaches zero), keep the about-to-run state while it is pending, and publish the engine's primitive draw-distance factor minus one
// Leaf: ?WorldUpdate@CDisplayEngine@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00434F60, length 104 bytes.
// Callees: NProgressDisplay::StopProgress(bool, bool) @ 0x009E9F20 (`__fastcall`, cl/dl), CWideString::operator=(const wchar_t*) @ 0x0099B800 (on the
// global strings @ 0x013B89D8 / 0x013B89DC, with the empty literal @ 0x0122D70C), CDisplayEngine::SetAboutToRun() @ 0x00434CD0,
// CIEngine::GetPrimitiveDrawDistanceFactor (slot 19, `call [eax+4Ch]`). Globals: the float @ 0x013B8774; 1.0f @ 0x0122DED8.
// Layout: engine/CDisplayEngine.h (PDB, fits the bytes): Engine3D +0x2c, InitialFadeReadynessCount +0xe8.
// Shape: `--count == 0` inside the `> 0` test (the decremented value stored then tested), the count re-read for the second test;
// the engine pointer is loaded and null-tested after esi is restored, the float result minus 1.0f stored to the global.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013B89D8 GResetProgressTipText (global; initializer 0x0121A3E0), was g_progressTitle.
//   0x013B89DC GResetProgressTipTitleText (global; initializer 0x0121A400), was g_progressText.
// Header port (NF571, 2026-12-01; one-binder closure, NF524 port_onto_header / R522-7): the stand-in CDisplayEngine_Methods replaced by
//   the shared engine/CDisplayEngine.h: the Ego_r.pdb / FableWin.pdb declaration ?WorldUpdate@CDisplayEngine@@QAEXXZ under
//   FABLE_RETAIL_CDISPLAYENGINE_EVENTPACKAGES (the table binds it to this address, witness 0x0041726D) and ?SetAboutToRun@CDisplayEngine@@QAEXXZ
//   (0x00434CD0, the target's self) under FABLE_RETAIL_CDISPLAYENGINE_DORENDER_BODY (the opt-in of the landed 0x00435530, with
//   FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT / FABLE_RETAIL_C2DBOXF as the sibling 0x004349D0). Was ?WorldUpdate@CDisplayEngine_Methods@@QAEXXZ
//   calling ?SetAboutToRun@CDisplayEngine_Methods@@QAEXXZ.
#define FABLE_RETAIL_CDISPLAYENGINE_EVENTPACKAGES
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT
#define FABLE_RETAIL_CDISPLAYENGINE_DORENDER_BODY
#include "engine/CDisplayEngine.h"

class CIEngine { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual float GetPrimitiveDrawDistanceFactor();   // slot 19 (+0x4c)
};

class CWideString { public:
    unsigned short* m_pData;
    const CWideString& operator=(const unsigned short* text);   // 0x0099B800
};

namespace NProgressDisplay { void __fastcall StopProgress(bool stopNow, bool keepScreen); }   // 0x009E9F20

extern CWideString GResetProgressTipText;                // 0x013B89D8
extern CWideString GResetProgressTipTitleText;                 // 0x013B89DC
extern float g_primitiveDrawDistanceScale;         // 0x013B8774

void CDisplayEngine::WorldUpdate()
{
    if (InitialFadeReadynessCount > 0) {
        if (--InitialFadeReadynessCount == 0) {
            NProgressDisplay::StopProgress(true, false);
            GResetProgressTipText = (const unsigned short*)L"";
            GResetProgressTipTitleText = (const unsigned short*)L"";
        }
    }
    if (InitialFadeReadynessCount > 0)
        SetAboutToRun();
    if (Engine3D != 0)
        g_primitiveDrawDistanceScale = Engine3D->GetPrimitiveDrawDistanceFactor() - 1.0f;
}