// C3DPrimitive2::ConvertAnimatedVBFormat(source, source_flags, dest, dest_flags, count, params) -- the two vertex formats of the flags, then the stream converter from one to the other
// Leaf: ?ConvertAnimatedVBFormat@C3DPrimitive2@@CIXPBXKPAXKKABVCVertexCompressionParams@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A90FC0, 278 bytes.
// Name and access: Ego_r.pdb and FableWin.pdb (private static).
// Callees: CVertexShaderInput 0x00AB3B10, Initialise 0x00A90630, CalculateVertexSize 0x00AB37B0, CVertexStreamConverter 0x00AC44C0, ConvertStream 0x00AC4D70,
//   __destroy_aux 0x00A5E900, free 0x00BFEA14, ~CBaseClass 0x0099A2E0.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_N3DPRIMITIVE_INPUTS_ONE
#define FABLE_RETAIL_CVERTEXSHADERINPUT_PEEKSTREAM
#define FABLE_RETAIL_C3DPRIMITIVE2_VBFORMAT_ONE
#include "engine/C3DPrimitive2.h"
#include "engine/CVertexShaderInput.h"
#include "engine/CVertexStreamConverter.h"
void FABLE_FASTCALL C3DPrimitive2::ConvertAnimatedVBFormat(const void* source, unsigned long source_flags, void* dest, unsigned long dest_flags,
                                                      unsigned long count, const CVertexCompressionParams& params)
{
    N3DPrimitive::CVertexShaderInputAnimated source_input(source_flags, true);
    const CVertexStreamFormat& source_format = source_input.PeekStream(0);
    long source_stride = source_format.CalculateVertexSize();
    N3DPrimitive::CVertexShaderInputAnimated dest_input(dest_flags, true);
    const CVertexStreamFormat& dest_format = dest_input.PeekStream(0);
    long dest_stride = dest_format.CalculateVertexSize();
    CVertexStreamConverter converter;
    converter.ConvertStream(source, source_stride, source_format, dest, dest_stride, dest_format, count, params);
}
