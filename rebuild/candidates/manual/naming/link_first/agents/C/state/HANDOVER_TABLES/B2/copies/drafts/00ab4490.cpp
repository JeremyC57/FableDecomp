// std::__uninitialized_fill_n(CVertexShaderInput::CStreamInfo* first, unsigned int n, const CVertexShaderInput::CStreamInfo& x, const __false_type&) -- copy-construct n copies of a vertex stream description into raw storage and return the end
// Leaf: ??$__uninitialized_fill_n@PAVCStreamInfo@CVertexShaderInput@@IV12@@std@@YIPAVCStreamInfo@CVertexShaderInput@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB4490, length 57 bytes (+7 int3), __fastcall (first in ecx -> esi,
//   n in edx -> ebx, the value and the empty tag reference on the stack, `ret 8`), returns the end in eax.
// Callees: vector<CVertexStreamFormat::CDataElement>::vector(const vector&) @ 0x00A5E0A0 (out-of-line array copy).
// Identity: the only caller (0x00AB45DA) is the landed vector<CVertexShaderInput::CStreamInfo>::_M_insert_overflow
//   0x00AB4540 (its fill_len != 1 arm). Vtable 0x0129D578 = CVertexStreamFormat (rtti-vtables.tsv). The manifest's
//   "_Fill_n<unsigned_long*,unsigned_int,unsigned_long>" is propagated and wrong.
// Layout: CStreamInfo (20 bytes) = StreamIndex +0, StreamFormat +4; CVertexStreamFormat (16) = CBaseClass vptr +0,
//   DataElements (12-byte retail CArray) +4 -- the model of the landed sibling __uninitialized_copy 0x00AB4450.
// Shape: STLport 4.x `for (; n > 0; --n, ++cur) _Construct(&*cur, x)`: unsigned count (`jbe`), placement-new null
//   test, the inline copies store the index, the derived vtable (the base store is dead), then call the array copy.
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#include "stlport/fable_containers.h"
#include "engine/CVertexStreamFormat.h"
// The element array's copy constructor 0x00A5E0A0 is called out of line in retail: declared only.
namespace std { template<> vector<CVertexStreamFormat::CDataElement>::vector(const vector<CVertexStreamFormat::CDataElement>&); }
#include "engine/CVertexShaderInput.h"
typedef CVertexShaderInput::CStreamInfo StreamInfo;
template StreamInfo* __fastcall std::__uninitialized_fill_n(StreamInfo*, unsigned int, const StreamInfo&, const std::__false_type&);
