// Leaf: ?Main@CFH_Villager@CQ_FireHeartScript@NScript@@EAEXXZ
// Flags:
// NScript::CQ_FireHeartScript::CFH_Villager::Main() -- a Fire Heart prisoner villager: leave at once if the hero already hit his group; otherwise take scripted control and, until the mission succeeds or his group is hit, mark his group when the hero hits him (plain hit, or a special ability other than 14), make his "_COMMENT_NEW" remark when the quest asks for it, and answer a talk with a paused "_ON_TALK" movie; when his group was hit run to the escape marker and fade out there (or vanish when he did not get within 16 units)
// Leaf: ?Main@CFH_Villager@CQ_FireHeartScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D37530, 1783 bytes (+ int3 padding), plain `ret`; entity-script vtable slot 1 (Main).
// Callees: CBaseIntelligentPointer ctor 0x0099A380 / dtor 0x0099A430, CBaseClass dtor 0x0099A2E0, scripted-thing handle IsValid
//   0x00CD23B9 / Release 0x00CD2770 / GetScriptThing 0x007E7490 / Speak 0x007E7390 / IsPerformingScriptTask 0x007E7450 /
//   MoveToPosition 0x007E72F0 / dtor 0x007E74D0, movie PImp dtor 0x006E7AB0 / out-of-line dtor 0x006E7B80, IsActiveThreadTerminating
//   0x00F35B30, GFIntToCharString 0x0099F830, operator+ 0x0099F690 / 0x0099F600, CCharString 0x0099EBF0 / 0x0099EAE0 / 0x0099E4C0,
//   GetSquaredDistanceBetweenThings 0x00CBE583, FadeOutAndKillEntity 0x00CBE716, operator delete 0x00BFE9BC; GameCalls slots 7, 8, 70,
//   108 RemoveThing, 264, 364-366, 370, 379; CScriptThing slots 6, 21, 27, 41, 42.
// Layout: Ego_r.pdb CFH_Villager (32 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (CQ_FireHeartScript),
//   PMasterData +0x18, MyID +0x1c. The parent's retail offsets do not follow the PDB (its maps/vectors are smaller in retail):
//   MissionSucceeded +0x49 (PDB +0x5d), the two "hero hit villagers" group flags +0x97/+0x98, the per-villager speak flags
//   (first word of a container) +0xec and the escape-marker CScriptThing +0x18c are taken from the code; names from the PDB.
// Naming wave 35: identity reg 00d35403 "FH_Villager" in 00d35090; Alloc 00d373d0; vtable 012cd01c slot 1; PDB ?Main@CFH_Villager@CQ_FireHeartScript@NScript@@; refs=1; was under-qualified CFH_Villager::Main (wave3/labels_alloc.tsv); PDB ?Main@CFH_Villager@CQ_FireHeartScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CFH_Villager@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_FireHeartScript moved into NScript); same bytes.
#include "fable_compiler.h"
enum EHeroAbility { HERO_ABILITY_NONE };
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
    operator const char*() const;                      // 0x0099E4C0
};
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
class CCPPointerInfo { public:
    long RefCount;
    void (__fastcall* DeleteFunc)(void* data);
    void* Data;
};
template <class T> class CCountedPointer { public:
    T*              Data;
    CCPPointerInfo* Info;
    CCountedPointer() : Data(0), Info(0) {}
    CCountedPointer(const CCountedPointer& other) : Data(other.Data), Info(other.Info) { if (Info) ++Info->RefCount; }
    FABLE_FORCEINLINE ~CCountedPointer()
    {
        if (Info) {
            --Info->RefCount;
            if (Info->RefCount == 0) {
                Info->DeleteFunc(Info->Data);
                delete Info;
            }
        }
        Data = 0;
        Info = 0;
    }
};
struct CScriptThingImpl;
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
#include "engine/C3DVector.h"
#include "engine/fable_slot_types.h"
class CScriptThing : public CBaseClass { public:                           // vtable 0x01238C8C, 12 bytes
    
#define FABLE_SLOT_FIRST 1
#define FABLE_SLOT_LAST 78
#include "engine/CScriptThingSlots.h"
    CCountedPointer<CScriptThingImpl> PImp;             // +0x04
    CScriptThing(const CScriptThing& other);            // 0x004ABE90
    struct InlineCopy { };                              // tag: the inline copy retail expands at by-value call sites
    CScriptThing(const CScriptThing& other, InlineCopy) : CBaseClass(), PImp(other.PImp) { }
    ~CScriptThing() { }                                 // out-of-line copy 0x004AA840
};
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/CScriptGameResourceObjectBase.h"
enum ETextGroupSelectionMethod { TEXT_GROUP_SELECTION_RANDOM };
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };
enum EScriptEntityMoveType { };
class CScriptGameResourceObjectScriptedThingBase : public CScriptGameResourceObjectBase { public:   // vtable 0x0127094C, 0x10 bytes
    CCountedPointer<void> PImp;                         // +0x08 Data, +0x0c Info
    CScriptGameResourceObjectScriptedThingBase() { }
    // implicit destructor; out-of-line copy 0x007E74D0
#define FABLE_SLOT_FIRST 1
#define FABLE_SLOT_LAST 29
#include "engine/CScriptGameResourceObjectScriptedThingBaseSlots.h"

