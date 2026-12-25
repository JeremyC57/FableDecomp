// CPixelShaderData::CPixelShaderData(IDirect3DPixelShader9* shader, const CArray<long>& constIndices, const CCharString& name) -- wrap a created pixel shader with one reference and a private copy of its constant-index list
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5EC40, length 107 bytes (+ int3 padding).
// Leaf: ??0CPixelShaderData@@AAE@PAUIDirect3DPixelShader9@@ABV?$CArray@J@@ABVCCharString@@@Z
// Naming (PLAN5 agent A, P4A_C7I): PDB spelling ??0CPixelShaderData@@AAE@PAUIDirect3DPixelShader9@@ABV?$CArray@J@@ABVCCharString@@@Z
//   (Ego_r.pdb + FableWin.pdb; placed by Ego_r object order and the FableWin caller match of 0x00A5ECB0 CPixelShader::CPixelShader): private,
//   the indices as engine/CArray.h CArray<long>, the third argument the (unread) shader name. Its caller CPixelShader is another class, so the
//   model declares `friend class CPixelShader;` (private in both PDBs). Was ??0CPixelShaderData@@QAE@PAUIDirect3DPixelShader9@@ABUCLongVector@@J@Z.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, operator new[] @ 0x00BFEB22, memmove @ 0x00BFEAE6 (STLport copy of a POD range).
// Layout: Ego_r.pdb CPixelShaderData (0x14 bytes, vtable 0x0129D58C): PixelShader +4, ReferenceCount +8, ConstCount
// +0xc, ConstIndices +0x10.
// Shape: the shader stored from the argument before the vtable store, ReferenceCount = 1, ConstCount = the vector's
// signed `>> 2` size, ConstIndices = 0 after it (initialiser list); the body allocates `count` longs and copies the
// range with STLport's trivial copy (skipped for an empty range); the third argument is unused; `ret 0Ch`.
extern "C" void* __cdecl memmove(void* dest, const void* src, unsigned int count);   // 0x00BFEAE6
void* __cdecl operator new[](unsigned int size);   // 0x00BFEB22

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPIXELSHADERDATA
#define FABLE_RETAIL_CPIXELSHADERDATA_DTOR_BODY
#define FABLE_RETAIL_CPIXELSHADER_CREATE_CTOR
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CPixelShader.h"

inline long* CopyTrivial(const long* first, const long* last, long* result)   // STLport __copy_trivial
{
    if (last != first)
        memmove(result, first, (const char*)last - (const char*)first);
    return result;
}

CPixelShaderData::CPixelShaderData(IDirect3DPixelShader9* shader, const CArray<long>& constIndices, const CCharString& name)
    : PixelShader(shader), ReferenceCount(1), ConstCount(constIndices.size()), ConstIndices(0)
{
    if (ConstCount) {
        ConstIndices = new long[ConstCount];
        CopyTrivial(constIndices.begin(), constIndices.end(), ConstIndices);
    }
}
