// CAIStateGroup_BalverineCornered::CAIStateGroup_BalverineCornered() -- the state group base, then its two tracked things (each CIntelligentPointer ctor inlined: CBaseIntelligentPointer(),
//   then its vtable store).
// Flags: /Os
// Leaf: ??0CAIStateGroup_BalverineCornered@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009004E0, 51 bytes: CAIStateGroupBase() 0x008FD255, the CAIStateGroup_BalverineCornered vtable 0x0128C0BC, then
//   CBaseIntelligentPointer() 0x00A01B10 and the CIntelligentPointer vptr for +0x14 and +0x1C; TimeOfLastJump / LandPos untouched.
// Identity: Ego_r.pdb and FableWin.pdb ??0CAIStateGroup_BalverineCornered@@QAE@XZ (ai_brain_tables.obj); own RTTI vftable 0x0128C0BC
//   (CAIStateGroup_BalverineCornered : CAIStateGroupBase : CBaseClass).
// TU (kit N1_E1FIX): the ctor unit on the shared header engine/CAIStateGroup_BalverineCornered.h (retail opt-in: the polymorphic class on CAIStateGroupBase and
//   CIntelligentPointer, the existing ALLOC_DECLS opt-in declares the ctor, RTTI_DECLS names slot 8 GetStateGroupType 0x00900513 in its PDB spelling; the destructor
//   is implicit). It stores the retail vtable, so it emits the class's two pick-any destructors, both byte- and
//   relocation-equal to retail, and each is an Option S thin row of this unit (OPTION_S.tsv):
//     ??_GCAIStateGroup_BalverineCornered@@UAEPAXI@Z  0x00900517 (28 B, scalar; calls the ??1 below)
//     ??1CAIStateGroup_BalverineCornered@@UAE@XZ      0x00900533 (27 B; the implicit destructor: both PDBs flag it `public virtual compiler-generated`)
//   Kit N1_E1C made 0x00900517 a thin row of the old local model, which declared the destructor out of line, so after N1_E1C nothing defined
//   0x00900533's ??1 (it went DIFFER); N1_E1FIX ports the unit onto the header, where the destructor is implicit and emitted here.
//   The ctor itself is user-written here as at HEAD (the earlier local model defined it the same way); its leaf is LEAFEQ to HEAD's.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_BALVERINECORNERED
#define FABLE_RETAIL_CAISTATEGROUP_BALVERINECORNERED_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_BALVERINECORNERED_RTTI_DECLS
class CThing; class CWorld; class CThingAICreature; class CThingObject; class CThingCreatureBase; class CCreatureActionBase;
#include "engine/CAIStateGroupBase.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_BalverineCornered.h"

CAIStateGroup_BalverineCornered::CAIStateGroup_BalverineCornered()
{
}
