// std::vector::operator=(const vector& x) -- Copy or reconstruct the element range, growing when needed.
// Leaf: ??4?$vector@VCStreamInfo@CVertexShaderInput@@V?$allocator@VCStreamInfo@CVertexShaderInput@@@std@@@std@@QAEAAV01@ABV01@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Identity: Own uninitialized_copy00a5e7f0, copy00a5e830 and CVertexShaderInput DataStreams assignment; CVertexStreamFormat RTTI0129d578; PDB nested class keyV.
// Layout: original STLport vector12bytes and24/12/20-byte element layouts. Same-TU real helper loops expose input reads and destruction without modifying empty tags.
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
#include "engine/CVertexStreamFormat.h"
// The element array's copy constructor 0x00A5E0A0 is called out of line in retail: declared only.
namespace std { template<> vector<CVertexStreamFormat::CDataElement>::vector(const vector<CVertexStreamFormat::CDataElement>&); }
#include "engine/CVertexShaderInput.h"
typedef CVertexShaderInput::CStreamInfo StreamInfo;
template std::vector<StreamInfo>& std::vector<StreamInfo>::operator=(const std::vector<StreamInfo>&);
