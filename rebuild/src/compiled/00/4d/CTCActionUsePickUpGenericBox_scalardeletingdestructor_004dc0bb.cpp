// CTCActionUsePickUpGenericBox::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CTCActionUsePickUpGenericBox (it only runs ~CTCActionUseBase 0x004DA967), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCTCActionUsePickUpGenericBox@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DC0BB, 28 bytes, thiscall, `ret 4`; slot 0 of the CTCActionUsePickUpGenericBox vtable 0x0123F344 (rtti-vtables.tsv).
// Names (agentNF20, 2026-11-11; was a free __fastcall stand-in calling a *_Destruct / C3DAnimationBlendState stand-in): the destructor it
//   calls is ??1CTCActionUseBase@@UAE@XZ 0x004DA967 (FableWin.pdb; shared engine/CTCActionUseBase.h, opt-in FABLE_RETAIL_CTCACTIONUSEBASE_DTOR),
//   operator delete 0x00BFE9BC. Hierarchy (ghidra_out/rtti_bases.tsv): CTCActionUsePickUpGenericBox : CTCActionUseBase.
// Shape: VC7.1 emits the deleting destructor with the vtable, i.e. in a TU that constructs the class: MakeOne is that construction.
//   No class between it and CTCActionUseBase adds a member with a destructor; local models: no engine header.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCACTIONUSEBASE_DTOR
#include "engine/CTCActionUseBase.h"

class CTCActionUsePickUpGenericBox : public CTCActionUseBase {
public:
    CTCActionUsePickUpGenericBox(CThing& thing) : CTCActionUseBase(thing) { }
    virtual ETCInterfaceType GetInterfaceType() const;                   // CTCBase slot 21 (declared: the vtable is emitted here)
    virtual CCharString GetClassTypeName() const;                        // CTCBase slot 22
};

// LF7 (link-first, LF7_MAKEONE_2): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXAAVCThing@@@Z that 37 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne(CThing& thing)
{
    return new CTCActionUsePickUpGenericBox(thing);
}
}
