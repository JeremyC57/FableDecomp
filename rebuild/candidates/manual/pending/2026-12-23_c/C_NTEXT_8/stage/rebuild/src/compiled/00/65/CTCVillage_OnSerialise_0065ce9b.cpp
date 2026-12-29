// CTCVillage::OnSerialise(CPersistContext& context, bool fullSave) -- persists the village's population flag, the player's crime set (as a vector), the guard-sighting frame (relative to now), the fine paid, limbo state, enemy flag and hero-criminal flag
// Leaf: ?OnSerialise@CTCVillage@@UAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065CE9B, 372 bytes, unaligned in the /Os frame-pointer CTCVillage TU, thiscall
//   `ret 8`. Ego_r.pdb name set: ?OnSerialise@CTCVillage@@UAEXAAVCPersistContext@@_N@Z (vtable 0x0125A9AC slot 1).
//   Catalog label "Player_TransferPersistence" is propagated and wrong.
// Callees: CPersistContext::Transfer(name, bool&) 0x004107C0 (catalog "GetCellBoundingBox"), IsSaving 0x004AEF50,
//   vector<long>::reserve 0x00660684, std::copy(set iterators, back_insert_iterator) 0x00661287 (__fastcall, hidden
//   result in ecx), TransferVector(name, vector<long>*) 0x005815D6, CWorld::GetFrame 0x0049D870,
//   Transfer(name, long&, const long&) 0x00410BE0, set<long>::insert 0x00514230 (pair by hidden pointer),
//   Transfer(name, long&) 0x004110B0, Transfer(name, bool&, const bool&) 0x004045C0, free 0x00BFEA14.
// Shape: /Os + no frame-pointer omission (ebp frame, 0x1C locals, ebx = 0 for every zero store). The two branch-local
//   vectors get separate slots ([ebp-10] saving, [ebp-1c] loading); the pair temp of set::insert overlaps the saving
//   vector at [ebp-c], which needs a pair with a user constructor (else it comes back in edx:eax). The loop caches
//   crimes.end() in [ebp-4]; the literal default 0 is homed in the dead `context` slot [ebp+8], the bool default false
//   in the dead `fullSave` byte [ebp+0f]. The vector dtor is the STLport `if (_M_start) free(_M_start)`.
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_MIRROREDCRIMES
#define FABLE_RETAIL_CTCVILLAGE_ONSERIALISE_DECL
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CPersistContext.h"
#include "engine/CWorld.h"
#include "engine/CTCVillage.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

namespace std { template <> void vector<long>::reserve(size_t n); }   // 0x00660684
namespace std { template <> pair<set<long>::iterator, bool> set<long>::insert(const long& value); }   // 0x00514230
void CTCVillage::OnSerialise(CPersistContext& context, bool fullSave)
{
    context.Transfer("HasBeenInitiallyPopulated", HasBeenInitiallyPopulated);
    if (context.IsSaving()) {
        std::vector<long> crimes;
        crimes.reserve(PlayersCrimes.size());
        std::copy(PlayersCrimes.begin(), PlayersCrimes.end(), std::back_inserter(crimes));
        context.TransferVector("PlayersCrimes", crimes);
        long framesSinceSeen = FramePlayerLastSeenByGuard - CWorld::GetFrame();
        context.Transfer<long>("FramePlayerLastSeenByGuard", framesSinceSeen, 0);
    } else {
        std::vector<long> crimes;
        context.TransferVector("PlayersCrimes", crimes);
        std::vector<long>::iterator end = crimes.end();
        for (std::vector<long>::iterator it = crimes.begin(); it != end; ++it)
            PlayersCrimes.insert(*it);
        context.Transfer("FramePlayerLastSeenByGuard", FramePlayerLastSeenByGuard);
        FramePlayerLastSeenByGuard += CWorld::GetFrame();
    }
    if (fullSave)
        context.Transfer("AmountOfFineAlreadyPaid", AmountOfFineAlreadyPaid);
    context.Transfer("Limbo", Limbo);
    if (!context.IsSaving())
        LaggyLimbo = Limbo;
    context.Transfer("IsEnemyBecauseOfCrime", IsEnemyBecauseOfCrime);
    context.Transfer("CurrentIsHeroCriminal", CurrentIsHeroCriminal, false);
}
