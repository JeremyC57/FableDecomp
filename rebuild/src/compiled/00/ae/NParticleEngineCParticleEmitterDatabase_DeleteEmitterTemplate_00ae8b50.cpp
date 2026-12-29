// NParticleEngine::CParticleEmitterDatabase::DeleteEmitterTemplate(long handle) -- drop the emitter template(s) registered under a handle: erase the handle's [lower_bound, upper_bound) range from the Emitters vector map (releasing their counted emitter pointers)
// Leaf: ?DeleteEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@QAEXJ@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Block->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE8B50, 82 bytes, __fastcall `ret 4`. No direct caller (an editor-side entry kept in the
//   image).
// Identity: Ego_r.pdb `?DeleteEmitterTemplate@CParticleEmitterDatabase@NParticleEngine@@QAEXJ@Z`; Emitters is
//   CVectorMap<long, CCountedPointer<NParticleEngine::CParticleEmitter>, CKeyPairCompareLess<..> > at retail +0x28 (the
//   landed ctor 0x00AE8BF0 / GetEmitterTemplate 0x00AE89E0 model).
// Callees: CVectorMap::LowerBound(const long&) 0x00AE9520, CVectorMap::UpperBound(const long&) 0x00AE95E0 (landed),
//   __copy 0x00AE9CB0 (the entries above the range moved down; manifest `_Move<pair<long,CCountedPointer<CParticleEmitter>>*>`),
//   __destroy_aux 0x00AE9D50 (the vacated tail's counted pointers released).
// Label: catalog "CVectorMap_EraseByRange" is descriptive.
// Shape: the map's inline Erase (`first = LowerBound(key); if (first != end()) m_vector.erase(first, UpperBound(key));`) over
//   STLport's inline `erase(first, last) { i = __copy_ptrs(last, _M_finish, first, __false_type()); _Destroy(i, _M_finish);
//   _M_finish = i; }`. The two bound searches are same-TU noinline bodies (their landed code), so VC7.1 knows they write
//   no memory and reuses the end pointer read after LowerBound for the copy (`mov edx,ebx`); the opaque __copy forces the
//   finish reload for _Destroy. Both tag temporaries are homed in the dead handle slot.
#define FABLE_RETAIL_CVECTORMAP_PODIUM_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_ERASEFROMKEY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DELETEEMITTERTEMPLATE
#include "engine/CParticleEmitterDatabase.h"

void NParticleEngine::CParticleEmitterDatabase::DeleteEmitterTemplate(long handle)
{
    Emitters.EraseFromKey(handle);
}
