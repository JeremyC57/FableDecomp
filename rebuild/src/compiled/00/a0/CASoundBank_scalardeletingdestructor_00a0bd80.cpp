// CASoundBank::`scalar deleting destructor'(unsigned int flags) -- run the implicit destructor inline (release the counted pointer at +0x04, clearing Data then Info; then CBaseClassNonCopyable::~CBaseClassNonCopyable 0x0099A300) and free the object when bit 0 of the flags is set
// Leaf: ??_GCASoundBank@@UAEPAXI@Z
// Naming (naming wave 24): ~CBaseClassNonCopyable 0x0099A300 is protected virtual (Ego_r.pdb / FableWin.pdb ??1CBaseClassNonCopyable@@MAE@XZ, engine/CBaseClassNonCopyable.h).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00a0bd80, 81 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): vtable 0x0129C9AC (RTTI .?AVCASoundBank@@, bases CBaseClassNonCopyable, CBaseClass) slot 0; Ego_r.pdb CASoundBank::PSymbolMap (CCountedPointer<CCRCSymbolMap>, +4); the implicit destructor stores no vtable of its own.
// Callees: the CCPPointerInfo deleter (fastcall), operator delete 0x00BFE9BC, CBaseClassNonCopyable::~CBaseClassNonCopyable 0x0099A300.
// Shape (family L036): ~CCountedPointer inline (`--Info->RefCount`, deleter, delete Info, Data = Info = 0), then the
//   base or first-member destructor out of line; `new` emits the vtable and the ??_G, the explicit `p->X::~X()` keeps the ??_G inlining the implicit destructor.
// Model: the shared engine/CASoundBank.h with its typed member and the inline default constructor.
#define FABLE_RETAIL_CASOUNDBANK_SYMBOLMAP
#define FABLE_RETAIL_CASOUNDBANK_CTOR
#include "engine/CASoundBank.h"

namespace {
// Fidelity: scaffolding, not retail. The class is abstract; constructing it in place emits the class table and with it the deleting destructor. Internal to this TU, never called.
void ConstructOne(CASoundBank* bank) { bank->CASoundBank::CASoundBank(); }
// The call keeps the implicit destructor expanded in the deleting destructor.
void DestroyOne(CASoundBank* bank) { bank->CASoundBank::~CASoundBank(); }
}
