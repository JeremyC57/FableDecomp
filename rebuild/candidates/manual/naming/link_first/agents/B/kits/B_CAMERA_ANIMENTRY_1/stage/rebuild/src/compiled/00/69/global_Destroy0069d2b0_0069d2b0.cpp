// _Destroy_range<CCountedPointer*> -- release every counted pointer in [first, last) (count at +4, virtual slot 1 destroys at zero, field nulled)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069D2B0, oracle length 50 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; mov edi,edx ; mov esi,ecx ; cmp esi,edi ; je R ; (pad) ; L: mov ecx,[esi] ; test ecx,ecx ; je N ; dec dword ptr [ecx+4] ; jne Z ; mov eax,[ecx] ; call [eax+4] ; Z: mov dword ptr [esi],0 ; N: ; add esi,0x4 ; cmp esi,edi ; jne L ; R: pop edi ; pop esi ; ret 4
// Dinkumware `_Destroy_range` over 4-byte elements: each counted pointer releases its object through CObject::Release (the count at +4, virtual slot 1 at zero) and nulls its field. Fastcall: first in ecx, last in edx; a trailing stack argument (the allocator) is unused. The manifest label is
// propagated; the element type is opaque. One of 8 bodies of this shape.
// Leaf: ??$__destroy_aux@PAV?$CDefPointer@$$CBVCCameraModeDef@@@@@std@@YIXPAV?$CDefPointer@$$CBVCCameraModeDef@@@@0ABU__false_type@0@@Z
// Names: STLport's __destroy_aux over CDefPointer<const CCameraModeDef>, as 0x00699BF0 0x0069A010 0x0069A1A0 0x0069DBB0 bind it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
class CCameraModeDef;
typedef CDefPointer<const CCameraModeDef> CModeDefPointer;

template void __fastcall std::__destroy_aux<CModeDefPointer*>(CModeDefPointer*, CModeDefPointer*, const std::__false_type&);
