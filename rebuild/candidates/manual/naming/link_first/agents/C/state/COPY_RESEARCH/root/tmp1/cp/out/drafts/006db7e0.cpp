// CTCHeroExperience::~CTCHeroExperience() -- the implicit (compiler-generated) destructor: release the three def pointers, destroy the
//   attack-history list, free the spent-on-stats vector, destroy the pickup list, free the trainable-level and stat-experience vectors, ~CTCBase
// Leaf: ??1CTCHeroExperience@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DB7E0, 147 bytes, tail `jmp` to ~CTCBase 0x00686830; no vtable store (an implicit destructor's).
//   Only caller: the scalar deleting destructor 0x006DB7C0, slot 0 of the CTCHeroExperience vtable 0x0125F6C4 (rtti-vtables.tsv).
// Names: Ego_r.pdb / FableWin.pdb ??1CTCHeroExperience@@UAE@XZ; both PDBs' type records mark it `public virtual compiler-generated`
//   (LF_ONEMETHOD ~CTCHeroExperience in the CTCHeroExperience field lists). Unchanged self; the landed leaf was truncated (`??1CTCHeroExperience`).
// Callees (the implicit member destructors, reverse declaration order): CDefPointer<const T>::~CDefPointer inline x3 (`dec [ecx+4] ; jne ;
//   call [vt+4]`, then zero), std::_List_base<pair<EDamageAttribute,long> >::~_List_base 0x006DA9A0 (AttackHistory +0x50), the inline
//   ~vector<long> (`if (start) free(start)`, free 0x00BFEA14), std::_List_base<pair<long,long> >::~_List_base 0x0053C965 (Pickups +0x40),
//   CTCBase::~CTCBase 0x00686830.
// Port (agent DEF32): was a row-local model (CDefPointer / CRetailVector / made-up CPickupList and CAttackHistoryList with
//   ??1CPickupList@@QAE@XZ / ??1CAttackHistoryList@@QAE@XZ, a __declspec(novtable) local class). Retail's form: the destructor is not
//   declared (FABLE_RETAIL_CTCHEROEXPERIENCE_CTOR_IMPLICIT_DTOR) and is emitted as an implicit COMDAT by the TU that defines the
//   constructor (as tc_hero_experience.obj; the landed CTCAIScratchpad 0x007ADAA0 / CTCBoss 0x007AFF70 implicit-dtor form, here with
//   retail's own ctor body, which also matches 0x006D7170). Members: engine/CTCHeroExperience.h FABLE_RETAIL_CTCHEROEXPERIENCE_MEMBER_TYPES.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_DEFPOINTERS
#define FABLE_RETAIL_HUD_STAMINA_PASS30
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_MEMBER_TYPES
#define FABLE_RETAIL_CTCHEROEXPERIENCE_CTOR_IMPLICIT_DTOR
#include "engine/ETCInterfaceType.h"
#include "engine/CHeroStatsDef.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCHeroExperience.h"

namespace std { template<> _List_base<pair<long,long>,allocator<pair<long,long> > >::~_List_base(); }   // 0x0053C965, declared only: retail calls it (size code of another unit)

CTCHeroExperience::CTCHeroExperience(CThing& parent)
    : CTCBase(parent),
      FishingLevel(1),
      TotalExperiencePoints(0),
      ExperiencePointsAvailableToSpend(0),
      StatExperiencePoints(3, 0L),
      TrainableStatLevels(10, 0L),
      ExperienceMultiplierParam(0.0f),
      LastExperienceMultiplierParam(0.0f),
      ExperienceAttenuationTimer(0),
      AbleToGainExperience(true),
      ExperienceSpentOnStats(10, 0L)
{
    PHeroStatsDef = GetDefinitionManager().GetPHeroStatsDef();
}
