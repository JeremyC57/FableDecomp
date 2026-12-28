// ConvertAnimatedVertices(const void* source, unsigned long source_format, void* destination, unsigned long destination_format, unsigned long vertex_count,
//   CVertexCompressionParams& params) -- build the vertex shader input of both formats and convert the stream between them
// Flags: /O2 /Oy /W3 /Gr
// Leaf: ?ConvertAnimatedVertices@@YIXPBXKPAXKKAAVCVertexCompressionParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A90FC0, __fastcall. Formerly landed as ConvertVertexStream_AnimatedToFormat over a private namespace;
//   the name is the one its caller already binds. Both input destructors are compiler-generated.
// Port (wrong-copies work, 2026-12-28): the local class models are gone; engine/CVertexShaderInput.h supplies the input class, its arrays and the range destroy 0x00A5E900.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_CVERTEXSHADERINPUT_PEEKSTREAM
#include "engine/CVertexShaderInput.h"          // ctor 0x00AB3B10, implicit destructor
// skip_declaration (descriptive name): Initialise hands its inverse to AddStream's generate_declaration; both kinds of input pass true here.
class CVertexCompressionParams;
namespace N3DPrimitive {
class CVertexShaderInputAnimated : public CVertexShaderInput {   // implicit destructor
public:
    CVertexShaderInputAnimated(unsigned long flags, bool skip_declaration) { Initialise(flags, skip_declaration); }
    void Initialise(unsigned long flags, bool skip_declaration);   // 0x00A90630
};
}
class CVertexStreamConverter {
public:
    CVertexStreamConverter();                              // 0x00AC44C0
    void ConvertStream(const void* source, long source_size, const CVertexStreamFormat& source_format, void* destination, long destination_size,
                       const CVertexStreamFormat& destination_format, unsigned long vertex_count, const CVertexCompressionParams& params);   // 0x00AC4D70
};
void __fastcall ConvertAnimatedVertices(const void* source, unsigned long source_flags, void* destination, unsigned long destination_flags,
                                       unsigned long vertex_count, CVertexCompressionParams& params)
{
    N3DPrimitive::CVertexShaderInputAnimated source_input(source_flags, true);
    const CVertexStreamFormat& source_format = source_input.PeekStream(0);
    long source_size = source_format.CalculateVertexSize();
    N3DPrimitive::CVertexShaderInputAnimated destination_input(destination_flags, true);
    const CVertexStreamFormat& destination_format = destination_input.PeekStream(0);
    long destination_size = destination_format.CalculateVertexSize();
    CVertexStreamConverter converter;
    converter.ConvertStream(source, source_size, source_format, destination, destination_size, destination_format, vertex_count, params);
}
