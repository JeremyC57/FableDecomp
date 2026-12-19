// CTCGift::HasGiftType(EGiftType type) -- fetch the owner's CGiftDef sub-definition and compare its Type; false when the thing has no gift def
// Leaf: ?HasGiftType@CTCGift@@ABE_NW4EGiftType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FA280, length 83 bytes.
// Callees: CDefClassBase::GetSubDef<CGiftDef> @ 0x006D3EF0 (it builds CCharString("CGiftDef"); manifest label
// "GetSubDef<CAICreatureWillPowerIndicatorDef>", propagated), the def's virtual Destroy (slot 1) on the last release.
// Label correction: the manifest calls this IsFriendly; it takes the gift type as an argument and is called by three
// one-line wrappers that push 0 (0x008FA2F0), 1 (0x008FA2E0) and 2 (0x008FA300) -- those are the IsFriendly-style
// predicates; this is the shared type test.
// Layout: CTCBase ParentThing +0x04; retail CThing PBaseDef (the CThingBaseDef pointer) +0x70; CGiftDef (Ego_r.pdb, 48 bytes)
// Type (EGiftType) +0x28; the def's reference count +0x04 (CDefPointeeBase).
// Shape: the sub-def pointer is a zero-initialised CDefPointer local in the `push ecx` slot filled by the same-TU GetSubDef stand-in (so
// the slot does not escape); its null-tested destructor releases it on both exits (the success path drops the test after the `def->Type`
// dereference). The thing's def is reached through a getter returning a REFERENCE to the CDefPointer member (`GetPDef()->GetSubDef`),
// which loads ParentThing into eax and the def into ecx (`mov eax,[ecx+4] ; mov ecx,[eax+70h]`) and schedules the type compare
// before the count load; a plain `ParentThing->PBaseDef->` chain reuses ecx for both loads.
// Name fix (PLAN3 S2_SUBDEF): the callee 0x006D3EF0 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCGiftDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCGiftDef@@@@@Z
//   (was the row-local ?GetSubDef@CThingBaseDef@@QAE_NPAUCDefPointer_CGiftDef@@@Z with a same-TU stand-in body): the def side moves onto the
//   shared engine/CGiftDef.h / CThingBaseDef.h / CDefinitionManager.h with the witness 0x00894BF0's opt-ins, its visible noinline body
//   FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY doing the stand-in's job (the def slot does not escape). That body's pick-any COMDAT is
//   object-identical to the home 0x006D3EF0's and the witness's. The CThing / CTCGift models stay as landed, with the +0x70 word typed
//   CDefPointer<const CThingBaseDef> (CThing.h's member type).
// Name fix (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?HasGiftType@CTCGift@@ABE_NW4EGiftType@@@Z (private const; FableWin
//   0x02839440 just before IsRomantic / IsFriendly / IsOffensive, the three wrappers that call it). Was the made-up IsGiftOfType (QAE).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CGiftDef.h"
#include "engine/CDefinitionManager.h"

class CThing { public:
    unsigned char  _pad_0x00[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;          // +0x70 (retail)
    const CDefPointer<const CThingBaseDef>& GetPDef() const { return PBaseDef; }
};

class CTCGift { public:
    unsigned char _pad_0x00[0x04];                      // vptr
    CThing*       ParentThing;                          // +0x04 (CTCBase)
private:
    bool HasGiftType(EGiftType type) const;
};

bool CTCGift::HasGiftType(EGiftType type) const
{
    CDefPointer<const CGiftDef> def;
    if (ParentThing->GetPDef()->GetSubDef(&def))
        return def->Type == type;
    return false;
}