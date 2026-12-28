// 00ab4540 std::vector<CVertexShaderInput::CStreamInfo>::_M_insert_overflow
// Flags: /O2 /Oy /Gr
// Leaf: ?_M_insert_overflow@?$vector@VCStreamInfo@CVertexShaderInput@@V?$allocator@VCStreamInfo@CVertexShaderInput@@@std@@@std@@IAEXPAVCStreamInfo@CVertexShaderInput@@ABV34@ABU__false_type@2@I_N@Z
// Layout: element stride20 derived from retail pointer division and allocation; concrete identity uncertain except cited caller.
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#include "stlport/fable_containers.h"
#include "engine/CVertexStreamFormat.h"
// The element array's copy constructor 0x00A5E0A0 is called out of line in retail: declared only.
namespace std { template<> vector<CVertexStreamFormat::CDataElement>::vector(const vector<CVertexStreamFormat::CDataElement>&); }
#include "engine/CVertexShaderInput.h"
typedef CVertexShaderInput::CStreamInfo StreamInfo;
template void std::vector<StreamInfo>::_M_insert_overflow(StreamInfo*, const StreamInfo&, const std::__false_type&, unsigned int, bool);
