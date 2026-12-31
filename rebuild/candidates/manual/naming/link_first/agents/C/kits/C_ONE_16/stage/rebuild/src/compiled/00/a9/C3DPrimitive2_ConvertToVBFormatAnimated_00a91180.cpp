// C3DPrimitive2::ConvertToVBFormatAnimated(void*, unsigned long, unsigned long, const CVertexCompressionParams&) -- write the vertices of every animated block; a compressed format goes through a buffer of plain vertices
// Leaf: ?ConvertToVBFormatAnimated@C3DPrimitive2@@QAEXPAXKKABVCVertexCompressionParams@@@Z
// Flags: /O2 /Oy /W3 /d2inlS100 /d2inlT200
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A91180, 806 bytes.
// Name, access and the reference parameter: Ego_r.pdb and FableWin.pdb.
// Callees: Initialise 0x00A90630, CalculateVertexSize 0x00AB37B0, ConvertToVBFormatBump 0x00A90040, ConvertToVBFormatNonBump 0x00A8FF50, ConvertAnimatedVBFormat 0x00A90FC0.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_N3DPRIMITIVE_INPUTS_ONE
#define FABLE_RETAIL_CVERTEXSHADERINPUT_PEEKSTREAM
#define FABLE_RETAIL_C3DPRIMITIVE2_VBFORMAT_ONE
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER
#define FABLE_RETAIL_C3DPRIMITIVE2_ANIMATEDBLOCKS
#define FABLE_RETAIL_CANIMATEDBLOCK_DATA
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/EVertexType.h"
#include "engine/C3DPrimitive2.h"
#include "engine/CVertexShaderInput.h"
#include "engine/CVertexCompressionParams.h"
extern template void std::vector<unsigned char>::_M_fill_insert(unsigned char*, size_t, const unsigned char&);   // 0x00485F3A, called
class CTVertexNormBlend4Tex1Bump { public: unsigned char Data[0x38]; };
class CTVertexNormBlend4Tex1 { public: unsigned char Data[0x28]; };
void C3DPrimitive2::ConvertToVBFormatAnimated(void* dest, unsigned long, unsigned long flags, const CVertexCompressionParams& params)
{
    unsigned long vertex_count = 0;
    for (unsigned long b = 0; b < AnimatedBlockCount; ++b)
        vertex_count += AnimatedBlocks[b].VertexCount;
    CArray<unsigned char> buffer;
    unsigned long uncompressed_flags = flags & ~4;
    void* vertices = dest;
    if (flags != uncompressed_flags) {
        unsigned long size;
        {
            N3DPrimitive::CVertexShaderInputAnimated input(uncompressed_flags, true);
            size = input.PeekStream(0).CalculateVertexSize();
        }
        unsigned long byte_count = size * vertex_count;
        __int64 checked_count = (__int64)byte_count;
        if (!(checked_count >= 0 && checked_count <= 0x7fffffffLL))
            return;
        buffer.resize(size * vertex_count, (unsigned char)0);
        vertices = buffer.GetAsCArray();
    }
    unsigned long first_vertex = 0;
    for (unsigned long i = 0; i < AnimatedBlockCount; ++i) {
        N3DPrimitive::CAnimatedBlock& block = AnimatedBlocks[i];
        if (flags & 2)
            block.ConvertToVBFormatBump((CTVertexNormBlend4Tex1Bump*)vertices + first_vertex, *Data);
        else
            block.ConvertToVBFormatNonBump((CTVertexNormBlend4Tex1*)vertices + first_vertex, *Data);
        first_vertex += block.VertexCount;
    }
    if (flags != uncompressed_flags)
        ConvertAnimatedVBFormat(vertices, uncompressed_flags, dest, flags, vertex_count, params);
}
