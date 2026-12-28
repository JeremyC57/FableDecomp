// CTCHeroExperience::CTCHeroExperience(CThing& parent) -- hero-experience component ctor: fishing level 1, zero experience, the three per-stat
//   vectors (3, 10 and 10 zeroed longs), the pickup and attack-history lists, null def pointers, then the hero-stats def from the definition manager
// Leaf: ??0CTCHeroExperience@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D7170, 344 bytes incl. padding (`ret 4`). Vtable 0x0125F6C4.
// Names: Ego_r.pdb / FableWin.pdb ??0CTCHeroExperience@@QAE@AAVCThing@@@Z (public, user-declared). Unchanged self.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, malloc 0x00BFEA0E (the STLport vector buffers and list head nodes),
//   CTCBase::GetDefinitionManager 0x006869D0, the def's virtual slot 1 (release of the by-value temporary).
// Port (agent DEF32): was a row-local model (CRetailVector / CRetailList / CDefBase stand-ins, local CTCHeroExperience and
//   CGameDefinitionManager). Now the shared headers: engine/CTCHeroExperience.h FABLE_RETAIL_CTCHEROEXPERIENCE_MEMBER_TYPES (every member
//   with its Ego_r.pdb type on the retail STLport containers) + FABLE_RETAIL_CTCHEROEXPERIENCE_CTOR_IMPLICIT_DTOR (this ctor declared;
//   ~CTCHeroExperience compiler-generated as both PDBs' type records mark it), engine/CGameDefinitionManager.h DEFPOINTERS +
//   HUD_STAMINA_PASS30 (FableWin.pdb GetPHeroStatsDef, +0xDC). The vectors are the STLport fill constructor vector(n, value) (the
//   _Vector_base allocation and the unrolled fill_n expanded here; agent DEF33: the same leaf bytes as vector(size_type), but the COMDAT
//   this TU then emits, vector<long>(n, const long&, alloc), is byte-identical to retail 0x00512630, which precedes this object and is
//   vector<long> by its typed caller CTCInventoryAbilities::CTCInventoryAbilities (0x005F3C33 on Ego_r ExperienceSpentOnAbilities), while a
//   vector(size_type) form emits a 98-byte vector<long>(n) matching no retail body at its bound address 0x00D38F30 (58 bytes, a later
//   object); RULINGS_NEEDED R33-1), the lists STLport list(). This TU is retail's tc_hero_experience.obj shape: defining the ctor emits the vtable, the
//   ??_G 0x006DB7C0 and the implicit ~CTCHeroExperience 0x006DB7E0 (one unit with that row and its ~_List_base 0x006DA9A0).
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