    bool IsValid() const;                                 // 0x00CD23B9
    void Release();                                     // 0x00CD2770
};
struct CMovieImpPointer {
    void* Data;
    void* Info;
    ~CMovieImpPointer();                                // 0x006E7AB0
};
struct CMovieStorage { void* Words[4]; };              // raw frame storage of one movie handle (0x10 bytes)
inline void* operator new(unsigned int, void* where) { return where; }   // placement form: the handle is destroyed by hand
#include "engine/CScriptGameResourceObjectMovieBase.h"
FABLE_FORCEINLINE void DestroyMembers(CScriptGameResourceObjectMovieBase& movie)
{
    reinterpret_cast<CMovieImpPointer*>(&movie.PImp)->~CMovieImpPointer();
    movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();
}
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
CCharString __fastcall GFIntToCharString(long value);                   // 0x0099F830
CCharString __fastcall operator+(const char* left, const CCharString& right);   // 0x0099F690
CCharString __fastcall operator+(const CCharString& left, const char* right);   // 0x0099F600
float __fastcall GetSquaredDistanceBetweenThings(const CScriptThing& a, const CScriptThing& b);   // 0x00CBE583
void __fastcall FadeOutAndKillEntity(const CScriptThing& thing, float seconds, bool kill, bool removeOnFade);   // Naming NF194 (q6466 / q6518): Ego_r / FableWin ?FadeOutAndKillEntity@@YIXABVCScriptThing@@M_N1@Z (engine/fable_script_fade.h order)   // 0x00CBE716
namespace NScript {
class CQ_FireHeartScript {
public:
    unsigned char _pad0[0x49];
    bool MissionSucceeded;                              // +0x49
    unsigned char _pad1[0x97 - 0x4a];
    bool HasHeroHitVillagersGroupOne;                   // +0x97
    bool HasHeroHitVillagersGroupTwo;                   // +0x98
    unsigned char _pad2[0xec - 0x99];
    bool* ShouldVillagerSpeak;                          // +0xec (container start)
    unsigned char _pad3[0x18c - 0xf0];
    CScriptThing VillagerEscapeMarker;                  // +0x18c
public:
    class CFH_Villager;              // the entity class below (naming wave 35)
};
}
using NScript::CQ_FireHeartScript;
class CEntityScriptBase { public:
    virtual void e00();
    CGameScriptInterface* Game;                         // +0x04
    CScriptThing          Me;                           // +0x08
    bool IsActiveThreadTerminating() const;             // 0x00F35B30
};
namespace NScript {
class CQ_FireHeartScript::CFH_Villager : public CEntityScriptBase {
public:
    CQ_FireHeartScript*  ParentClass;                   // +0x14
    void*                PMasterData;                   // +0x18
    long                 MyID;                          // +0x1c
private:
    virtual void Main();                          // PDB ?Main@CFH_Villager@CQ_FireHeartScript@NScript@@EAEXXZ
};
}

