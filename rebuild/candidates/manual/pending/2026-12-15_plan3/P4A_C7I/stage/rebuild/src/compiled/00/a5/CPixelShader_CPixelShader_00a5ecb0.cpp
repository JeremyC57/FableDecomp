// CPixelShader::CPixelShader(IDirect3DPixelShader9* shader, const CArray<long>& constIndices, const CCharString& name) -- allocate the shared CPixelShaderData (0x14 bytes) from the arguments and keep it at +4
// Leaf: ??0CPixelShader@@AAE@PAUIDirect3DPixelShader9@@ABV?$CArray@J@@ABVCCharString@@@Z
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Naming wave 27 (family pxs, DECISIONS_W26 D4): the ctor is private (Ego_r.pdb / FableWin.pdb AAE) with
//   CShaderRenderManager a friend (its CreatePixelShader 0x0098A9A0 constructs the shader). Was public (QAE).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5ECB0, length 65 bytes.
// Vtables: CPixelShader 0x0129A054 (the CShaderBase base's own store is dead and dropped).
// Callees: operator new @ 0x00BFEA1A (`add esp,4`), CPixelShaderData::CPixelShaderData(
// IDirect3DPixelShader9*, const CArray<long>&, const CCharString&) @ 0x00A5EC40.
// Shape: `Data(new CPixelShaderData(...))` in the initialiser list: the vtable store is scheduled
// before the allocation, the null-checked placement constructor call reloads the three argument
// slots, and the null arm stores the zeroed eax. No EH frame (the module is built without /EHsc).
// PDB: CPixelShader = vptr, Data +4; CPixelShaderData is 0x14 bytes (vptr, PixelShader,
// ReferenceCount, ConstCount, ConstIndices).
struct IDirect3DPixelShader9;
class CCharString { public: void* m_pData; };
#include "engine/CArray.h"

struct CPixelShaderData {                          // 0x14 bytes, vtable 0x0129D58C
    virtual ~CPixelShaderData();                   // +0x00 vptr
    IDirect3DPixelShader9* PixelShader;            // +0x04
    unsigned long          ReferenceCount;         // +0x08
    unsigned long          ConstCount;             // +0x0c
    long*                  ConstIndices;           // +0x10
private:
    CPixelShaderData(IDirect3DPixelShader9* shader, const CArray<long>& constIndices, const CCharString& name);   // 0x00A5EC40 (Ego_r + FableWin AAE, private)
    friend class CPixelShader;
};

class CShaderBase { public:                               // vtable 0x0129A030
    virtual void v00();
    CShaderBase() { }
};

class CShaderRenderManager;
class CPixelShader : public CShaderBase { public:                // vtable 0x0129A054
    CPixelShaderData* Data;                        // +0x04
    virtual void v00();
private:
    CPixelShader(IDirect3DPixelShader9* shader, const CArray<long>& constIndices, const CCharString& name);   // private (Ego_r / FableWin AAE)
    friend class CShaderRenderManager;             // retail's CreatePixelShader 0x0098A9A0 builds it
};

CPixelShader::CPixelShader(IDirect3DPixelShader9* shader, const CArray<long>& constIndices, const CCharString& name)
    : Data(new CPixelShaderData(shader, constIndices, name))
{
}