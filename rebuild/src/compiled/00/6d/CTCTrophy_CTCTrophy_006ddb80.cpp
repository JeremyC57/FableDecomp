// CTCTrophy::~CTCTrophy() -- trophy component dtor: leave the global TC update list, then the members in reverse order (the WitnessesAchieved and AvailableWitnesses lists, the trophy def pointer) and ~CTCBase
// Leaf: ??1CTCTrophy@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DDB80, 98 bytes, tail jump to the base destructor.
// Identity (proven): the first store is vtable 0x0125FC54, RTTI `.?AVCTCTrophy@@` (rtti_bases: CTCTrophy : CTCBase :
//   CBaseClassNonCopyable : CBaseClass); the sole caller 0x006DFB43 is the scalar deleting dtor 0x006DFB40 = slot 0 of that
//   vtable. Ego_r.pdb has ??1CTCTrophy@@UAE@XZ (user-declared virtual: the store stays). Catalog label
//   "CTCActionUseBuyOrSteal::~CTCActionUseBuyOrSteal" is propagated and wrong.
// Callees: CTCBase::RemoveFromGlobalTCs 0x00686DF0 (Ego_r.pdb ?RemoveFromGlobalTCs@CTCBase@@QAEXXZ); STLport
//   std::_List_base<CIntelligentPointer<CThingAICreature> >::clear 0x00510D40 (kept out of line by VC7.1 from the _list.c body,
//   as retail; the landed OnCreate 0x006DDA20 calls it for AvailableWitnesses); free 0x00BFEA14 (each list's sentinel node);
//   the def's virtual Delete (slot 1) on its last release; CTCBase::~CTCBase 0x00686830 (tail jump).
// Layout: Ego_r.pdb CTCTrophy with the retail one-word STLport list (PDB 12 bytes -> 4): PDef +0x0C, AvailableWitnesses
//   +0x34, WitnessesAchieved +0x38, IsGlobalTC +0x40, Mountable +0x48 (as the landed OnCreate 0x006DDA20). The class is
//   the shared engine/CTCTrophy.h, which declares its overrides (class table 0x0125FC54).
// Shape: the body is the one call; members die in reverse order (WitnessesAchieved, AvailableWitnesses: ~_List_base =
//   clear() + sentinel deallocate with its null test; PDef: CDefPointer::Release).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCTROPHY_HASFRAMEUPDATE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE             // _List_base::clear 0x00510D40 stays a call
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCTrophy.h"

CTCTrophy::~CTCTrophy()
{
    RemoveFromGlobalTCs();
}
