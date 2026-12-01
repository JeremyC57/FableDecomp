// CAIStateGroup_DeedReactionRoot::OnReplace() -- after a delivered reaction to a real deed, record the deed's reaction flags and frame on the creature's reaction component and maybe give the reacting thing a tutorial (a virtual deed only remembers its id); then cancel the speech bookkeeping and stop the creature talking
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z; 004365b0: ?LowerBound@CInterfaceMap@@QBEPBUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00960760, 592 bytes. ?OnReplace@CAIStateGroup_DeedReactionRoot@@UAEXXZ (Ego_r.pdb).
// Callees: CInterfaceMap lower_bound 0x0040F020 / const 0x004365B0, CTCDeedEffects::GetDeedEffectsDef 0x006C5630,
//   CTCBase::GetWorld 0x00686A70, CWorld::GetWorldFrame 0x0049D870, CTCTutorial::IsActive 0x006CFE80 /
//   CTCWife::InitiateDivorce 0x006CEF20, CTCHero::GiveTutorialForCategory 0x006C9FA0, CAIStateGroupBase::GetWorld 0x008FCFC0,
//   ReleaseDeedSpeech 0x006FEAE0, CTCTalk::StopCurrentSpeech 0x006E2E60, CBaseIntelligentPointer::GetPItem 0x00A01B50.
// Layout: PDB state-group fields ThingReactingTo +0x14 .. DeliveredSpeech +0x35; brain creature +0x18; retail CThing
//   interface bitset +0x20, map +0x44, dead flag +0x91 bit 0; deed effects def RefCount +4, SpeechReaction +0x7c bit 7;
//   reaction component ReactionFrame +0x0c, Reacted/SpeechReacted +0x340/+0x341; world PSpeech +0x74 (all from retail operands).
// Shape: HasTC forceinline (bitset test inline); deed-effects def SpeechReaction is a bit-field so the sign test is
//   `test cl,cl; jns`; CDefPointer release is a member Release() with --RefCount; the speech release names
//   `CWorldObject* world = GetPWorld()` first so the call precedes the argument pushes.
// Leaf: ?OnReplace@CAIStateGroup_DeedReactionRoot@@UAEXXZ
// HP35 r2 (2026-12-01, RHP35-2): the row-local CThing view (HEAD's, which NF564 gave a CBaseObject base) is the shared engine/CThing.h
//   (FABLE_RETAIL_CTHING + _GETTC_EXPANDED: GetTC / PeekTC with the UsingComponents test, the out-of-line LowerBound 0x0040F020 / 0x004365B0 and the
//   end-or-greater choice; IsDead for the +0x91 bit), and the speech manager is read through engine CWorld's +0x74 member
//   (POpinionReactionManager_Data, the CCountedPointer's Data) in place of the row-local CWorldObject.
// HP35 (2026-12-01, F564-1; HP34's design): the reaction component (interface 0x4F) is engine/CTCCreatureOpinionOfHero.h (FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
//   + _GREET) as FableWin's twin 0x02C2B2A0 reads it: SetHasInteracted / SetHasGreeted (inline, +0x340 / +0x341) and ResetLastOpinionReactionFrame
//   through the header-lane opt-in FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_RESETREACTIONFRAME_INLINE (retail expands it: GetWorld 0x00686A70, then
//   CWorld::GetFrame 0x0049D870 from engine/CWorld.h). The row-local CTCDeedReaction view, CWorld and the nf88 CTCBaseWorldAccess helper
//   (RN564-1) are gone.
// NF561 (2026-11-30, NF554-1 slot-named row, slot 10 of vftable 0x0128C9C0, inherited by DeedReactionRootFromSleep 0x0128C9FC): onto
//   engine/CAIStateGroup_DeedReactionRoot.h (FABLE_RETAIL_CAISTATEGROUP_DEEDREACTIONROOT declares the public virtual OnReplace; ThingReactingTo a
//   CIntelligentPointer<const CThing>, CurrentDeedType an EOpinionDeedType); Ego_r.pdb / FableWin.pdb ?OnReplace@CAIStateGroup_DeedReactionRoot@@UAEXXZ.
//   The two stand-in callees respelled to their tabled PDB spellings: 0x006C5630 ?PeekPDeedEffectsDef@CTCHeroOpinionDeedLog@@QBE?AV?$CDefPointer@$$CBVCOpinionDeedEffectsDef@@@@W4EOpinionDeedType@@@Z
//   (interface 0x51, tabled from 0x008508B0) and 0x006FEAE0 ?LogDeedReactionPlayingSpeech@COpinionReactionManager@@QAEXW4EOpinionDeedType@@_N@Z
//   (the world's +0x74 manager, tabled from 0x00960120) through bodiless declarations (r2/r3). Was the row-local ?OnReplace@CAIStateGroup_DeedReactionRoot@@QAEXXZ.
//   The pointee base is the shared engine/CBaseObject.h (flattened, 8 bytes; CThing's +0x20 bitset unchanged).
// NF564 (2026-12-01, NF561-2 reissue): the three row-local models under PDB class names are gone: COpinionDeedEffectsDef (engine/
//   COpinionDeedEffectsDef.h; the +0x7C bit 7 test is its OnReactSetGreeted bit-field), CTCHeroOpinionDeedLog (engine/CTCHeroOpinionDeedLog.h
//   FABLE_RETAIL_CTCHEROOPINIONDEEDLOG + _DEEDS: PeekPDeedEffectsDef 0x006C5630) and COpinionReactionManager (engine/COpinionReactionManager.h
//   FABLE_RETAIL_COPINIONREACTIONMANAGER_DEEDREACTIONS: LogDeedReactionPlayingSpeech 0x006FEAE0), with the shared CDefPointer (engine/CDefPointer.h),
//   ETCInterfaceType (engine/ETCInterfaceType.h) and the retail CTCBase (FABLE_RETAIL_CTCBASE, which the deed log header includes) in place of the
//   row-local copies. The FableWin twin (0x02C2B2A0) reads the 0x4F component as CTCCreatureOpinionOfHero (SetHasInteracted, SetHasGreeted,
//   ResetLastOpinionReactionFrame); retail expands all three (the out-of-line copy is 0x006CEAE0). Leaf raw-equal to HEAD (592 bytes), 0 of 194
//   instructions differ from retail.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUP_DEEDREACTIONROOT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_DEEDREACTIONS
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_GREET
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_RESETREACTIONFRAME_INLINE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "fable_compiler.h"
class CTCBase;
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/COpinionDeedEffectsDef.h"
#include "engine/CThing.h"
class CThingCreatureBase : public CThing { public:
};
#include "engine/CWorld.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "engine/EOpinionDeedType.h"
enum EOpinionAttitudeType; enum EOpinionReactionType; class CTCOpinionSource;
#include "stlport/fable_map.h"
#include "engine/CTCHeroOpinionDeedLog.h"
struct CTCTutorial {                            // interface 0xD7 (0x006CFE80 is ?IsAttractedToHero@CTCWife@@QBE_NXZ: T3 nf303, left for its port)
    bool IsActive() const;                      // 0x006CFE80
};
// NF384: interface 0xD7 is CTCWife and 0x29 the hero: 0x006CEF20 is ?InitiateDivorce@CTCWife@@QAEXXZ (was CTCTutorial::OnDeedReactionDone),
//   0x006C9FA0 is ?GiveTutorialForCategory@CTCHero@@QAE_NW4ETutorialCategory@@_N@Z (was CTCTutorialGiver, long, void); Ego_r + FableWin.
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26   // the shared ETutorialCategory enum (Ego_d TPI 0xCE58), as 0x005EE418
#include "engine/ETutorialCategory.h"
// Naming (NF481 gen): 0x006CFE80 ?IsAttractedToHero@CTCWife@@QBE_NXZ (was ?IsActive@CTCTutorial@@QBE_NXZ, MEMBER)
class CTCWife { public:                         // interface 0xD7
    void InitiateDivorce();                     // 0x006CEF20
public: bool IsAttractedToHero(void) const;  /* NF481: PDB member added to the row's model */ };
class CTCHero { public:                         // interface 0x29
    bool GiveTutorialForCategory(ETutorialCategory category, bool force);   // 0x006C9FA0
};
class CTCTalk { public:                                // interface 0x0F
    void StopCurrentSpeech();                   // 0x006E2E60
};
#include "engine/COpinionReactionManager.h"
#include "engine/CIntelligentPointer.h"
FABLE_FORCEINLINE bool IS_THING_ALIVE(const CIntelligentPointer<const CThing>& p)
{
    if (p.Get() != 0) {
        if (!p.Get()->IsDead())
            return true;
    }
    return false;
}
class CAIBrain { public:
    unsigned char _pad00[0x18];
    CThingCreatureBase* Creature;               // +0x18
};
#include "engine/CAIStateGroup_DeedReactionRoot.h"

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3; q1: the PDB member keeps its protected / private access and a friend line gives the caller access):
//   0x00686A70 ?GetWorld@CTCBase@@IBEAAVCWorld@@XZ (was ?GetWorld@CTCDeedReaction@@QAEPAVCWorld@@XZ)
class CAIStateGroup_DeedReactionRoot;
void CAIStateGroup_DeedReactionRoot::OnReplace()
{
    if (DeliveredReaction) {
        if (!DeedIsVirtual) {
            CThingCreatureBase* creature = PBrain->Creature;
            CTCCreatureOpinionOfHero* reaction;
            creature->GetTC(TCI_CREATURE_OPINION_OF_HERO, &reaction);
            if (IS_THING_ALIVE(ThingReactingTo)) {
                const CThing* thing = ThingReactingTo.Get();
                const CTCHeroOpinionDeedLog* effects;
                thing->PeekTC(TCI_HERO_OPINION_DEED_LOG, &effects);
                CDefPointer<const COpinionDeedEffectsDef> def = effects->PeekPDeedEffectsDef(CurrentDeedType);
                reaction->SetHasInteracted();
                if (def->OnReactSetGreeted) {
                    reaction->SetHasInteracted();
                    reaction->SetHasGreeted();
                }
                reaction->ResetLastOpinionReactionFrame();
                const CThingCreatureBase* me = PBrain->Creature;
                const CTCWife* partner;
                if (me->PeekTC(TCI_WIFE, &partner) && partner->IsAttractedToHero()) {
                    CThing* target = const_cast<CThing*>(ThingReactingTo.Get());
                    CTCHero* giver;
                    if (target->GetTC(TCI_HERO, &giver)) {
                        if (giver)
                            giver->GiveTutorialForCategory(TUTORIAL_CATEGORY_FLIRTING, false);
                    }
                }
            }
        } else
            LastOpinionSourceVirtualDeedID = CurrentDeedHandle;
        if (CurrentDeedType == 0x59) {
            CThingCreatureBase* creature = PBrain->Creature;
            CTCWife* wife;
            if (creature->GetTC(TCI_WIFE, &wife)) {
                if (wife)
                    wife->InitiateDivorce();
            }
        }
    }
    if (DeliveredSpeech) {
        CWorld* world = &GetWorld();
        world->POpinionReactionManager_Data->LogDeedReactionPlayingSpeech(CurrentDeedType, false);
    }
    CThingCreatureBase* creature = PBrain->Creature;
    CTCTalk* talk;
    if (creature->GetTC(TCI_TALK, &talk))
        talk->StopCurrentSpeech();
}