// CPersistContext_TransferableVector<CActionInputControl>::Resize(long new_size) -- resize the transferred vector, new slots default-constructed
// Leaf: ?Resize@?$CPersistContext_TransferableVector@VCActionInputControl@@@@EAEXJ@Z
// Retail: Fable.exe @ 0x00412C10, 55 bytes, `ret 4`; slot 1 of vtable 0x0122E010 (RTTI
// .?AV?$CPersistContext_TransferableVector@VCActionInputControl@@@@, base CPersistContext_TransferableVectorGenericType);
// Ego_r.pdb ?Resize@?$CPersistContext_TransferableVector@VCActionInputControl@@@@EAEXJ@Z (private virtual). Body:
// TransVector (+4) -> resize(n), STLport resize(n) { resize(n, _Tp()); } inlined: a zeroed 28-byte CActionInputControl
// passed to vector<CActionInputControl>::resize(n, const T&) (0x004129F0). Catalog label vector<EWeaponClass>::_Umove is
// wrong. The slot is the only reference.
// Layout: CPersistContext_TransferableVector<T> (Ego_r.pdb, 8 bytes): vptr +0, TransVector +4. CActionInputControl
// (Ego_r.pdb, 0x1c): GameAction +0, ControllerType +4, KeyboardKey +8, XboxButton +0xc, MouseButton +0x10, C2DVector
// ControlDirection +0x14, with the user default constructor zeroing every field (landed CKeyRedefiner ctor 0x00558540).
// Shape: /O2 (new_size is loaded before the zero fill, as in the standalone resize(n) at 0x00412AA0).
#define FABLE_RETAIL_PALETTE_BUILD_PASS30                  // the one-argument resize(n) is expanded
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY    // 0x004129F0 is called out of line
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#include "engine/CActionInputControl.h"
#include "engine/CPersistContext_TransferableVector.h"

template <class T> void CPersistContext_TransferableVector<T>::Resize(long new_size) { TransVector->resize(new_size); }
template void CPersistContext_TransferableVector<CActionInputControl>::Resize(long);
