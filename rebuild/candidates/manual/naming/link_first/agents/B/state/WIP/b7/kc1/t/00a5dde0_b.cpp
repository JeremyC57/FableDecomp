// std::__uninitialized_copy(const CVertexStreamFormat::CDataElement* first, const CDataElement* last, CDataElement* result, const __false_type&) -- placement-copy [first, last) to result (8-byte elements), return the advanced result
// Leaf: ??$__uninitialized_copy@PBVCDataElement@CVertexStreamFormat@@PAV12@@std@@YIPAVCDataElement@CVertexStreamFormat@@PBV12@0PAV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5DDE0, oracle length 44 bytes.
// Retail bytes:  cmp ecx,edx ; mov eax,[dest] ; je E ; push esi ; L: test eax,eax ; je S ; (copy 8 bytes) ; S: add ecx,0x8 ; add eax,0x8 ; cmp ecx,edx ; jne L ; pop esi ; E: ret 8
// STLport 4.6 `__uninitialized_copy(first, last, result, const __false_type&)` (`__fastcall`: first in ecx, last in
// edx, dest and the tag reference on the stack -- the `ret 8`; the tag is never read): each element is copied in place under the
// placement-new null test (`_Construct`) and the advanced destination is returned. Only caller: vector<CVertexStreamFormat::CDataElement>::
// operator= 0x00A5E4D0, whose other callees 0x00A5DEE0 / 0x00A5DF30 are landed for this element (Ego_r.pdb: Register, DataType).
// Was the descriptive UninitCopy_SElement8_00a5dde0. One of 14 bodies of this shape.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CVertexStreamFormat.h"

typedef CVertexStreamFormat::CDataElement Element;
template Element* __fastcall std::__uninitialized_copy<const Element*, Element*>(const Element*, const Element*, Element*, const std::__false_type&);
