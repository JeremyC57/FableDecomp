// CTCCarriedActionUseGiveBeer::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CTCCarriedActionUseGiveBeer (it only runs ~CTCActionUseBase 0x004DA967), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCTCCarriedActionUseGiveBeer@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DC3D9, 28 bytes, thiscall, `ret 4`; slot 0 of the CTCCarriedActionUseGiveBeer vtable 0x0123FB3C (rtti-vtables.tsv).
// Names (agentNF20, 2026-11-11; was a free __fastcall stand-in calling a *_Destruct / C3DAnimationBlendState stand-in): the destructor it
//   calls is ??1CTCActionUseBase@@UAE@XZ 0x004DA967 (FableWin.pdb; shared engine/CTCActionUseBase.h, opt-in FABLE_RETAIL_CTCACTIONUSEBASE_DTOR),
//   operator delete 0x00BFE9BC. Hierarchy (ghidra_out/rtti_bases.tsv): CTCCarriedActionUseGiveBeer : CTCCarriedActionUseGive : CTCCarriedActionUseBase : CTCActionUseBase.
// Shape: VC7.1 emits the deleting destructor with the vtable, i.e. in a TU that constructs the class: MakeOne is that construction.
//   No class between it and CTCActionUseBase adds a member with a destructor; local models: no engine header.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCACTIONUSEBASE_DTOR
#include "engine/CTCActionUseBase.h"
#include "engine/CTCCarriedActionUseBase.h"
class CCharString; class CThing;


class CTCCarriedActionUseGive : public CTCCarriedActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
                  // RTTI base of CTCCarriedActionUseGiveBeer (local model: no engine header)
public:
    CTCCarriedActionUseGive(CThing& thing);
};

class CTCCarriedActionUseGiveBeer : public CTCCarriedActionUseGive {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);

public:
    CTCCarriedActionUseGiveBeer(CThing& thing) : CTCCarriedActionUseGive(thing) { }
};

// LF7 (link-first, LF7_MAKEONE_2): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXAAVCThing@@@Z that 37 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne(CThing& thing)
{
    return new CTCCarriedActionUseGiveBeer(thing);
}
}
