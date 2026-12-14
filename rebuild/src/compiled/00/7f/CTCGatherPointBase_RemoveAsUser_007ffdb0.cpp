// CTCGatherPointBase::RemoveAsUser(const CThing& user) -- drop a user from the gather point's user list (STLport remove of its pointer, then a single-element erase at the new end)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FFDB0, 136 bytes (+ int3 padding to 144), __fastcall, `ret 4`.
//   Callers: CAIStateGroup_MinionSitOnSeatBase::Cleanup 0x0090FA60 and CAIStateGroup_SitInPub::Update 0x0094B740 (on
//   the interface-0x7B component); the landed twin CTCGatherPointBase::AddAsUser 0x007FFEB0 follows it.
// Name: Ego_r.pdb `?RemoveAsUser@CTCGatherPointBase@@QAEXABVCThing@@@Z` (donor 0x007F3570, next to AddAsUser and the
//   vector<CIntelligentPointer<const CThing> >::erase instantiation); the catalog's
//   "CAIState_RemoveEquippedCombatAbilities" is descriptive.
// Callees: CBaseIntelligentPointer ctor/SetPItem/dtor 0x00A01B10/0x00A01B90/0x00A01C10 (CIntelligentPointer<const CThing>
//   vtable 0x01237F1C), STLport find(first, last, const value&, random_access_iterator_tag) 0x007379D0, remove_copy(first,
//   last, result, const value&) 0x00737AD0, __copy(first, last, result, random_access_iterator_tag, int*) 0x00737D50 (all
//   __fastcall), the element's virtual destructor (slot 0, flag 0).
// Layout: retail CTCGatherPointBase (the landed AddAsUser model): Users vector<CIntelligentPointer<const CThing> > +0x0c
//   (12-byte STLport vector of 8-byte elements), MaxOccupation +0x18.
// Shape: a named CIntelligentPointer<const CThing> local, `it = remove(Users.begin(), Users.end(), pointer)` and
//   `Users.erase(it)` as separate statements -- the single-position erase, so only the last slot is dropped. STLport
//   remove inlined (find with the tag, then remove_copy from the element after the hit), erase inlined (`if (pos + 1 !=
//   end()) __copy_ptrs(pos + 1, _M_finish, pos, __false_type())` -> `__copy(.., random_access_iterator_tag(), (int*)0)`;
//   `--_M_finish; _Destroy(_M_finish)` -- the explicit destructor call goes through the vtable with flag 0). Both empty
//   tag temporaries are homed in the dead `user` argument slot only when the two inline calls are separate statements
//   (`erase(remove(...))` nests remove's scope in erase's, so the second tag gets a new frame word: `sub esp,0Ch`).
// Name fix (agentNF23): SetPItem takes the PDB CBaseObject* (Ego_r.pdb / FableWin.pdb ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z, 0x00A01B90); the argument is cast to CBaseObject* as CIntelligentPointer<T>::SetPointer does.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007ffdb0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?RemoveAsUser@CTCGatherPointBase@@QAEXABVCThing@@@Z
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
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
#include "engine/CTCGatherPointBase.h"

void CTCGatherPointBase::RemoveAsUser(const CThing& user)
{
    CIntelligentPointer<const CThing> pointer(&user);
    CIntelligentPointer<const CThing>* it = std::remove(Users.begin(), Users.end(), pointer);
    Users.erase(it);
}
