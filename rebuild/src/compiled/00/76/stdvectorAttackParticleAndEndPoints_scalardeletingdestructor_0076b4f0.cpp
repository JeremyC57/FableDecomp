// std::vector<AttackParticleAndEndPoints>::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the inline destructor destroys the AttackParticleAndEndPoints range of its vector through the out-of-line __destroy_aux and frees the storage, then the object is freed when bit 0 of the flags is set
// Leaf: ??_G?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076B4F0, 55 bytes (+ int3 padding to 64), thiscall `ret 4`, returns this.
// Identity (proven): std::vector<AttackParticleAndEndPoints>::`scalar deleting destructor'; evidence: its callee 0x0076A2A0 destroys 0x18-byte elements: ~CBaseIntelligentPointer 0x00A01C10 at +0x10 then ~CCharString 0x0099EAE0 at +0x4 and +0x0 -- Ego_r.pdb AttackParticleAndEndPoints (24 bytes, CIntelligentPointer<CThing> ParticleEffect +0x10 after a 16-byte head); its callers are CTCObjectAugmentations::AttachAugmentationParticles 0x007677E0 and this TU's vector helpers, and Ego_r.pdb CTCObjectAugmentations::AttackParticleEffects is vector<vector<AttackParticleAndEndPoints> >; FableWin.pdb names ??_G?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@std@@QAEPAXI@Z
// Label: the manifest's "Vector_Destroy_QPersistInfo" is propagated (family H064: six deleting destructors that differ only in the
//   __destroy_aux they call; retail has no identical-code folding, so each address is one class's COMDAT). No call or
//   data reference reaches this address: VC7.1 emits the ??_G COMDAT for every `delete p` and explicit `p->~T()` of a
//   class with a destructor (checked with a two-line probe), inlines it at the site, and the retail link kept it.
// Callees: std::__destroy_aux<AttackParticleAndEndPoints*> @ 0x0076A2A0 (`__fastcall` first/last, the empty __false_type tag by reference,
//   homed on the flags argument's slot: `lea eax,[esp+8]`), free 0x00BFEA14 (the null-tested
//   ~_Vector_base deallocate), operator delete 0x00BFE9BC.
// Layout: engine/AttackParticleAndEndPoints.h (24 bytes); STLport 4.6 vector = 12 bytes.
extern "C" void __cdecl free(void* block);              // 0x00BFEA14
void operator delete(void* block);                      // 0x00BFE9BC

// The out-of-line __destroy_aux 0x0076A2A0 is the shared STLport template (fable_containers.h, FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL):
// its body stays visible, so VC7.1 homes the empty tag temporary on the live flags slot as retail does.
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/AttackParticleAndEndPoints.h"
#include "stlport/fable_containers.h"

// __destroy_aux<vector<AttackParticleAndEndPoints>*> (CTCObjectAugmentations::AttackParticleEffects is a vector of these):
// the explicit destructor call that emits the COMDAT.
void DestroyAttackParticleVector_0076b4f0(std::vector<AttackParticleAndEndPoints>* p) { p->~vector(); }