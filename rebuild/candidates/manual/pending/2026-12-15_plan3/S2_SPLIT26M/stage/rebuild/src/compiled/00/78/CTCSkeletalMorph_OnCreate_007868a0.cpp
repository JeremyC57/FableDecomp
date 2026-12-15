// CTCSkeletalMorph::OnCreate() (vtable slot 4) -- when the thing has a def with a skeletal-morph sub-def, add every listed morph by name at full weight under the 'SKEL' tag, then recalculate the skeletal morph
// Leaf: ?OnCreate@CTCSkeletalMorph@@UAEXXZ
// Retail: Fable.exe 0x007868A0, 159 bytes (plain `ret`). Vtable 0x0126B6F4 (CTCSkeletalMorph) slot 4 (manifest "vfunc_4";
// slot 4 on CTC classes is OnCreate).
// Callees: CDefClassBase::GetSubDef<CSkeletalMorphDef>(CDefPointer*) @ 0x00787060 (manifest
// "GetSubDef<CAICreatureWillPowerIndicatorDef>", byte twin), CDefStringTable::GetString(CDefString) @ 0x009D49B0 on the
// global table OBJECT @ 0x013CA828 (CCharString through the hidden pointer; CDefString's inline conversion), CTCSkeletalMorph::AddSkeletalMorph(long id,
// const CCharString& name, float strength) @ 0x00786670 (Ego_r ?AddSkeletalMorph@CTCSkeletalMorph@@QAEXJABVCCharString@@M@Z, landed),
// ~CCharString @ 0x0099EAE0, CTCSkeletalMorph::CalculateSkeletalMorph() @ 0x00786700, the def's virtual slot 1.
// Layout: the parent thing's def pointer +0x70; CSkeletalMorphDef (Ego_r.pdb 0x38): SkeletalMorphs (CArray<CDefString>,
// 4-byte ids) +0x28.
// Shape: the sub-def CDefPointer starts null in the `push ecx` word and is read into esi after the call; each name
// string (the CDefString conversion temporary) reuses that dead word; unsigned index against size() recomputed each pass; the
// CDefPointer's destructor releases the def on both paths.
// Name fix (PLAN3 S2_SPLIT26M): the self is Ego_r.pdb / FableWin.pdb ?OnCreate@CTCSkeletalMorph@@UAEXXZ (release tc_skeletal_morph.obj, 207 bytes
//   in Ego_r), the CTCBase slot-4 override (??_7CTCSkeletalMorph@@6B@ 0x0126B6F4 slot 4 = 0x007868A0, rtti-vtables-full.tsv); was the
//   placeholder ?vfunc_4@CTCSkeletalMorph@@QAEXXZ. The callee 0x00787060 is Ego_r / FableWin
//   ??$GetSubDef@VCSkeletalMorphDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCSkeletalMorphDef@@@@@Z (was the row-local stand-in
//   ?GetSubDef@CDefClassBase@@QAE_NPAV?$CDefPointer@VCSkeletalMorphDef@@@@@Z with a same-TU stand-in body). The class is the shared
//   engine/CTCSkeletalMorph.h (OnCreate under FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33, AddSkeletalMorph / CalculateSkeletalMorph
//   under _RANDOM_PASS26 / _GETTER_PASS32); the def side is engine/CSkeletalMorphDef.h (SkeletalMorphs +0x28, the inline StatGetTypeName)
//   with the visible noinline FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY doing the stand-in's job (the def slot does not escape). That
//   body's pick-any COMDAT is object-identical to the home 0x00787060's (logs/COPIES_BEFORE_AFTER.tsv). The local models are gone.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
#define FABLE_RETAIL_CTCSKELETALMORPH_RANDOM_PASS26
#define FABLE_RETAIL_CTCSKELETALMORPH_GETTER_PASS32
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CSkeletalMorphDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCSkeletalMorph.h"

void CTCSkeletalMorph::OnCreate()
{
    if (ParentThing->HasBaseDef()) {
        CDefPointer<const CSkeletalMorphDef> p_def;
        if (ParentThing->PeekBaseDef().GetSubDef(&p_def)) {
            for (unsigned long i = 0; i < p_def->SkeletalMorphs.size(); ++i)
                AddSkeletalMorph(0x534b454c, p_def->SkeletalMorphs[i], 1.0f);
            CalculateSkeletalMorph();
        }
    }
}
