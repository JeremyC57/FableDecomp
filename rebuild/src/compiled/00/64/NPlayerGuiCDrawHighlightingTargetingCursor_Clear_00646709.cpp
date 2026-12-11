// Name fix (agentNF23): the temporary's destructor binds the PDB spelling ??1CBaseIntelligentPointer@@UAE@XZ (virtual; Ego_r.pdb / FableWin.pdb) through engine/CIntelligentPointer.h (CTOR/ASSIGN_OUTOFLINE opt-ins of chunk 867), replacing the local non-virtual model.
#pragma optimize("y", off)
#pragma optimize("s", on)
// NPlayerGui::CDrawHighlightingTargetingCursor::Clear() -- drop the highlight mesh effect from the targeted thing's graphic appearance (when the thing is alive and has one), release the intelligent pointer and reset the cursor type
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00646709, length 89 bytes.
// Callees: IS_THING_ALIVE<CIntelligentPointer<CThing> > @ 0x004CC340 (`__fastcall`, the reference in ecx), CBaseIntelligentPointer::GetPItem @ 0x00A01B50
// (twice), NGraphicAppearance::CTCGraphicAppearance::ClearHighlighted(void*) @ 0x004BFFC0 (on the thing's component at +0x64, key = this), CIntelligentPointer<const CThing>::
// CIntelligentPointer(CThing*) @ 0x004A96F0 (a null temporary in the 8-byte frame, built by the implicit conversion of
// the null pointer, so it is re-addressed with `lea` for the assignment), CIntelligentPointer::operator=(const CIntelligentPointer&) @ 0x004A9760,
// ~CBaseIntelligentPointer @ 0x00A01C10. Frame-pointer size TU (`push ecx ; push ecx` opens the temporary, `and dword ptr [esi+44h],0`, `leave`). PDB
// CDrawHighlightingTargetingCursor: PTargetedThing +0x2c, CursorType +0x48 -> retail +0x28 / +0x44 (the CDrawBase vector is 4 bytes smaller).
// Callee respell (C32X, 2026-12-11, unit RESPELL:004bffc0): the call to 0x004BFFC0 was spelt ?ClearMeshEffect@CTCGraphicAppearance@@QAEXPAX@Z
//   (no namespace; the real ClearMeshEffect is 0x004BFE20); now the PDB name ?ClearHighlighted@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z
//   (Ego_r + FableWin), the spelling the table binds there.
class CThing;
class CThingPhysical;

namespace NGraphicAppearance {
struct CTCGraphicAppearance {
    void ClearHighlighted(void* key);              // 0x004BFFC0
};
}

class CBaseObject { public:
    unsigned char _pad[0x64];
    NGraphicAppearance::CTCGraphicAppearance* m_pGraphicAppearance;    // +0x64
    NGraphicAppearance::CTCGraphicAppearance* GetGraphicAppearance() const { return m_pGraphicAppearance; }   // inline: the pointer lands in ecx directly
};

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE     // CIntelligentPointer<CThing>(CThing*) 0x004A96F0
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE   // operator= 0x004A9760
#include "engine/CIntelligentPointer.h"                    // CBaseIntelligentPointer: vptr + PData, virtual ~ @ 0x00A01C10

template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x004CC340 = IS_THING_ALIVE<CIntelligentPointer<CThing> > (Ego_r/FableWin ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThing@@@@@@YI_NABV?$CIntelligentPointer@VCThing@@@@@Z)

namespace NPlayerGui {

class CDrawHighlightingTargetingCursor { public:
    unsigned char              _pad[0x28];
    CIntelligentPointer<CThing> PTargetedThing;     // +0x28
    unsigned char              _pad30[0x14];       // +0x30 CurrentColour, widths, fade step, width
    long                       CursorType;         // +0x44
    void Clear();
};

void CDrawHighlightingTargetingCursor::Clear()
{
    if (IS_THING_ALIVE(PTargetedThing)) {
        if (PTargetedThing.GetPItem()->m_pGraphicAppearance != 0)
            PTargetedThing.GetPItem()->GetGraphicAppearance()->ClearHighlighted(this);
    }
    PTargetedThing = (CThing*)0;                   // implicit conversion temporary: re-addressed with lea for the operator= call
    CursorType = 0;
}

}