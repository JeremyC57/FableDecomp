// CCountedPointer<NEntityEvents::CEventBase>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded, through the object's virtual destructor (vtable slot 0, flag 1)
// Leaf: ?DeleteData@?$CCountedPointer@VCEventBase@NEntityEvents@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008119A0, 11 bytes: `test ecx,ecx; je; mov eax,[ecx]; push 1; call [eax]; ret` -- a static __fastcall member (data in
//   ecx); only its address is used (stored as a count block's DeleteFunc).
// Names (CX1, link-first group 1): Ego_r.pdb + FableWin.pdb ?DeleteData@?$CCountedPointer@VCEventBase@NEntityEvents@@@@SIXPAX@Z; stored by CTCEntityEvents::AddEvent 0x008113C0 (which takes an NEntityEvents::CEventBase*).
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) on a polymorphic T; the explicit instantiation emits the COMDAT.
//   Only T's virtual destructor in slot 0 matters here, so T is declared with that alone.
namespace NEntityEvents { class CEventBase { public: virtual ~CEventBase(); }; }
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NEntityEvents::CEventBase>::DeleteData(void*);
