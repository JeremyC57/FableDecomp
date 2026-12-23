// CTCObjectAugmentations::CopyAugmentationDataFromThing(const CThing& thing) -- when the thing has an augmentations component, clear this one's particle lists and slots, copy the other component's slot defs, then re-attach the particles and refresh the particle morphs
// Leaf: ?CopyAugmentationDataFromThing@CTCObjectAugmentations@@QAEXABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00768210, length 256 bytes (thiscall, `ret 4`; 0xFC bytes + int3 pad).
// Identity: Ego_r.pdb ?CopyAugmentationDataFromThing@CTCObjectAugmentations@@QAEXABVCThing@@@Z; the catalog label
//   "CTCObjectAugmentations_InitAbilitySlot" is descriptive. Callers: CTCWeapon::SetProjectileWeaponLoaded 0x005DAC50
//   and NThingShot::CTCShotDefinitionBase::Init 0x007BF790 (the shot copies its launcher's augmentations).
// Callees: CInterfaceMap::LowerBound const 0x004365B0 (the inline PeekTC, interface 0xBF = CTCObjectAugmentations, the
//   sign bit of the bitset dword +0x34); ParticleEffects.clear(): __copy 0x0076BA70 (element operator= 0x0076B1E0) and
//   __destroy_aux 0x0076BD70; AttackParticleEffects.clear(): __copy 0x0076BAC0 and __destroy_aux 0x0076BDD0;
//   Augmentations.clear(): __copy 0x0071FA60 and __destroy_aux 0x005B26E9; Augmentations.reserve 0x00721240;
//   copy(first, last, back_inserter(Augmentations)) -> __copy 0x00721F70 (back_insert_iterator returned through the
//   hidden pointer); AttachAugmentationParticles 0x007677E0; SetupAugmentationSounds 0x00766C00
//   (the catalog's "UpdateParticleMorphs" label; graded at 0x00766C00 in this chunk).
// Layout: retail CThing interface bitset +0x20, interface map +0x44; CTCObjectAugmentations (Ego_r.pdb order, STLport
//   12-byte vectors and maps): Augmentations +0x14, InitSounds +0x20, LoopingSounds +0x2C, ParticleEffects +0x38,
//   AttackParticleEffects +0x44.
// Shape: `if (thing.PeekTC(&other)) { ParticleEffects.clear(); AttackParticleEffects.clear(); Augmentations.clear();
//   Augmentations.reserve(other->Augmentations.size()); std::copy(other->Augmentations.begin(), ..end(),
//   std::back_inserter(Augmentations)); AttachAugmentationParticles(); SetupAugmentationSounds(); }` -- STLport clear() =
//   erase(begin(), end()) (`__copy_ptrs(last, finish, first)` then `_Destroy(i, finish)`); the tag-taking helpers carry
//   same-TU `__declspec(noinline)` bodies that never read their tags, so VC7.1 homes the interface key, every tag and
//   the discarded inserter on the dead `thing` slot.
#define FABLE_RETAIL_AUGMENTATION_PARTICLES
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThingBaseDef.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/CTCObjectAugmentations.h"
#include "engine/CTCHeroMorph_SerialiseOwners.h"

// Retail calls these three range destructions and expands the one over ParticleAndEndPoints inside them: explicit instances of the shared body, as the
// shared CTCObjectAugmentations.h does it for ~vector<ParticleAndEndPoints>.
#ifdef _MSC_VER
template __declspec(noinline) void FABLE_FASTCALL std::__destroy_aux<std::vector<ParticleAndEndPoints>*>(std::vector<ParticleAndEndPoints>*, std::vector<ParticleAndEndPoints>*, const std::__false_type&);
template __declspec(noinline) void FABLE_FASTCALL std::__destroy_aux<std::vector<AttackParticleAndEndPoints>*>(std::vector<AttackParticleAndEndPoints>*, std::vector<AttackParticleAndEndPoints>*, const std::__false_type&);
#endif

void CTCObjectAugmentations::CopyAugmentationDataFromThing(const CThing& thing)
{
    const CTCObjectAugmentations* other;
    if (thing.PeekTC(TCI_OBJECT_AUGMENTATIONS, &other)) {
        ParticleEffects.clear();
        AttackParticleEffects.clear();
        Augmentations.clear();
        Augmentations.reserve(other->Augmentations.size());
        std::copy(other->Augmentations.begin(), other->Augmentations.end(), std::back_inserter(Augmentations));
        AttachAugmentationParticles();
        SetupAugmentationSounds();
    }
}
