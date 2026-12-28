// std::vector::push_back(const CVertexShaderInput::CStreamInfo& x) -- vector<CVertexShaderInput::CStreamInfo>::push_back: copy-construct the stream description (index + vertex stream format) at the end, or grow through _M_insert_overflow when full
// Leaf: ?push_back@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB4640, 76 bytes (+ int3 padding), thiscall `ret 4`.
// Identity: the 20-byte element of the landed _M_insert_overflow 0x00AB4540 (vector<CVertexShaderInput::CStreamInfo>:
//   Ego_r.pdb CStreamInfo = StreamIndex +0, CVertexStreamFormat StreamFormat +4; CVertexStreamFormat = vptr +0,
//   CArray<CDataElement> DataElements +4, retail 16 bytes with the 12-byte CArray). The vtable 0x0129D578 stored at +4
//   is CVertexStreamFormat's (rtti-vtables). The catalog label "vector_InsertPair" is descriptive.
// Callees: vector<CVertexStreamFormat::CDataElement>::vector(const vector&) @ 0x00A5E0A0 (out of line), _M_insert_overflow(pos,
//   x, __false_type, 1, true) @ 0x00AB4540 (the tag lives in x's dead argument slot).
// Shape: STLport `if (_M_finish != _M_end_of_storage) { _Construct(_M_finish, x); ++_M_finish; } else
//   _M_insert_overflow(_M_finish, x, _IsPODType(), 1UL, true);` -- placement new keeps its null test; the implicit
//   CStreamInfo copy inlines CVertexStreamFormat's copy constructor: CBaseClass's vptr store is dead, the derived vptr
//   is stored before the member copy call.
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#include "stlport/fable_containers.h"
#include "engine/CVertexStreamFormat.h"
// The element array's copy constructor 0x00A5E0A0 is called out of line in retail: declared only.
namespace std { template<> vector<CVertexStreamFormat::CDataElement>::vector(const vector<CVertexStreamFormat::CDataElement>&); }
#include "engine/CVertexShaderInput.h"
typedef CVertexShaderInput::CStreamInfo StreamInfo;
template void std::vector<StreamInfo>::push_back(const StreamInfo&);
