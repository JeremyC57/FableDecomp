#ifndef FABLE_ENGINE_CVERTEXSHADERINPUT_H
#define FABLE_ENGINE_CVERTEXSHADERINPUT_H
// New header (egod e07, row 0x00AB3870): Ego_d.pdb class record -- CBaseClass base, private DataStreams CArray<CStreamInfo> +4,
// D3DDeclaration CArray<_D3DVERTEXELEMENT9> +0x10 (retail STLport 12-byte arrays; sizeof 0x1C), the private static const long
// D3DTypes[] (?D3DTypes@CVertexShaderInput@@0QBJB, retail 0x0129E9CC), nested CStreamInfo {StreamIndex +0, StreamFormat +4} (20
// bytes). Ego_r.pdb members: ?AddStream@CVertexShaderInput@@QAEXKABVCVertexStreamFormat@@_N@Z (0x00AB3B40),
// ?GenerateD3DDeclaration@CVertexShaderInput@@AAEXXZ (private, 0x00AB3870). Needs FABLE_RETAIL_D3DVERTEXELEMENT9.
#include "rebuild_abi.h"
#include "engine/CBaseClass.h"
#include "engine/CArray.h"
#include "engine/Direct3D9Types.h"
#include "engine/CVertexStreamFormat.h"
class CVertexShaderInput : public CBaseClass {
public:
    class CStreamInfo {
    public:
        CStreamInfo(unsigned long stream_index, const CVertexStreamFormat& format) : StreamIndex(stream_index), StreamFormat(format) { }
        unsigned long       StreamIndex;                                 // +0x00
        CVertexStreamFormat StreamFormat;                                // +0x04
    };
    CVertexShaderInput();                                                // 0x00AB3B10
    void AddStream(unsigned long stream_index, const CVertexStreamFormat& format, bool generate_declaration);   // 0x00AB3B40
#ifdef FABLE_RETAIL_CVERTEXSHADERINPUT_PEEKSTREAM
    // Opt-in (row 0x00A914B0): FableWin.pdb ?PeekStream@CVertexShaderInput@@QBEABVCVertexStreamFormat@@K@Z, inline in retail (0x00A914D9).
    const CVertexStreamFormat& PeekStream(unsigned long index) const { return DataStreams[index].StreamFormat; }
#endif
#ifdef FABLE_RETAIL_CVERTEXSHADERINPUT_PEEKD3DDECLARATION_ONE
    // Opt-in (row 0x00A5D8B0): FableWin.pdb ?PeekD3DDeclaration@CVertexShaderInput@@QBEPBU_D3DVERTEXELEMENT9@@XZ, inline in retail (0x00A5D8D5).
    const _D3DVERTEXELEMENT9* PeekD3DDeclaration() const { return D3DDeclaration.GetAsCArray(); }
#endif
private:
    void GenerateD3DDeclaration();                                       // 0x00AB3870
    CArray<CStreamInfo>        DataStreams;                              // +0x04
    CArray<_D3DVERTEXELEMENT9> D3DDeclaration;                           // +0x10
    static const long          D3DTypes[];                               // 0x0129E9CC
};
FABLE_STATIC_ASSERT_AT(29, sizeof(CVertexShaderInput) == 0x1c);
#ifdef FABLE_RETAIL_N3DPRIMITIVE_INPUTS_ONE
// Opt-in (rows 0x00A98640..0x00A987B0 and their callers 0x00A90FC0 0x00A91180 0x00A91390 0x00A914B0 0x00A92740 0x00A931F0 0x00B3CB30): the two
// vertex inputs of 3D primitives. Ego_r.pdb: base CVertexShaderInput, no members of their own; names in FableWin.pdb. Both constructors and
// the destructor are inline in Fable.exe, with pick-any copies in the file of C3DPrimitive2.
namespace N3DPrimitive {
class CVertexShaderInputStatic : public CVertexShaderInput {             // vtable 0x0129DFB8
public:
    CVertexShaderInputStatic() { }                                       // 0x00A98740
    CVertexShaderInputStatic(unsigned long flags, bool dynamic) { Initialise(flags, dynamic); }     // 0x00A98710
    void Initialise(unsigned long flags, bool dynamic);                  // 0x00A90560
};
class CVertexShaderInputAnimated : public CVertexShaderInput {           // vtable 0x0129DFB0
public:
    CVertexShaderInputAnimated() { }                                     // 0x00A986B0
    CVertexShaderInputAnimated(unsigned long flags, bool dynamic) { Initialise(flags, dynamic); }   // 0x00A98680
    void Initialise(unsigned long flags, bool dynamic);                  // 0x00A90630
};
}
#endif
#endif
