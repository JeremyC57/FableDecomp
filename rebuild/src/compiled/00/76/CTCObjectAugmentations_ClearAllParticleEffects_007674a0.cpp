// CTCObjectAugmentations::ClearAllParticleEffects() -- kill the projectile trail and every running / attack particle effect, then empty both particle tables
// Leaf: ?ClearAllParticleEffects@CTCObjectAugmentations@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007674A0, length 507 bytes (+ int3 padding), esp frame, plain `ret`.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / ctor @ 0x00A01B10 / dtor @ 0x00A01C10
// (CIntelligentPointer<CThing> vtable 0x01238C6C), CThing::Kill(bool) @ 0x004C9B80, vector<ParticleAndEndPoints>::operator=
// @ 0x0076B1E0, vector<AttackParticleAndEndPoints>::operator= @ 0x0076B320, and the out-of-line STLport __destroy_aux
// instantiations @ 0x0076BD70 / 0x0076BDD0 (first in ecx, last in edx, the __false_type reference pushed; manifest labels
// "_Uninit_copy" / "Vector_Assign_*" are propagated).
// Shape: the inline STLport clear() = erase(begin, end) (copy loop of zero elements, then __destroy_aux, then the finish
// store); the trail reset assigns a CIntelligentPointer(0) temporary; the kill target `v[i].GetPItem()` goes through an
// element operator-> and the vector's operator[] reads _M_start through an inline begin() (`*(begin() + n)`), which gives
// retail's `mov eax,[base] ; push 1 ; lea ecx,[edi+eax]` (raw `*(_M_start + n)` loads straight into ecx); the tag type has a
// user constructor so `FalseType()` stores nothing.
// Layout (local model, as the landed ctor 0x007673C0): retail 12-byte STLport containers, ParticleEffects +0x38,
// AttackParticleEffects +0x44, CurrentRunningAugEffect +0x50, ProjectileTrailEffect +0x65 (pack(1)); inner elements
// ParticleAndEndPoints 0x14 and AttackParticleAndEndPoints 0x18 (ParticleEffect +0x10), field names before +0x10 descriptive.
// Model (2026-12-23): the local container and class stand-ins replaced by the shared headers.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_AUGMENTATION_PARTICLES
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CThing.h"
#include "engine/CTCObjectAugmentations.h"
inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!((CThing*)p.GetPItem())->IsDead())
            return true;
    }
    return false;
}
void CTCObjectAugmentations::ClearAllParticleEffects()
{
    if (IS_THING_ALIVE(ProjectileTrailEffect)) {
        ProjectileTrailEffect->Kill(true);
        ProjectileTrailEffect = CIntelligentPointer<CThing>(0);
    }
    for (long i = 0; i < (long)CurrentRunningAugEffect.size(); ++i) {
        if (IS_THING_ALIVE(CurrentRunningAugEffect[i]))
            CurrentRunningAugEffect[i]->Kill(true);
    }
    std::vector<AttackParticleAndEndPoints>* end = AttackParticleEffects.end();
    for (std::vector<AttackParticleAndEndPoints>* it = AttackParticleEffects.begin(); it != end; ++it) {
        for (long j = 0; j < (long)it->size(); ++j) {
            if (IS_THING_ALIVE((*it)[j].ParticleEffect))
                (*it)[j].ParticleEffect->Kill(true);
        }
    }
    ParticleEffects.clear();
    AttackParticleEffects.clear();
}
