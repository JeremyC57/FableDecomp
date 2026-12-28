// NParticleEngine::CComponentInstance::CComponentInstance() -- CBase(), this class's vtable, an empty CCountedPointer and an `active` flag
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF6550, oracle length 30 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 (landed). Vtable 0x0129F478 = NParticleEngine::CComponentInstance
// (rebuild/manifest/rtti-vtables.tsv); the manifest label "C3DMeshObject::C3DMeshObject" is a propagated
// name and is rejected (the C3DMeshObject vtable is 0x01239860, see 0x00A36E70).
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClass::CBaseClass ; xor eax,eax ; mov [esi],offset vftable ;
//                mov [esi+4],eax ; mov [esi+8],eax ; mov byte ptr [esi+0Ch],1 ; mov eax,esi ; pop esi ; ret
// Shape: the vtable store sits BEFORE the two zero stores at +4/+8. Two plain pointer members
// initialised in the mem-init list schedule after the vtable store (tried: DIFFER), so the pair is a
// sub-object with its own inline zeroing constructor -- the engine's CCountedPointer {object, count
// block}. Members from Ego_r.pdb, as in the row of ??_G 0x00AF6B90.
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy

#include "engine/CCountedPointer.h"

namespace NParticleEngine {

class CPSCBase;
class CComponentInstance : public CBaseClass {             // Ego_r.pdb, 20 bytes
public:
    CCountedPointer<CPSCBase> Component;                  // +0x04
    bool Enabled;                                         // +0x0C
    unsigned long InstanceName;                           // +0x10
    CComponentInstance();
};

CComponentInstance::CComponentInstance()
    : CBaseClass(), Component(), Enabled(true)
{
}

}
// Fidelity: scaffolding, not retail; VC7.1 expands the implicit destructor in ??_G (0x00AF6B90) only when the unit also uses it directly.
namespace {
template <class T> void DestroyDirectly(T* object) { object->T::~T(); }
template void DestroyDirectly<NParticleEngine::CComponentInstance>(NParticleEngine::CComponentInstance*);
}
