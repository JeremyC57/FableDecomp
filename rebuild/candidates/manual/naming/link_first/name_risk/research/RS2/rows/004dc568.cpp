// CTCCarriedActionUseTrophy::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CTCCarriedActionUseTrophy (the member PTCCarriedActionUseWallMount +0x14, then the base: both reach ~CTCActionUseBase 0x004DA967), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCTCCarriedActionUseTrophy@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DC568, 38 bytes, thiscall, `ret 4`; slot 0 of the CTCCarriedActionUseTrophy vtable 0x0123FEF4 (rtti-vtables.tsv).
// Names (agentNF20, 2026-11-11; was a free __fastcall stand-in calling a *_Destruct / C3DAnimationBlendState stand-in): the destructor it
//   calls is ??1CTCActionUseBase@@UAE@XZ 0x004DA967 (FableWin.pdb; shared engine/CTCActionUseBase.h, opt-in FABLE_RETAIL_CTCACTIONUSEBASE_DTOR),
//   operator delete 0x00BFE9BC. Hierarchy (ghidra_out/rtti_bases.tsv): CTCCarriedActionUseTrophy : CTCCarriedActionUseBase : CTCActionUseBase.
// Shape: VC7.1 emits the deleting destructor with the vtable, i.e. in a TU that constructs the class: MakeOne is that construction.
//   No class between it and CTCActionUseBase adds a member with a destructor (Trophy's own member aside); local models: no engine header.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCACTIONUSEBASE_DTOR
#include "engine/CTCActionUseBase.h"
class CCharString; class CThing; enum ETCInterfaceType;

class CTCCarriedActionUseBase : public CTCActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnActionUseInHand(CThing &);
                  // RTTI base of CTCCarriedActionUseTrophy (local model: no engine header)
public:
    CTCCarriedActionUseBase(CThing& thing);
};

class CTCCarriedActionUseWallMount : public CTCCarriedActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
   // Ego_r.pdb member type of Trophy (20 bytes)
public:
    CTCCarriedActionUseWallMount(CThing& thing) : CTCCarriedActionUseBase(thing) { }
};

class CTCCarriedActionUseTrophy : public CTCCarriedActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
    virtual void OnActionUseInHand(CThing &);

public:
    CTCCarriedActionUseTrophy(CThing& thing) : CTCCarriedActionUseBase(thing), PTCCarriedActionUseWallMount(thing) { }
    CTCCarriedActionUseWallMount PTCCarriedActionUseWallMount;          // +0x14 (Ego_r.pdb; its implicit dtor runs ~CTCActionUseBase first)
};

// LF7 (link-first, LF7_MAKEONE_2): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXAAVCThing@@@Z that 37 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne(CThing& thing)
{
    return new CTCCarriedActionUseTrophy(thing);
}
}
