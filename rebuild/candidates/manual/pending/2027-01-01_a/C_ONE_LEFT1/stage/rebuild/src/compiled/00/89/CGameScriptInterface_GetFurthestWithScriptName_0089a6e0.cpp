// CGameScriptInterface::GetFurthestWithScriptName(const CScriptThing& from, const CCharString& name) const -- script: of the things carrying a script name, the one whose XY position lies furthest from `from` (an empty script thing when none)
// Leaf: ?GetFurthestWithScriptName@CGameScriptInterface@@UBE?AVCScriptThing@@ABV2@ABVCCharString@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe @ 0x0089A6E0, 413 bytes, `ret 0Ch` (hidden return pointer); Ego_r.pdb same symbol.
// Body: vector<CScriptThing> things; GetAllThingsWithScriptName(name, things) (own vslot 75, +0x12c); empty -> return
// CScriptThing() (CBaseClass() 0x0099A2D0). Else best = begin, bestDistance (long, kept in the dead `name` slot) = 0; per
// element a by-value copy, squared XY distance between copy.GetPos() (CScriptThing vslot 6, devirtualised and inlined on
// the local copy: PImp ? PImp->GetPos() : the zero vector 0x0143E8E0) and from.GetPos() (virtual); distance > bestDistance
// -> bestDistance = (long)distance (_ftol), best = it. Returns a copy of *best; the vector is destroyed inline
// (virtual dtor per element with flag 0, then free 0x00BFEA14).
// Layout: CScriptThing, CGameScriptInterface and std::vector from the shared headers.
// Names: Ego_r.pdb method name; locals descriptive.
// Shape: CScriptThing::GetPos inline virtual so the local copy's call is devirtualised.
// Opt: /O2 (16-aligned entry, loop alignment padding).
#include "fable_compiler.h"
extern "C" void free(void* p);                           // 0x00BFEA14
void operator delete(void* p);                           // 0x00BFE9BC
class CCharString { public: void* PStringData; };
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#include "engine/CScriptThing.h"
// Bodies that Fable.exe has in place here; the copy of GetPos is the home's, 0x004AA980.
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }
#include "stlport/fable_containers.h"

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#include "engine/CGameScriptInterface.h"

CScriptThing CGameScriptInterface::GetFurthestWithScriptName(const CScriptThing& from, const CCharString& name) const
{
    std::vector<CScriptThing> things;
    GetAllThingsWithScriptName(name, things);
    if (things.empty())
        return CScriptThing();
    long bestDistance = 0;
    CScriptThing* best = things.begin();
    for (CScriptThing* it = things.begin(); it != things.end(); ++it) {
        CScriptThing thing = *it;
        const C3DVector& pos = thing.GetPos();
        const C3DVector& fromPos = from.GetPos();
        float dx = pos.X - fromPos.X;
        float dy = pos.Y - fromPos.Y;
        float distance = dx * dx + dy * dy;
        if (distance > bestDistance) {
            bestDistance = (long)distance;
            best = it;
        }
    }
    return *best;
}
