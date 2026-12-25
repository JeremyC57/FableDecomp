// CTCCarriedActionUseSpade::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CTCCarriedActionUseSpade (it only runs ~CTCActionUseBase 0x004DA967), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCTCCarriedActionUseSpade@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DCC7D, 28 bytes, thiscall, `ret 4`; slot 0 of the CTCCarriedActionUseSpade vtable 0x012406BC (rtti-vtables.tsv).
// Names (agentNF20, 2026-11-11; was a free __fastcall stand-in calling a *_Destruct / C3DAnimationBlendState stand-in): the destructor it
//   calls is ??1CTCActionUseBase@@UAE@XZ 0x004DA967 (FableWin.pdb; shared engine/CTCActionUseBase.h, opt-in FABLE_RETAIL_CTCACTIONUSEBASE_DTOR),
//   operator delete 0x00BFE9BC. Hierarchy (ghidra_out/rtti_bases.tsv): CTCCarriedActionUseSpade : CTCCarriedActionUseBase : CTCActionUseBase.
// Shape: VC7.1 emits the deleting destructor with the vtable, i.e. in a TU that constructs the class: MakeOne is that construction.
//   No class between it and CTCActionUseBase adds a member with a destructor; local models: no engine header.
#define FABLE_RETAIL_CONTEXTSENSITIVEITEM_QUERY_PASS28
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSESPADE
#define FABLE_RETAIL_CTCCARRIEDACTIONUSESPADE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCACTIONUSEBASE_DTOR
#include "engine/CTCActionUseBase.h"
class CThingCreatureBase;
#include "engine/CTCCarriedActionUseBase.h"
#include "engine/CTCCarriedActionUseSpade.h"
class CCharString; class CThing; enum ETCInterfaceType;



// LF7 (link-first, LF7_MAKEONE_2): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXAAVCThing@@@Z that 37 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne(CThing& thing)
{
    return new CTCCarriedActionUseSpade(thing);
}
}
