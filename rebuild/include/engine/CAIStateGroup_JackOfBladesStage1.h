#ifndef FABLE_ENGINE_CAISTATEGROUP_JACKOFBLADESSTAGE1_H
#define FABLE_ENGINE_CAISTATEGROUP_JACKOFBLADESSTAGE1_H
#include "engine/CAIStateGroup_JackOfBladesBase.h"
class C3DVector;
// Original complete Ego_r type, native base size4c and remaining original members.
#ifdef FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
class CCharString; class CAIStateGroupBase;
#endif
class CAIStateGroup_JackOfBladesStage1:public CAIStateGroup_JackOfBladesBase {
#ifdef FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
public: static CCharString FABLE_FASTCALL GetName(); static CAIStateGroupBase* FABLE_FASTCALL Alloc(); private:
#endif
#ifdef FABLE_RETAIL_JACK_STAGE1_UPDATE
public:virtual void Update();
protected:
 void PowerUpSword();
 EAIActionReturn MeleeCombat();
#endif
#ifdef FABLE_RETAIL_JACK_STAGE1_HASHITSCAUSEDRUSH
 // Opt-in (row 0x00972CC0 MeleeCombat): Ego_r.pdb / FableWin.pdb ?HasHitsCausedRush@CAIStateGroup_JackOfBladesStage1@@IAE_NXZ
 // (protected; retail 0x00972340, landed), declaration only.
protected:
 bool HasHitsCausedRush();   // 0x00972340
#endif
#ifdef FABLE_RETAIL_JACK_STAGE1_ONACTIVATE
 // Opt-in (wf20, row 0x00972990): Ego_r.pdb / FableWin.pdb ?OnActivate@CAIStateGroup_JackOfBladesStage1@@UAEXXZ (vtable 0x0128D6B4 slot 2).
public:
 virtual void OnActivate();
#endif
protected:
 bool HasAttacked;
 long ZigZagCounter;
 CIntelligentPointer<CThing> PObstruction,PShieldThing;
#ifdef FABLE_RETAIL_JACK_STAGE1_GETRUSHTOPOS_PASS26
 // Both original PDB identities, protected method; original donor02be9ff0.
 bool GetRushToPos(C3DVector& rush_to_pos);
#endif
 bool GetRushToPosForLunge(C3DVector& rush_to_pos);
#ifdef FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE1_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x009034D9 CAIStateGroup_JackOfBladesStage1::Alloc, which tail-jumps to it): the out-of-line
    // default constructor 0x00903216 ??0CAIStateGroup_JackOfBladesStage1@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public). Declarations only, no
    // layout change.
public:
    // R1: compiler-generated in Ego_r + FableWin
#ifndef FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE1_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x00903216), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_JackOfBladesStage1();                                   // 0x00903216
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE1_OVERRIDES   // opt-in (account C, 2026-12-26): the own virtual functions of the class table that the branch leaves out, names and letters of the PDBs
protected:
    virtual bool IsRunnable();                                                   // slot 11 0x00972280
public:
#endif
#endif
};
FABLE_STATIC_ASSERT_AT(30, sizeof(CAIStateGroup_JackOfBladesStage1)==0x64);
#endif
