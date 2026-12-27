#ifndef FABLE_ENGINE_CAISTATEGROUP_KIDREACTTOBLOCKAGE_H
#define FABLE_ENGINE_CAISTATEGROUP_KIDREACTTOBLOCKAGE_H
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
// Layout: both PDBs, original virtual table and native00941fc0 offsets14..2c.
#ifdef FABLE_RETAIL_CAISTATEGROUP_KIDREACTTOBLOCKAGE_ALLOC_DECLS
// Opt-in (agent BEH, 2026-12-06, row 0x00902450): the class below names CThingCreatureBase without declaring it, so the header compiles
// only after an include that does; this forward declaration (class key V, Ego_r.pdb) lets a row include it alone. Declaration only, no
// layout change.
class CThingCreatureBase;
#endif
class CAIStateGroup_KidReactToBlockage : public CAIStateGroupBase {
public:
 virtual void InitStateGroup(const CWorld&,CThingAICreature&);
 virtual bool IsRunnable();
 virtual void OnReplace();
 virtual void Update();
 static CAIStateGroupBase* FABLE_FASTCALL Alloc();
 static CCharString FABLE_FASTCALL GetName();
private:
 long LastEndState,CurrentActivationMinInterval,LastActivation,CurrentPersistMaxInterval;
 float our_radius,their_radius;
 CIntelligentPointer<CThingCreatureBase> PThingCreature;
#ifdef FABLE_RETAIL_CAISTATEGROUP_KIDREACTTOBLOCKAGE_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00902450 CAIStateGroup_KidReactToBlockage::Alloc, which tail-jumps to it): the out-of-line
    // default constructor 0x008FFC78 ??0CAIStateGroup_KidReactToBlockage@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public). Declarations only, no
    // layout change.
public:
#ifndef FABLE_RETAIL_CAISTATEGROUP_KIDREACTTOBLOCKAGE_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x008FFC78), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_KidReactToBlockage();                                   // 0x008FFC78
#endif
#endif
};
FABLE_STATIC_ASSERT_AT(19, sizeof(CAIStateGroup_KidReactToBlockage)==0x34);
#endif