void NScript::CQ_FireHeartScript::CFH_Villager::Main()
{
    if ((MyID < 3 && ParentClass->HasHeroHitVillagersGroupOne) || (MyID >= 3 && ParentClass->HasHeroHitVillagersGroupTwo)) {
        if (IsActiveThreadTerminating())
            return;
        Game->RemoveThing(Me, false, true);
        return;
    }
    CScriptGameResourceObjectScriptedThingBase villager;
    if (villager.IsValid())
        villager.Release();
    while (!Game->StartScriptingEntity(Me, villager, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!ParentClass->MissionSucceeded) {
        if (MyID < 3) {
            if (ParentClass->HasHeroHitVillagersGroupOne)
                break;
        } else if (ParentClass->HasHeroHitVillagersGroupTwo)
            break;
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
            || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                && !Me.MsgIsHitBySpecialAbilityFrom((EHeroAbility)14, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return;
            if (MyID < 3) {
                if (IsActiveThreadTerminating())
                    return;
                ParentClass->HasHeroHitVillagersGroupOne = true;
            } else {
                if (IsActiveThreadTerminating())
                    return;
                ParentClass->HasHeroHitVillagersGroupTwo = true;
            }
        } else if (ParentClass->ShouldVillagerSpeak[MyID]) {
            if (IsActiveThreadTerminating())
                return;
            CCharString line = "TEXT_QST_B01_VILLAGER" + GFIntToCharString(MyID) + "_COMMENT_NEW";
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            Game->AddLineToConversation(conversation, line, false, Me, Game->GetHero());
            ParentClass->ShouldVillagerSpeak[MyID] = false;
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating())
                return;
            CMovieStorage movieStorage;
            CScriptGameResourceObjectMovieBase& movie = *new (&movieStorage) CScriptGameResourceObjectMovieBase;
            Game->StartMovieSequence("", movie);
            CGameScriptInterface* game = Game;
            game->PauseAllNonScriptedEntities(true);
            bool alive = Game->GetHealth(villager.GetScriptThing()) > 0.0f;
            if (alive) {
                villager.Speak(Game->GetHero(), "TEXT_QST_B01_VILLAGER" + GFIntToCharString(MyID) + "_ON_TALK", (ETextGroupSelectionMethod)2, false, true, false);
                while (villager.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) {
                        game->PauseAllNonScriptedEntities(false);
                        DestroyMembers(movie);
                        return;
                    }
                }
                if (IsActiveThreadTerminating()) {
                    game->PauseAllNonScriptedEntities(false);
                    movie.CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase();
                    return;
                }
            }
            game->PauseAllNonScriptedEntities(false);
            DestroyMembers(movie);
        }
    }
    if (IsActiveThreadTerminating())
        return;
    if ((MyID < 3 && ParentClass->HasHeroHitVillagersGroupOne) || (MyID >= 3 && ParentClass->HasHeroHitVillagersGroupTwo)) {
        if (IsActiveThreadTerminating())
            return;
        villager.MoveToPosition(ParentClass->VillagerEscapeMarker.GetPos(), 1.0f, (EScriptEntityMoveType)1, false, true);
        while (!villager.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        while (villager.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        if (GetSquaredDistanceBetweenThings(Me, ParentClass->VillagerEscapeMarker) <= 16.0f) {
            if (IsActiveThreadTerminating())
                return;
            FadeOutAndKillEntity(Me, 2.5f, true, true);
            return;
        }
    }
    Game->RemoveThing(Me, false, true);
}