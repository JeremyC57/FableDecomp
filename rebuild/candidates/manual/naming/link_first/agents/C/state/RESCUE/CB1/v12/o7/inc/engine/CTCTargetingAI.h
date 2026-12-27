#ifndef FABLE_ENGINE_CTCTARGETINGAI_H
#define FABLE_ENGINE_CTCTARGETINGAI_H
#ifdef FABLE_RETAIL_CTCTARGETINGAI_ATTACK
// Original complete PDB records in both Ego_r and FableWin; native007f6200 layout/calls.
#include "engine/CTCTargetingBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CTCTargetingAI : public CTCTargetingBase {
public:
 static CTCBase * FABLE_FASTCALL Alloc(CThing & p0);
 static CCharString FABLE_FASTCALL StatGetClassTypeName();
 virtual CCharString GetClassTypeName() const;
 CTCTargetingAI(CTCTargetingAI const & p0);
 CTCTargetingAI(CThing & p0);
 virtual void FrameUpdate();
 virtual void BulletTimeFrameUpdate();
 virtual bool HasFrameUpdate() const;
 virtual CThingCreatureBase * GetPBestEnemyCreatureForAttack() const;
 virtual CThingCreatureBase * GetPBestCreatureForInteractionTypeWithinRangeLimit(ECreatureInteractionType p0, float p1, float p2) const;
 virtual CThingCreatureBase * GetPBestCreatureForInteractionType(ECreatureInteractionType p0) const;
 void SetScriptTargetOverride(CThingCreatureBase * p0);
 CThingCreatureBase const * GetScriptTargetOverride() const;
 bool HasScriptTargetOverride() const;
 void AddThingToNotAttack(CThing & p0);
 void ClearAllThingsToNotAttack();
 bool IsThingValidTarget(CThing const & p0) const;
 bool HasThingsToNotAttack() const;
 void UpdatePBestEnemyCreatureForAttack(bool p0);
private:
 CIntelligentPointer<CThingCreatureBase> PBestEnemyCreatureForAttack;
 CIntelligentPointer<CThingCreatureBase> PScriptTargetOverride;
 std::list<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing> > > ThingsToNotAttack;
public:
#ifndef FABLE_RETAIL_CTCTARGETINGAI_IMPLICIT_DTOR
 virtual ~CTCTargetingAI();
#else
 // Opt-in (agentNF69, row 0x004E0080): retail's ??1CTCTargetingAI@@UAE@XZ (0x004E0080) stores no vtable, the mark of VC7.1's implicit
 // destructor (as ~CTCTargetingBase 0x004DA8B7 under FABLE_RETAIL_CTCTARGETINGBASE_IMPLICIT_DTOR): the PDB-generated user declaration above is
 // left out so the destructor is the implicit one (same symbol).
#endif
 CTCTargetingAI & operator=(CTCTargetingAI const & p0);
};
FABLE_STATIC_ASSERT_AT(37, sizeof(CTCTargetingAI)==76);
#else
// CTCTargetingAI (new, chunk 765): RTTI .?AVCTCTargetingAI@@, single base CTCTargetingBase at +0 (ghidra_out/rtti_bases.tsv; engine/
// CTCTargetingBase.h, 56 bytes). Ego_r.pdb members (struct_layouts_egor.tsv, 84 bytes): PBestEnemyCreatureForAttack +0x38,
// PScriptTargetOverride +0x40 (CIntelligentPointer<CThingCreatureBase>), ThingsToNotAttack (list<CIntelligentPointer<CThing> >,
// PDB 12 bytes, retail STLport 4) +0x48: retail ClearAllThingsToNotAttack 0x007F6160 clears +0x48; sizeof 0x4C.
// Name set: ?ClearAllThingsToNotAttack@CTCTargetingAI@@QAEXXZ. No virtual overrides are declared.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCTargetingBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
class CTCTargetingAI : public CTCTargetingBase {
public:
    void ClearAllThingsToNotAttack();                                    // 0x007F6160
#ifdef FABLE_RETAIL_CTCTARGETINGAI_HASTHINGSTONOTATTACK
    // Opt-in (E1_CALLS_2, row 0x00911A00): declaration only. Both PDBs ?HasThingsToNotAttack@CTCTargetingAI@@QBE_NXZ (in the _ATTACK branch above).
    bool HasThingsToNotAttack() const;                                   // 0x007F6150
#endif
#ifdef FABLE_RETAIL_CTCTARGETINGAI_CALLED_SETSCRIPTTARGETOVERRIDE
    // Opt-in (account C, rows 0x008A03F0 and 0x008A0260, which call it, and its own row 0x008ABBA0): Ego_r.pdb / FableWin.pdb
    // ?SetScriptTargetOverride@CTCTargetingAI@@QAEXPAVCThingCreatureBase@@@Z. Declaration only.
    void SetScriptTargetOverride(CThingCreatureBase* target);            // 0x008ABBA0
#endif
#ifdef FABLE_RETAIL_CTCTARGETINGAI_CLASSTYPENAME
    // Opt-in (account C, the same rows): ?StatGetClassTypeName@CTCTargetingAI@@SI?AVCCharString@@XZ of FableWin.pdb and Ego_d.pdb (none in Ego_r.pdb), expanded at 0x008A0444. No layout change.
    static CCharString __fastcall StatGetClassTypeName() { return "CTCTargetingAI"; }
#endif
#ifdef FABLE_RETAIL_CTCTARGETINGAI_SETSCRIPTTARGETOVERRIDE
    // Opt-in (chunk 2017, row 0x00974110 CAIStateGroup_JackOfBladesBase::Summon): Ego_r.pdb / FableWin.pdb
    // ?SetScriptTargetOverride@CTCTargetingAI@@QAEXPAVCThingCreatureBase@@@Z, expanded in retail (0x00974564..0x009745A3: the
    // CIntelligentPointer<CThingCreatureBase> temporary built from the argument, SetPItem on +0x40, the temporary destroyed). Needs
    // FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN.
    void SetScriptTargetOverride(CThingCreatureBase* target) { PScriptTargetOverride = target; }
#endif
#ifdef FABLE_RETAIL_CTCTARGETINGAI_GETSCRIPTTARGETOVERRIDE
    // Opt-in (MC2_WL_1, row 0x0079FD90 CTCWillLightning::CLightningBeam::IsTargetValid): FableWin.pdb 0x026B2CE0
    // ?GetScriptTargetOverride@CTCTargetingAI@@QBEPBVCThingCreatureBase@@XZ (public const; in both PDBs' method list, the _ATTACK branch above; called from
    // ?IsTargetValid@CLightningBeam@CTCWillLightning@@QBE_NXZ at 0x026B2BE0), inline in retail: 0x0079FE45 `lea ecx,[eax+40h] ; call GetPItem`
    // on PScriptTargetOverride. Body only; no layout change.
    const CThingCreatureBase* GetScriptTargetOverride() const { return PScriptTargetOverride.Get(); }
#endif
protected:
    CIntelligentPointer<CThingCreatureBase> PBestEnemyCreatureForAttack; // +0x38
    CIntelligentPointer<CThingCreatureBase> PScriptTargetOverride;       // +0x40
    std::list<CIntelligentPointer<CThing> > ThingsToNotAttack;           // +0x48
};
FABLE_STATIC_ASSERT_AT(66, sizeof(CTCTargetingAI) == 0x4c);

#endif
#endif
