// CTCSolidToThing::FrameUpdate() -- every 75th frame (staggered by the owner's UID) strip the null entries out of the not-solid-to-things list
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00770E80, length 158 bytes (padded row 160).
// Callees: CTCBase::GetWorld @ 0x00686A70 (result unused: the static CWorld::GetWorldFrame @ 0x0049D870 is called through it), __aullrem
// @ 0x00BFEBB0 (`% 75` on the unsigned 64-bit sum), CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 + the inline
// CIntelligentPointer<const CThing> vtable store 0x01237F1C + SetPItem @ 0x00A01B90 (the null value), STLport
// find(first, last, const value&, random_access_iterator_tag) @ 0x007379D0 and remove_copy(first, last, result, const value&) @ 0x00737AD0
// (both __fastcall; manifest labels "CCombatAbilityBlockingData_UpdateFromEquipped" / "_Remove_if<...>" are byte twins), vector::erase(first,
// last) @ 0x00738D70 (manifest "CTCInterface_ProcessQueuedCalls"), ~CBaseIntelligentPointer @ 0x00A01C10.
// Layout: Ego_r.pdb CTCSolidToThing: NotSolidToThings (vector<CIntelligentPointer<const CThing> >, retail 12 bytes) +0x0C. CThing UID
// (unsigned __int64) +0x18.
// Shape: `v.erase(remove(v.begin(), v.end(), CIntelligentPointer<const CThing>(0)), v.end())` with STLport's inline remove (find with the
// iterator tag, then remove_copy from the element after the hit); erase's `end()` is read first (ebx). The world and the UID are named
// locals in retail order (GetWorld call, UID load, frame call); the inline expression reorders the loads and the later registers.
// Name fix (agentNF23): SetPItem takes the PDB CBaseObject* (Ego_r.pdb / FableWin.pdb ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z, 0x00A01B90); the argument is cast to CBaseObject* as CIntelligentPointer<T>::SetPointer does.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
//   block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCSolidToThing stays the row's local
//   retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00770e80 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?FrameUpdate@CTCSolidToThing@@UAEXXZ
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CTCSOLIDTOTHING_FRAME_PASS33
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/targeting_algorithms.h"
class CThing;
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CTCSolidToThing.h"

void CTCSolidToThing::FrameUpdate()
{
    CWorld& world = GetWorld();
    unsigned __int64 uid = ParentThing->GetUniqueID();
    if ((uid + world.GetFrame()) % 75 == 0 && !NotSolidToThings.empty()) {
        NotSolidToThings.erase(std::remove(NotSolidToThings.begin(), NotSolidToThings.end(),
                                           CIntelligentPointer<const CThing>(0)),
                               NotSolidToThings.end());
    }
}
