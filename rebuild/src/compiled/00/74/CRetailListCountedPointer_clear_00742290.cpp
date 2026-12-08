// std::_List_base<CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim>, std::allocator<...> >::clear() -- STLport 4.6 _list.c clear:
// walk head->next .. head, destroy each node's CCountedPointer (inlined: count block decrement, destroy + delete at zero), free the
// node, then link the head to itself.
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@V?$allocator@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742290, 89 bytes, thiscall.
// Name: STLport spelling of CModeHoverBase::AnimQueue's list (engine/NCreatureMode_CModeHoverBase.h +0x34, Ego_r.pdb layout); reloc_bindings
//   already binds it here (witness 0x00743D40 ~CModeHoverBase, `call 0x00742290` at 0x00743D52). FableWin.pdb has the Dinkumware
//   ?clear@?$list@...CHoverAnim... (0x024C6460, one PDB). Retail's other two callers, 0x00743250 / 0x00743B10 (25 bytes each, `call
//   0x00742290 ; free(node)`), are the ~_List_base / ~list pair of the same list: the 0x00744040 unit's object emits both pick-any
//   (25 bytes each), so no ICF fold is needed (the queue's "folded" reading is not supported; retail keeps identical COMDATs apart).
// BEH69 uCL (PRIORITY beh69): respelt from the made-up ?clear@CRetailList_CountedPointer@@QAEXXZ (a row-local node / CCountedPointer
//   model) onto stlport/fable_containers.h's default clear() and the shared Hover header.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/NCreatureMode_CModeHoverBase.h"
template void std::_List_base<CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim>,
    std::allocator<CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim> > >::clear();
