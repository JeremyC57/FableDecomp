// Create_CAIStateGroupBase_00c3f970() -- `new CAIStateGroupBase_00c3f970` (0x250 bytes through the class operator new @ 0x00C3C360, constructor @ 0x00C3F760); EH-framed so a throwing constructor frees the block
// Leaf: ?Create_CAIStateGroupBase_00c3f970@@YAPAUCAIStateGroupBase_00c3f970@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F970, oracle length 89 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push 0x250 ; call operator new ; add esp,4 ; mov [esp],eax ; test eax,eax ; mov dword ptr [esp+0Ch],0 ; je null ; mov ecx,eax ; call CAIStateGroupBase_00c3f970::CAIStateGroupBase_00c3f970 ; mov ecx,[esp+4] ; mov fs:[0],ecx ; add esp,10h ; ret ; null: mov ecx,[esp+4] ; xor eax,eax ; mov fs:[0],ecx ; add esp,10h ; ret
// A factory: `new CAIStateGroupBase_00c3f970` with the class's own `operator new` (@ 0x00C3C360, cdecl, caller
// cleans the size), the block null-checked, the out-of-line constructor @ 0x00C3F760 run on it
// and returned (null when the allocation failed). The block is kept in the frame because the
// constructor may throw: EH state 0 covers it and the unwind funclet passes it to the class's
// `operator delete`. Built under /EHsc (the funclet lands through the funclet pass). The
// constructor's manifest label names the class when it is unique; sizeof is modelled by an opaque
// body. One of 3 bodies of this shape.
// NFB27 run u2a (calls-only port; the self is unchanged -- the function's own name is not known, its stand-in return type stays): the
//   object is the GameCODA software 2D voice of engine/CSalSw2DVoice.h (0x250 bytes), so the constructor call spells
//   ??0CSalSw2DVoice@@QAE@XZ (0x00C3F760; was the stand-in ??0CAIStateGroupBase_00c3f970@@QAE@XZ) and the allocation and the unwind funclet's release
//   go through the inline CCodaObjectBase operator new / delete, i.e. _CodaMalloc 0x00C3C360 / _CodaFree 0x00C3C370 (were
//   ??2CAIStateGroupBase_00c3f970@@SAPAXI@Z and an unbound ??3).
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
#define FABLE_RETAIL_CSALSW2D_INITPLAY
#define FABLE_RETAIL_CSALSW2D_CREATE
#define FABLE_RETAIL_CSALSW2D_INITPARAMS
#define FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES
#include "engine/CSalSw2DVoice.h"

struct CAIStateGroupBase_00c3f970;                       // the row's stand-in return type (self unchanged)

CAIStateGroupBase_00c3f970* Create_CAIStateGroupBase_00c3f970()
{
    return reinterpret_cast<CAIStateGroupBase_00c3f970*>(new CSalSw2DVoice);
}
