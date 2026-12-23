// Leaf: ?WatchForRegionClear@CQ_AmbushTradersScript@NScript@@QAEXXZ
// CQ_AmbushTradersScript::WatchForRegionClear() -- collect the bandit allies, convoy members and phase 1 / phase 3 guards and archers, then wait until the convoy spy is dead and every one of them is dead, setting RegionClear
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F09CD0, length 1947 bytes.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, ~CBaseClass 0x0099A2E0, operator delete
//   0x00BFE9BC, free 0x00BFEA14, AreAllThingsInVectorDead 0x00CBED00 (__fastcall), CScriptBase::IsActiveThreadTerminating
//   0x00CB7940; CScriptThing slots 0 (virtual dtor, the inline ~vector) and 75 IsAlive (inline on the local spy: PImp.Data's
//   slot 75); the game script interface (+0x40) slots 7 NewScriptFrame, 72 GetThingWithScriptName, 75
//   GetAllThingsWithScriptName.
// Strings: "AT_BanditAlly" 0x012F7D78, "AT_ConvoyMember" 0x012F7CF8, "AT_Phase3Guard" 0x012F7D18, "AT_Phase3Archer"
//   0x012F7D08, "AT_Phase1Guard" 0x012F7D38, "AT_Phase1Archer" 0x012F7D28, "AT_ConvoySpy" 0x012F7CE8.
// Layout (retail = Ego_r.pdb - 0x14): RegionClear +0x64.
// Shape: generated script code; the wait is `for (;;) { if (terminating) return; ... }` (VC duplicates the head test after
//   the NewScriptFrame); every exit expands the spy's and the six vectors' destructors inline (~vector and ~CScriptThing
//   are __forceinline; vector model of the landed CV_TempleOfLightScript::WatchForAcolyteExit 0x00EDD060).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (struct->class; already NScript). Same bytes.
#include "fable_compiler.h"
extern "C" void __cdecl free(void* block);              // 0x00BFEA14
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CCountedPointer.h"
#define SLOTS_2_74 \
    virtual void t002(); virtual void t003(); virtual void t004(); virtual void t005(); virtual void t006(); virtual void t007(); \
    virtual void t008(); virtual void t009(); virtual void t010(); virtual void t011(); virtual void t012(); virtual void t013(); virtual void t014(); virtual void t015(); \
    virtual void t016(); virtual void t017(); virtual void t018(); virtual void t019(); virtual void t020(); virtual void t021(); virtual void t022(); virtual void t023(); \
    virtual void t024(); virtual void t025(); virtual void t026(); virtual void t027(); virtual void t028(); virtual void t029(); virtual void t030(); virtual void t031(); \
    virtual void t032(); virtual void t033(); virtual void t034(); virtual void t035(); virtual void t036(); virtual void t037(); virtual void t038(); virtual void t039(); \
    virtual void t040(); virtual void t041(); virtual void t042(); virtual void t043(); virtual void t044(); virtual void t045(); virtual void t046(); virtual void t047(); \
    virtual void t048(); virtual void t049(); virtual void t050(); virtual void t051(); virtual void t052(); virtual void t053(); virtual void t054(); virtual void t055(); \
    virtual void t056(); virtual void t057(); virtual void t058(); virtual void t059(); virtual void t060(); virtual void t061(); virtual void t062(); virtual void t063(); \
    virtual void t064(); virtual void t065(); virtual void t066(); virtual void t067(); virtual void t068(); virtual void t069(); virtual void t070(); virtual void t071(); \
    virtual void t072(); virtual void t073(); virtual void t074();
struct CScriptThingImpl {                               // the game-side object behind a CScriptThing (PImp)
    virtual void t000(); virtual void t001(); SLOTS_2_74
    virtual bool IsAlive() const;                       // slot 75 (+0x12c)
};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/fable_slot_types.h"
class CScriptThing : public CBaseClass { public:                      // 12 bytes, vtable 0x01238C8C
#define FABLE_SLOT_FIRST 1
#define FABLE_SLOT_LAST 74
#include "engine/CScriptThingSlots.h"
    virtual bool IsAlive() const { return PImp.Data && PImp.Data->IsAlive(); }   // slot 75 (+0x12c), out of line 0x004AB130
#define FABLE_SLOT_FIRST 76
#define FABLE_SLOT_LAST 78
#include "engine/CScriptThingSlots.h"

    CCountedPointer<CScriptThingImpl> PImp;             // +0x04
    CScriptThing() {}
    FABLE_FORCEINLINE ~CScriptThing() {}                    // out-of-line copy 0x004AA840
};
template <class T> inline void _Destroy(T* first, T* last)
{
    for (; first != last; ++first)
        first->~T();
}
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
public:                      // STLport vector (retail 12 bytes), malloc_alloc storage
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    FABLE_FORCEINLINE ~vector()                             // out-of-line copy 0x008AC970
    {
        _Destroy(_M_start, _M_finish);
        if (_M_start)
            free(_M_start);
    }
};
}
using std::vector;
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
bool __fastcall AreAllThingsInVectorDead(const vector<CScriptThing>& things);   // 0x00CBED00
namespace NScript {
}   // namespace NScript (CScriptBase is global in retail)
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
namespace NScript {
class CQ_AmbushTradersScript : public CScriptBase {
public:
    CGameScriptInterface* Game;                         // +0x40
    void*                 Data;                         // +0x44
    unsigned char         _pad48[0x64 - 0x48];
    bool                  RegionClear;                  // +0x64
    void WatchForRegionClear();
};
void CQ_AmbushTradersScript::WatchForRegionClear()
{
    vector<CScriptThing> banditAllies;
    vector<CScriptThing> convoyMembers;
    vector<CScriptThing> phase1Guards;
    vector<CScriptThing> phase1Archers;
    vector<CScriptThing> phase3Guards;
    vector<CScriptThing> phase3Archers;
    Game->GetAllThingsWithScriptName("AT_BanditAlly", banditAllies);
    Game->GetAllThingsWithScriptName("AT_ConvoyMember", convoyMembers);
    Game->GetAllThingsWithScriptName("AT_Phase3Guard", phase3Guards);
    Game->GetAllThingsWithScriptName("AT_Phase3Archer", phase3Archers);
    Game->GetAllThingsWithScriptName("AT_Phase1Guard", phase1Guards);
    Game->GetAllThingsWithScriptName("AT_Phase1Archer", phase1Archers);
    CScriptThing spy = Game->GetThingWithScriptName("AT_ConvoySpy");
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        RegionClear = !spy.IsAlive() && AreAllThingsInVectorDead(banditAllies) && AreAllThingsInVectorDead(convoyMembers)
            && AreAllThingsInVectorDead(phase3Guards) && AreAllThingsInVectorDead(phase3Archers)
            && AreAllThingsInVectorDead(phase1Guards) && AreAllThingsInVectorDead(phase1Archers);
        if (RegionClear)
            break;
        Game->NewScriptFrame();
    }
    if (IsActiveThreadTerminating())
        return;
    if (IsActiveThreadTerminating())
        return;
}
}