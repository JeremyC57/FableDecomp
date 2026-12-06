#ifndef FABLE_ENGINE_COPINIONREACTIONMANAGERDEF_H
#define FABLE_ENGINE_COPINIONREACTIONMANAGERDEF_H
#ifdef FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CParentDefClassBase.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/EOpinionReactionType.h"
#include "engine/EOpinionTargetingConditionType.h"
#include "engine/CReactionFrequencyTraitsArray.h"
#include "stlport/fable_map.h"
class CReactionMatch;
class CBlurredAttitudesDef;
// Both original type records supply these members. Retail addresses Matches and FrequencyTraits at +A8 and +324.
class COpinionReactionManagerDef : public CParentDefClassBase {
public:
    std::vector<CBlurredAttitudesDef> AttitudeBlur;
    std::map<EOpinionReactionType,EOpinionAttitudeType> AttitudeCondition;
    std::map<EOpinionReactionType,EOpinionTargetingConditionType> TargetingCondition;
    std::map<EOpinionReactionType,float> PreReactionDelay;
    std::map<EOpinionAttitudeType,float> ToleranceToBeingHit;
    std::map<EOpinionReactionType,bool> BlockFurtherReactions, AllowSpeechOnNonPureAISpeaker, AllowWhileCarrying, AllowWhileFollowingPlayer;
    std::list<CReactionMatch*> Matches;
    CReactionFrequencyTraitsArray FrequencyTraitsArray;
    CReactionFrequencyTraits** FrequencyTraits;
    CReactionFrequencyTraits** FrequencyTraitsHigh;
#ifdef FABLE_RETAIL_COPINIONREACTIONMANAGERDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x0044C2E8 COpinionReactionManagerDef::Alloc): the static allocator ?Alloc@COpinionReactionManagerDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_COPINIONREACTIONMANAGERDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0044C2E8 COpinionReactionManagerDef::Alloc): declarations only, no layout change.
    // ??0COpinionReactionManagerDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00679560; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records list this default ctor as user-declared (not compiler-generated), as declared here.
    // CDefClassBase pure-virtual overrides that both PDBs' COpinionReactionManagerDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@COpinionReactionManagerDef@@UAEXAAVCPersistContext@@@Z 0x00679740 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@COpinionReactionManagerDef@@UAEXPBVCDefClassBase@@@Z 0x0067CE40 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@COpinionReactionManagerDef@@UAEKXZ 0x0067C3B0 (Ego_r.pdb + FableWin.pdb)
public:
    COpinionReactionManagerDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_COPINIONREACTIONMANAGERDEF_DTOR_DECL
    // Opt-in (agent DEF12, 2026-12-06, row 0x00679560): declaration only, no layout change. Both PDBs mark ~COpinionReactionManagerDef user-declared
    // (public virtual); out of line at 0x00678460 (landed row, Leaf ??1COpinionReactionManagerDef@@UAE@XZ), called by retail ??_G 0x0067C570.
public:
    virtual ~COpinionReactionManagerDef();                               // 0x00678460
#endif
};
FABLE_STATIC_ASSERT_AT(905,offsetof(COpinionReactionManagerDef,Matches)==0xa8);
FABLE_STATIC_ASSERT_AT(906,offsetof(COpinionReactionManagerDef,FrequencyTraits)==0x324);
#endif
#endif
