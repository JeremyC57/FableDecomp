// Create_CObject_00c3ebb0_00c3ebb0() -- `new CObject_00c3ebb0_00c3ebb0` (0x248 bytes through the class operator new @ 0x00C3C360, constructor @ 0x00C555E0); EH-framed so a throwing constructor frees the block
// Leaf: ?Create_CObject_00c3ebb0_00c3ebb0@@YAPAUCObject_00c3ebb0_00c3ebb0@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3EBB0, oracle length 89 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push 0x248 ; call operator new ; add esp,4 ; mov [esp],eax ; test eax,eax ; mov dword ptr [esp+0Ch],0 ; je null ; mov ecx,eax ; call CObject_00c3ebb0_00c3ebb0::CObject_00c3ebb0_00c3ebb0 ; mov ecx,[esp+4] ; mov fs:[0],ecx ; add esp,10h ; ret ; null: mov ecx,[esp+4] ; xor eax,eax ; mov fs:[0],ecx ; add esp,10h ; ret
// A factory: `new CObject_00c3ebb0_00c3ebb0` with the class's own `operator new` (@ 0x00C3C360, cdecl, caller
// cleans the size), the block null-checked, the out-of-line constructor @ 0x00C555E0 run on it
// and returned (null when the allocation failed). The block is kept in the frame because the
// constructor may throw: EH state 0 covers it and the unwind funclet passes it to the class's
// `operator delete`. Built under /EHsc (the funclet lands through the funclet pass). The
// constructor's manifest label names the class when it is unique; sizeof is modelled by an opaque
// body. One of 3 bodies of this shape.
// NFB27 run u2a (calls-only port; the self is unchanged -- the function's own name is not known, its stand-in return type stays): the
//   object is the GameCODA software 3D voice of engine/CSalSw3DVoice.h (0x248 bytes), so the constructor call spells
//   ??0CSalSw3DVoice@@QAE@XZ (0x00C555E0; was the stand-in ??0CObject_00c3ebb0_00c3ebb0@@QAE@XZ) and the allocation and the unwind funclet's release
//   go through the inline CCodaObjectBase operator new / delete, i.e. _CodaMalloc 0x00C3C360 / _CodaFree 0x00C3C370 (were
//   ??2CObject_00c3ebb0_00c3ebb0@@SAPAXI@Z and an unbound ??3).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALSWBUFFER_INLINE_DTOR
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_STATIC_CTOR_PASS30
#define FABLE_RETAIL_CSALSWBASEVOICE_CTOR
#define FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW3D_CREATE
#define FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
#include "engine/CSalSw3DVoice.h"

struct CObject_00c3ebb0_00c3ebb0;                       // the row's stand-in return type (self unchanged)

CObject_00c3ebb0_00c3ebb0* Create_CObject_00c3ebb0_00c3ebb0()
{
    return reinterpret_cast<CObject_00c3ebb0_00c3ebb0*>(new CSalSw3DVoice);
}
