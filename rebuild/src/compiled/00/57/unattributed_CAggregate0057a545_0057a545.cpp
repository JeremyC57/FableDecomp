// CAggregate_0057a545::~CAggregate_0057a545() -- implicit destructor: members at +0xc0, +0xbc destroyed out of line, the +0 member by tail call
// Leaf: ??1CCreatureAction_PlayIntoLoopOutOfAnimation@@UAE@XZ
// Name fix (PB1, kit PB1_HDRHOME_3): self respelt from ??1CAggregate_0057a545@@QAE@XZ to the Ego_r.pdb + FableWin.pdb spelling
//   ??1CCreatureAction_PlayIntoLoopOutOfAnimation@@UAE@XZ that the landed caller(s) already bind (wrong binding: they bound a non-row pick-
//   any copy). The row emits the body from the copy owner 0x0057B783's own declarations as the pick-any COMDAT through the address-of helper
//   (rule-3 inline + address-of home); comdat_cmp IDENTICAL to 0x0057B783's copy, grade RELOCATION_MATCH.
// Cleanup: carries the copy owner's row-local model of CCreatureActionBase, CCreatureAction_PlayIntoLoopOutOfAnimation, CThingCreatureBase, CThingPlayerCreature, CPlayer, CTCHeroOnlineScoreboard, CTCHeroOpinionDeedLog, CHeroStatsDef, CGameDefinitionManager, CWorld, CMainGameComponent, CTCBase, CTCHeroStats (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
// Naming (naming wave 22, ccs): the string type is the PDB CCharString (was CMember_0099eae0); name-only.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057A545, oracle length 33 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+0xc0] ; call CCharString::~CCharString ; lea ecx,[esi+0xbc] ; call CCharString::~CCharString ; mov ecx,esi ; pop esi ; jmp CPhysicsMeshInfo::~CPhysicsMeshInfo
// Implicit (compiler-generated) destructor of a non-polymorphic aggregate: members are destroyed
// in reverse declaration order through their out-of-line destructors and the first member's
// destructor (@ 0x00693EF0) is reached by tail call. Member types are named from the destructor
// labels when unique, else by the destructor address. The manifest label (`_Dest_val<...>` /
// `~CSymbolInfo>_>`) is propagated. One of 19 bodies of this shape.
class CTCBase;
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/C3DVector.h"
class CCreatureActionBase { public:
    virtual ~CCreatureActionBase();    
    unsigned char _body[0xA4];
};
class CThingCreatureBase;
class CCreatureAction_PlayIntoLoopOutOfAnimation : public CCreatureActionBase { public:
    unsigned char _anim[0x14];
    CCharString   LoopAnimName;                       
    CCharString   OutOfAnimName;                      
    CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase& creature, const CCharString& into,
        const CCharString& loop, const CCharString& outOf, float loopTime, bool b, long c, long d);    
};
class CThingCreatureBase : public CThing { public:
    bool IsFreeToPerformAction(const CCreatureActionBase& action) const;    
    bool SetCurrentAction(const CCreatureActionBase& action);         
};
class CThingPlayerCreature : public CThingCreatureBase { public:};
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;    
};
#include "engine/CPlayerManager.h"
class CTCHeroOnlineScoreboard { public:
    enum EOnlineScoreboardActivity { };    
    void UpdateScoreForActivity(EOnlineScoreboardActivity activity, float score, bool onlyIfBetter);   
};
class CThingAICreature;
class CFaction;
#include "engine/EOpinionDeedType.h"
enum EOpinionPostDeedType { };
class CTCHeroOpinionDeedLog { public:
    long PostDeed(EOpinionDeedType type, const C3DVector& position, const CThing* thing, CThingAICreature* creature,
                  EOpinionPostDeedType postType, bool b1, bool b2, const CFaction* faction, bool b3, long l1);    
};
class CHeroStatsDef { public:
    unsigned char _pad_0x00[0x8C];
    long          MinVomitSeconds;                    
    long          MaxVomitSeconds;                    
    unsigned char _pad_0x94[0x8];
    float         DrunkennessPerVomitSecond;          
};
class CGameDefinitionManager { public:
    unsigned char  _pad_0x00[0xDC];
    CHeroStatsDef* PHeroStatsDef;                     
};
unsigned long __fastcall GFRandom(unsigned long range, unsigned long* seed);
class CWorld { public: static long __fastcall GetFrame(); };
class CMainGameComponent {
protected:
    static long ConstantFPS;                              
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }    
};
class CTCBase
{
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;    
    unsigned long* GetPWorldSeed() const;    
    const CPlayerManager& PeekPlayerManager() const;    
};
class CTCHeroStats : public CTCBase { public:
    void*         __vftable;                          
    CThing*       ParentThing;                        
    unsigned char _pad_0x008[0xE4];
    long          NumberOfVomits;                     
    unsigned char _pad_0x0f0[0xAC];
    float         Drunkenness;                        
    float         BeerReservoir;                      
    float         DrinkAffectMultiplier;              
    float         DrinkAffectMultiplierMultiplier;    
    long          FrameToVomit;                       
    long          DeedHandle;                         
    long          FrameEndVomit;                      

    const CHeroStatsDef* GetHeroStatsDef() const { return GetDefinitionManager().PHeroStatsDef; }
    void Vomit();
};

namespace {
// Destruction scaffolding (rule 3 home helper): the out-of-line destructor call makes VC7.1 emit the inline destructor's COMDAT
//   in this unit (retail 0x0057A545 is that out-of-line copy); file-local, never called.
#pragma inline_depth(0)
void DestroyOne(CCreatureAction_PlayIntoLoopOutOfAnimation* p)
{
    p->CCreatureAction_PlayIntoLoopOutOfAnimation::~CCreatureAction_PlayIntoLoopOutOfAnimation();
}
#pragma inline_depth()
}