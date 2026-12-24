// NScript::CQ_BanditCampBossBattleScript::CAssassin3::Init() -- the thing has no information, joins FACTION_HERO and is not pushable by the hero
// Leaf: ?Init@CAssassin3@CQ_BanditCampBossBattleScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountBlock (= CCPPointerInfo) members References->RefCount are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00d060b0, 120 bytes, thiscall, plain `ret` (virtual, entity vtable slot 2).
// Identity (proven): the Alloc 0x00D05FE0 that stores the entity vtable 0x012C8D84 is registered by CQ_BanditCampBossBattleScript's Main under the binding name "Assassin3" (0x00D03AFD..0x00D03B24) -- Ego_r.pdb's ?Alloc@CAssassin3@CQ_BanditCampBossBattleScript@NScript@@; entity vtable slot 2 is Init (Ego_r.pdb `?Init@<entity>@<quest>@NScript@@EAEXXZ`, private virtual).
// Callees: CGameScriptInterface (ghidra_out/cgsi_slots_aligned.tsv) slots 360 SetThingHasInformation(const CScriptThing&,
//   bool, bool, bool) (+0x5a0), 601 EntitySetInFaction(const CScriptThing&, const CCharString&) (+0x964) and 844
//   SetIsPushableByHero(CScriptThing, bool) (+0xd30); CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0
//   ("FACTION_HERO" 0x0126C3A4).
// Shape (family L138): the by-value CScriptThing argument is the inline copy (CBaseClass vtable 0x01231710, then
//   CScriptThing's 0x01238C8C, PImp copied with the count bumped) built in the outgoing argument area.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18 (as the landed entity scripts).
class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them inline or implicit): defined inline after the header.
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
namespace NScript {
class CQ_BanditCampBossBattleScript { public:
    struct CAssassin3 {                                      // entity vtable 0x012C8D84
        CGameScriptInterface* Game;                     // +0x04
        CScriptThing          Me;                       // +0x08
        CQ_BanditCampBossBattleScript* ParentClass;     // +0x14
        void*                 PMasterData;              // +0x18
        virtual void v0();
        virtual void Main();
    private:
        virtual void Init();                            // slot 2
    };
};
void CQ_BanditCampBossBattleScript::CAssassin3::Init()
{
    Game->SetThingHasInformation(Me, false, true, false);
    Game->EntitySetInFaction(Me, "FACTION_HERO");
    Game->SetIsPushableByHero(Me, false);
}
}