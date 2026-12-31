// C3DPrimitive2::CalculateVertexSize(unsigned long, bool, bool) -- the vertex size of a format: 0x24 for a repeating mesh, else that of the first stream of the animated or the static input
// Leaf: ?CalculateVertexSize@C3DPrimitive2@@SIKK_N0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A910E0, 148 bytes.
// One text for three functions of the file: 0x00A914B0 and 0x00A931F0 expand this one, and call the inputs' destructors
//   0x00A986D0 / 0x00A98640 there as Fable.exe does.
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
unsigned long FABLE_FASTCALL C3DPrimitive2::CalculateVertexSize(unsigned long flags, bool is_animated, bool is_repeating)
{
    if (is_repeating)
        return 0x24;
    if (is_animated) {
        N3DPrimitive::CVertexShaderInputAnimated input;
        input.Initialise(flags, true);
        return input.PeekStream(0).CalculateVertexSize();
    } else {
        N3DPrimitive::CVertexShaderInputStatic input;
        input.Initialise(flags, true);
        return input.PeekStream(0).CalculateVertexSize();
    }
}
// 0x00A914B0
bool C3DPrimitive2::UploadToVertexBufferAnimated(unsigned long flags)
{
    unsigned long size = CalculateVertexSize(flags, true, false);
    unsigned long vertex_count = 0;
    for (unsigned long i = 0; i < AnimatedBlockCount; ++i)
        vertex_count += AnimatedBlocks[i].VertexCount;
    if (!SetupVertexBuffer((EVertexType)0, size, vertex_count, flags))
        return false;
    void* data = VertexBuffer->Lock(0, 0, 0);
    ConvertToVBFormatAnimated(data, size, flags, VertexBuffer->CompressionParams);
    VertexBuffer->Unlock();
    VertexBufferStatus |= 1;
    return true;
}
// 0x00A931F0
bool C3DPrimitive2::UploadToVertexBufferStatic(unsigned long flags)
{
    unsigned long size = CalculateVertexSize(flags, false, RepeatingMeshReps > 0);
    long reps = RepeatingMeshReps;
    if (reps < 1)
        reps = 1;
    unsigned long vertex_count = Data->Vertices.size() * reps;
    if (!SetupVertexBuffer((EVertexType)0, size, vertex_count, flags))
        return false;
    void* data = VertexBuffer->Lock(0, 0, 0);
    ConvertToVBFormatStatic(data, size, flags, VertexBuffer->CompressionParams);
    VertexBuffer->Unlock();
    VertexBufferStatus |= 1;
    return true;
}
