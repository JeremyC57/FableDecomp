// Leaf: ??0CMaterialDef@@QAE@XZ
// CMaterialDef::CMaterialDef() -- CParentDefClassBase base, this class's vtable, five empty particle-effect vectors (inline), the blended-effects map (out of line); scalars left uninitialised
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00455CD1, length 81 bytes.
// Callees: 0x00430370 CParentDefClassBase::CParentDefClassBase, 0x0045336D std::map<long,CBlendedParticleEffectSet>::map
// The manifest label (C3DMeshMaterial) is propagated; the vtable stored is CMaterialDef's (0x012336DC). No engine
// header exists; the PDB layout is shifted down by 4 (retail base 0x3c) and its vectors are 12 bytes. The fifth
// vector starts at +0x80, past the 8-bit displacement range, so its three stores go through a `lea` base.
//
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#pragma optimize("s", on)   // the def-class module is size-optimised (disp8 `lea` bases, late argument setup)
#include "rebuild_abi.h"

template<class T> struct CRetailVector {               // VC6-era Dinkumware vector: first/last/end, no allocator state
    T* first; T* last; T* end_of_storage;
    CRetailVector() : first(0), last(0), end_of_storage(0) {}
};
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"

class CBlendedParticleEffectSet;
typedef std::map<long, CBlendedParticleEffectSet > CBlendedEffectsMap;
template <> std::map<long, CBlendedParticleEffectSet >::map();   // 0x0045336D
class CMaterialDef : public CParentDefClassBase { public:
    long                FirstHitSound;                       // +0x3c (PDB +0x40)
    long                LastHitSound;                        // +0x40
    float               OnHitRumbleLevel;                    // +0x44
    float               OnHitRumbleFalloff;                  // +0x48
    bool                DeflectAllHits;                      // +0x4c
    bool                IsDiggable;                          // +0x4d
    CRetailVector<long> SlideFootParticleEffect;             // +0x50
    CRetailVector<long> SwordHitParticleEffect;              // +0x5c
    CRetailVector<long> KnockdownHitFloorParticleEffect;     // +0x68
    CRetailVector<long> WindBlowDustEffect;                  // +0x74
    CRetailVector<long> BerserkedSwordHitParticleEffect;     // +0x80
    CBlendedEffectsMap  BlendedSwordHitEffects;              // +0x8c   sizeof == 0x98
    CMaterialDef();
    virtual ~CMaterialDef();   // 0x00455D44
};
FABLE_STATIC_ASSERT(sizeof(CMaterialDef) == 0x98);
CMaterialDef::CMaterialDef()
{
}