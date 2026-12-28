// C3DPrimitive2::ConvertToVBFormatAnimated(void*, unsigned long, unsigned long, CVertexCompressionParams*) -- transform every animated block into the destination (or a compressed staging buffer) and convert the stream when the compression bit is set
// Flags: /d2inlS100 /d2inlT200
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A91180, length 519 bytes.
// Shape (chunk 277 park, AdvA2): the empty iterator tag's slot is retail's dead flags argument slot once the range destroy
//   0x00A5E900 has its real body in sight, kept out of line (the tag is never read, so the temporary needs no frame word); the staging byte count is
//   multiplied twice -- `count` for the 31-bit range check and `stride * vertexCount` again in resize -- which keeps
//   `stride` live across the check and gives retail's `mov eax,edi ; imul eax,[esp+14h]` (a single `count` is multiplied
//   in place: `imul edi ; mov eax,edi`).
#include "fable_compiler.h"
class CVertexCompressionParams { public: float PosScale[4]; float PosBias[4]; };
void __fastcall ConvertAnimatedVertices(const void*, unsigned long, void*, unsigned long, unsigned long, CVertexCompressionParams&); // 0x00A90FC0
// Inline-budget: FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL -- the range destroy 0x00A5E900 is called, expanded under this row's /d2inl flags without it.
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL   // range destroy 0x00A5E900 in sight, called
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_CVERTEXSHADERINPUT_PEEKSTREAM
#include "engine/CVertexShaderInput.h"          // ctor 0x00AB3B10, implicit destructor
namespace N3DPrimitive {
class CVertexShaderInputAnimated : public CVertexShaderInput {   // vtable 0x0129DFB0; implicit destructor 0x00A986D0
public:
    CVertexShaderInputAnimated() { }
    void Initialise(unsigned long, bool);          // 0x00A90630
};
}
// NF108 (2026-11-19, q4453): the local CByteVector stand-in replaced by the shared STLport std::vector<unsigned char>
//   (stlport/fable_containers.h): its inline resize calls ?_M_fill_insert@?$vector@EV?$allocator@E@std@@@std@@QAEXPAEIABE@Z 0x00485F3A.
//   Retail expands resize inline (VC7.1 inline budget raised by the Flags line, as for the 0x00A92740 family).
#include "stlport/fable_containers.h"
// Name-fix pass (2026-11-12): the two block converters are the private N3DPrimitive::CAnimatedBlock members of both PDBs (Ego_r.pdb
//   0x00BD1DA0 / 0x00BD1EC0, FableWin.pdb; landed rows 0x00A8FF50 / 0x00A90040 under these names), taking the vertex buffer and the
//   device-independent mesh by reference; were TransformVertices / TransformVerticesWithNormals on a global CAnimatedBlock stand-in.
class CTVertexNormBlend4Tex1Bump { public: unsigned char bytes[0x38]; };
class CTVertexNormBlend4Tex1 { public: unsigned char bytes[0x28]; };
class C3DPrimitive2;
namespace N3DPrimitive {
class CDeviceIndependent;
class CAnimatedBlock { public:                     // Layout: Ego_r.pdb CAnimatedBlock, size 0x30
    unsigned char pad0[0x10];
    unsigned long VertexCount;                     // +0x10
    unsigned char pad14[0x1c];
private:
    friend class ::C3DPrimitive2;
    void ConvertToVBFormatBump(CTVertexNormBlend4Tex1Bump*, CDeviceIndependent&);     // 0x00A90040 ?ConvertToVBFormatBump@CAnimatedBlock@N3DPrimitive@@AAEXPAVCTVertexNormBlend4Tex1Bump@@AAVCDeviceIndependent@2@@Z
    void ConvertToVBFormatNonBump(CTVertexNormBlend4Tex1*, CDeviceIndependent&);      // 0x00A8FF50 ?ConvertToVBFormatNonBump@CAnimatedBlock@N3DPrimitive@@AAEXPAVCTVertexNormBlend4Tex1@@AAVCDeviceIndependent@2@@Z
};
}
using N3DPrimitive::CAnimatedBlock;
class C3DPrimitive2 { public:                             // Layout: retail offsets (Ego_r.pdb - 4)
    unsigned char pad0[0x2c];
    N3DPrimitive::CDeviceIndependent* Data;        // +0x2c
    unsigned char pad30[0x18];
    unsigned long AnimatedBlockCount;              // +0x48
    CAnimatedBlock* AnimatedBlocks;                // +0x4c
    void ConvertToVBFormatAnimated(void*, unsigned long, unsigned long, CVertexCompressionParams*);
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00AB37B0 ?CalculateVertexSize@CVertexStreamFormat@@QBEKXZ (was ?GetVertexSize@CVertexFormat@@QBEKXZ)
void C3DPrimitive2::ConvertToVBFormatAnimated(void* destination, unsigned long sourceFormat,
                                              unsigned long flags, CVertexCompressionParams* params)
{
    unsigned long vertexCount = 0;
    for (unsigned long b = 0; b < AnimatedBlockCount; ++b)
        vertexCount += AnimatedBlocks[b].VertexCount;
    std::vector<unsigned char> bytes;
    unsigned long convertedFormat = flags & ~4;
    void* transformed = destination;
    if (flags != convertedFormat) {
        unsigned long stride;
        {
            N3DPrimitive::CVertexShaderInputAnimated input;
            input.Initialise(convertedFormat, true);
            stride = input.PeekStream(0).CalculateVertexSize();
        }
        unsigned long count = stride * vertexCount;
        __int64 checkedCount = (__int64)count;
        if (!(checkedCount >= 0 && checkedCount <= 0x7fffffffLL))
            return;
        unsigned char zero = 0;
        bytes.resize(stride * vertexCount, zero);
        transformed = bytes.size() != 0 ? (void*)&*bytes.begin() : (void*)&bytes;
    }
    unsigned long vertexOffset = 0;
    for (unsigned long i = 0; i < AnimatedBlockCount; ++i) {
        CAnimatedBlock& block = AnimatedBlocks[i];
        if (flags & 2)
            block.ConvertToVBFormatBump((CTVertexNormBlend4Tex1Bump*)transformed + vertexOffset, *Data);
        else
            block.ConvertToVBFormatNonBump((CTVertexNormBlend4Tex1*)transformed + vertexOffset, *Data);
        vertexOffset += block.VertexCount;
    }
    if (flags != convertedFormat)
        ConvertAnimatedVertices(transformed, convertedFormat, destination, flags, vertexCount, *params);
}