// CScriptGameResourceObjectBase::`scalar deleting destructor'(unsigned int) -- empty virtual destructor over CBase_0099a430::~CBase_0099a430, this copy from one translation unit
// Leaf: ??_GCScriptGameResourceObjectBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E70A0, oracle length 36 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov dword ptr [esi],offset CScriptGameResourceObjectBase::`vftable' ; call CBase_0099a430::~CBase_0099a430 ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Compiler-generated deleting destructor for an empty inline `virtual ~CScriptGameResourceObjectBase() {}`: installs this
// class's vtable (0x0126008C, rtti-vtables.tsv), runs the base destructor @ 0x0099A430 (its
// manifest label is kept only when unique) and frees the object when bit 0 of the flag is set
// (operator delete @ 0x00BFE9BC, landed-trusted). Re-emitted per translation unit; this file is the
// copy at this address. One of 9 bodies of this shape.
// Header port (HP4, 2026-11-29; the whole-set LNK2005 pairs v 0x006E7A60 and 0x004AB170, HP1 RULINGS "existing duplicates"): the
//   row's local CBaseObject / CScriptGameResourceObjectBase models are replaced by engine/CScriptGameResourceObjectBase.h (the retail
//   CBaseObject-family model: the inline user-written dtor keeps the vtable store, the deleting dtor is this address), and the helper
//   is TU-local: a strong external ?MakeOne@@YAPAXXZ was the LNK2005 against every other row with the same helper.
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CScriptGameResourceObjectBase.h"

// Fidelity: scaffolding, not retail: VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more. Internal to this TU; never called.
namespace {
void* MakeOne()
{
    return new CScriptGameResourceObjectBase;
}
}
