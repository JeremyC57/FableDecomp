// CTCGatherPointBase::AddAsUser(const CThing& user) -- register a user of the gather point: true when it already is one or there was room for it, false when the point is over its occupation limit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FFEB0, length 167 bytes. __fastcall, `ret 4`.
//         Ego_r.pdb: `?AddAsUser@CTCGatherPointBase@@QAE_NABVCThing@@@Z`.
// Callees: CBaseIntelligentPointer ctor/SetPItem/dtor @ 0x00A01B10/0x00A01B90/0x00A01C10 (CIntelligentPointer<const CThing>
//          vtable 0x01237F1C); STLport find(first, last, const value&, random_access_iterator_tag) @ 0x007379D0 (__fastcall:
//          first in ecx, last in edx); vector<CIntelligentPointer<const CThing>>::push_back(const T&) @ 0x007398B0.
// Shape: the lookup value is a named temporary in its own block (destroyed before the end test); the iterator tag is an
//        empty temporary homed in the dead `user` slot; size() is the signed pointer difference compared unsigned with
//        MaxOccupation (`sar ; cmp ; ja`); the exits are byte constants, the push in the `if` arm
//        and `return false` in the `else` (an early `return false` places its epilogue before the push).
// Layout: retail CTCGatherPointBase: Users +0x0C (12-byte STLport vector), MaxOccupation +0x18 (PDB +0x1C).
// Name fix (agentNF23): SetPItem takes the PDB CBaseObject* (Ego_r.pdb / FableWin.pdb ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z, 0x00A01B90); the argument is cast to CBaseObject* as CIntelligentPointer<T>::SetPointer does.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007ffeb0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?AddAsUser@CTCGatherPointBase@@QAE_NABVCThing@@@Z
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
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

bool CTCGatherPointBase::AddAsUser(const CThing& user)
{
    typedef CIntelligentPointer<const CThing> User;
    User* it = std::find(Users.begin(), Users.end(), User(&user));
    if (it == Users.end()) {
        if (Users.size() <= static_cast<unsigned long>(MaxOccupation))
            Users.push_back(User(&user));
        else
            return false;
    }
    return true;
}
