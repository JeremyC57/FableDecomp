#ifndef FABLE_ENGINE_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_H
#define FABLE_ENGINE_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_H
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
// Both original PDBs and complete Ego_r layout: base0x14, PEnemy0x14, RisePos0x1c, size0x28.
class CAIStateGroup_CreatureSeekEnemyUnderground:public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual void Update();
    virtual bool IsRunnable();
public:
    virtual void OnActivate();
    virtual void OnReplace();

protected:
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
    CAIStateGroup_CreatureSeekEnemyUnderground();                         // 0x0090107A
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CAIStateGroup_CreatureSeekEnemyUnderground)==0x28);
#endif
