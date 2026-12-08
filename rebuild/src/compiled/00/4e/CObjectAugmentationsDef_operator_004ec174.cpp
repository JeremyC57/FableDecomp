// CObjectAugmentationsDef::operator=(const CObjectAugmentationsDef&) -- memberwise def copy: CDefClassBase::operator=, the slot counts, the particle map, EmptySlotName, two vector<long>, the two sound maps, six effect ids and the CCharString attachment point; returns *this
// Leaf: ??4CObjectAugmentationsDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EC174, length 165 bytes.
// Identity: the manifest label "CThingBuildingDef::operator=" is propagated. The body sits behind the
//   5-byte `jmp` thunk at 0x004EC16F = slot 19 of vtable 0x01243974 = CObjectAugmentationsDef
//   (rtti-vtables.tsv); the touched offsets are the PDB fields with 12-byte retail STLport containers
//   (NumberOfSlots +0x28 .. WeaponTrailAttachmentPoint +0x88).
// Callees: CDefClassBase::operator= @ 0x00431F10,
//   map<EObjectAugmentationType,CObjectAugmentationParticleSet>::operator= @ 0x004EC33E (landed CRetailTree_004ec3b1),
//   std::vector<long>::operator= @ 0x00454886 (InitialAugmentations, SlotUpgradeCosts),
//   map<EObjectAugmentationType,CDefString>::operator= @ 0x004EC219 (landed CRetailTree_004ec28c; InitSounds, LoopingSounds),
//   CCharString::operator= @ 0x0099EFB0.
// Shape: compiler-generated memberwise assignment in declaration order, scalars through eax alone
//   (size-optimised def module); the last member's address is formed with `add edi,88h` -- the natural
//   `&other.WeaponTrailAttachmentPoint` of the final call.
// Header (NFB12 vlong, account B's acctB_b12b13 line 4): engine/CObjectAugmentationsDef.h's full Ego_r / FableWin member model
//   (FABLE_RETAIL_AUGMENTATION_PARTICLES; it declares this operator=) replaces the local class and its CLongVector / CCharString stand-ins:
//   InitialAugmentations / SlotUpgradeCosts are std::vector<long> (stlport/fable_containers.h with FABLE_RETAIL_STLP_VECTOR_ASSIGN, the
//   out-of-line declaration), so both calls bind ??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z, the self of 0x00454886.
#pragma optimize("s", on)

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_AUGMENTATION_PARTICLES
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CObjectAugmentationsDef.h"

CObjectAugmentationsDef& CObjectAugmentationsDef::operator=(const CObjectAugmentationsDef& other)
{
    CDefClassBase::operator=(other);
    NumberOfSlots = other.NumberOfSlots;
    MaximumNumberOfSlots = other.MaximumNumberOfSlots;
    AugmentationParticles = other.AugmentationParticles;
    EmptySlotName = other.EmptySlotName;
    InitialAugmentations = other.InitialAugmentations;
    SlotUpgradeCosts = other.SlotUpgradeCosts;
    InitSounds = other.InitSounds;
    LoopingSounds = other.LoopingSounds;
    FireProjectileTrailEffect = other.FireProjectileTrailEffect;
    LightningProjectileTrailEffect = other.LightningProjectileTrailEffect;
    FireAndLightningProjectileTrailEffect = other.FireAndLightningProjectileTrailEffect;
    FireProjectileOnHitEffect = other.FireProjectileOnHitEffect;
    LightningProjectileOnHitEffect = other.LightningProjectileOnHitEffect;
    FireAndLightningProjectileOnHitEffect = other.FireAndLightningProjectileOnHitEffect;
    WeaponTrailAttachmentPoint = other.WeaponTrailAttachmentPoint;
    return *this;
}