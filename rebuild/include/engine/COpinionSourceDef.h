#ifndef FABLE_ENGINE_COPINIONSOURCEDEF_H
#define FABLE_ENGINE_COPINIONSOURCEDEF_H
// COpinionSourceDef (new shared header): RTTI .?AVCOpinionSourceDef@@ : CParentDefClassBase (rtti_bases.tsv), vtable 0x01233FF4. The model of
// the landed constructor 0x00456FFE on the shared containers: Ego_r.pdb members at the retail offsets (12-byte STLport maps), size 0xC8 =
// GetSizeofClass 0x00457028. The destructor is implicit (compiler-generated in Ego_r.pdb and FableWin.pdb): out of line in retail at
// 0x0045704A, deleting destructor 0x0045702E. COpinionSet comes from engine/CTCCreatureOpinionOfHero.h.
#if !defined(FABLE_RETAIL_DEF_CLASS_BASE) || !defined(FABLE_RETAIL_CTCCREATUREOPINIONOFHERO) || !defined(FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE) || !defined(FABLE_RETAIL_OPINION_REACTION_MASK_PASS29)
#error engine/COpinionSourceDef.h needs FABLE_RETAIL_DEF_CLASS_BASE, FABLE_RETAIL_CTCCREATUREOPINIONOFHERO, .._SERIALISE and FABLE_RETAIL_OPINION_REACTION_MASK_PASS29
#endif
#include "engine/CParentDefClassBase.h"
#include "engine/EOpinion.h"
#include "engine/EOpinionReactionType.h"
#include "stlport/fable_map.h"
#include "engine/CTCCreatureOpinionOfHero.h"
class CPersistContext;
class COpinionSourceDef : public CParentDefClassBase {
public:
#ifndef FABLE_RETAIL_COPINIONSOURCEDEF_IMPLICIT_CTOR   // opt-in (account C, 2026-12-27, row 0x00456FFE): both PDBs mark the constructor compiler-generated; the switch leaves the declaration out
    COpinionSourceDef();                                                       // 0x00456FFE
#endif
    virtual void Transfer(CPersistContext&);                                   // 0x0045F178
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();                                    // 0x00457028
    std::map<EOpinion, float>                 ProducedOpinion;                 // +0x3C
    bool                                      AlwaysAwareOf;                   // +0x48
    bool                                      UnknownThreatSource;             // +0x49
    bool                                      ReactNonstop;                    // +0x4A
    bool                                      ReactToSelfPermitted;            // +0x4B
    bool                                      ReactionFlagDefault;             // +0x4C
    std::map<EOpinionReactionType, bool>      ReactionFlag;                    // +0x50
    bool                                      UseNavLineOfSight;               // +0x5C
    bool                                      WitnessesWillNotAttack;          // +0x5D
    bool                                      WitnessesWillOverrideFactionEnemy;   // +0x5E
    bool                                      BypassesPersonality;             // +0x5F
    bool                                      RelativeEffect;                  // +0x60
    long                                      RestrictToFactionAndAllies;      // +0x64
    bool                                      RestrictToFactionIsReversed;     // +0x68
    COpinionSet                               OpinionProduced;                 // +0x6C
    bool                                      ReactionFlags[79];               // +0x78
};
FABLE_STATIC_ASSERT_AT(39, sizeof(COpinionSourceDef) == 0xC8);
#endif
