// CCompressorZlib::CCompressorZlib(const CCompressorZlib&) -- memberwise copy: the CACompressor base (vtable, workspace pointer/size, compression flag, the owned-workspace vector copied out of line), own vtable, the z_stream block copied as 14 dwords, the three state flags
// Leaf: ??0CCompressorZlib_Retail@@QAE@ABU0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C7060, length 92 bytes.
// Callees: std::vector<unsigned char>::vector(const vector&) @ 0x005290E0 (OwnWorkspace; the manifest
// calls it "Vector_CopyAssignFrom"). Vtables: 0x0129B424 = CACompressor (the inlined base copy
// constructor's store), 0x01245974 = CCompressorZlib (rtti-vtables.tsv).
// Layout: in the shipped binary (and in engine/CACompressor.h / CCompressorZlib.h, retail STLport 4.6 layout) the vector is
// 12 bytes (first/last/end), so CACompressor is 0x1c, the z_stream (56 bytes = 0x38) sits at +0x1c and
// the flags ZlibInitialised/Compressing/ErrorFlag at +0x54/+0x55/+0x56 (size 0x58) -- the
// `_Retail` models carry the constructors the flat headers cannot. Both copy constructors are compiler-generated (memberwise): the base's is inlined,
// the derived one is spelled out so its `??0` is emitted; the z_stream is a POD struct, which VC7.1
// copies as a `rep movsd` block through esi/edi, and the bools are copied byte by byte.
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_STLP_VECTOR_COPY_CTOR_OUTOFLINE
#include <new>
#include "engine/CCompressorZlib.h"

namespace {
void CopyOne(void* place, const CCompressorZlib& other) { new (place) CCompressorZlib(other); }   // Fidelity: scaffolding, not retail; it makes the compiler write its copy constructor
}
