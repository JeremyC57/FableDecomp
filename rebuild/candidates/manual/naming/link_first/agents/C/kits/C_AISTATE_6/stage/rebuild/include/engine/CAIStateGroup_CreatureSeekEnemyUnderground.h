#ifndef FABLE_ENGINE_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_H
#define FABLE_ENGINE_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_H
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
// Both original PDBs and complete Ego_r layout: base0x14, PEnemy0x14, RisePos0x1c, size0x28.
#ifdef FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_IDLE_BASE   // opt-in (account C, 2026-12-26; row 0x00920990): the base of Fable.exe's RTTI and of both PDBs
#include "engine/CAIStateGroup_CreatureIdleUnderground.h"
class CAIStateGroup_CreatureSeekEnemyUnderground:public CAIStateGroup_CreatureIdleUnderground {
#else
class CAIStateGroup_CreatureSeekEnemyUnderground:public CAIStateGroupBase {
#endif
protected:
 virtual void Update();
 bool IsStillRunnable(){if(IsStopping())return false;return true;}
private:
 CIntelligentPointer<const CThing> PEnemy;
 C3DVector RisePos;
#ifdef FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00902A8A CAIStateGroup_CreatureSeekEnemyUnderground::Alloc, which tail-jumps to it): the
    // out-of-line default constructor 0x0090107A ??0CAIStateGroup_CreatureSeekEnemyUnderground@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public)
    // and the static factory ?Alloc@CAIStateGroup_CreatureSeekEnemyUnderground@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb).
    // Declarations only, no layout change.
public:
    // R1: compiler-generated in Ego_r + FableWin
#ifndef FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x0090107A), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_CreatureSeekEnemyUnderground();                         // 0x0090107A
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_OVERRIDES   // opt-in (account C, 2026-12-26): the own virtual functions of the class table that the branch leaves out, names and letters of the PDBs
public:
    virtual void OnActivate();                                                   // slot 2  0x00920990
    virtual void OnReplace();                                                    // slot 10 0x00920DC0
protected:
    virtual bool IsRunnable();                                                   // slot 11 0x009207A0
public:
#endif
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CAIStateGroup_CreatureSeekEnemyUnderground)==0x28);
#endif
