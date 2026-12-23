// CShaderResource::GetPixelShader(unsigned long index) -- the pixel shader of the bank entry: the cached one when present, else create it from the bank's shader data and entry name, cache a heap copy and return it
// Leaf: ?GetPixelShader@CShaderResource@@QBE?AVCPixelShader@@K@Z
// Naming (NF172, 2026-11-20, q12002): own leaf respelled in place to the const PDB form (Ego_r.pdb + FableWin.pdb
//   ?GetPixelShader@CShaderResource@@QBE?AVCPixelShader@@K@Z, the twin of GetVertexShader(unsigned long) const 0x00A5D510, whose landed row
//   models the same cache as `mutable`); its one landed caller 0x00A5D720 already binds it. Was ...@@QAE?AVCPixelShader@@K@Z.
// Plan phase 5 (2026-11-05), CArray wave: the local CArray stand-in replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>). Also: the local CArray's pointer members m_pFirst/m_pLast are the header CArray's (public STLport vector<T>) begin() / end() (STLport vector start +0 / finish +4).
// Naming wave 27 (family pxs, DECISIONS_W26 D4): CShaderRenderManager::CreatePixelShader 0x0098A9A0 is private (Ego_r.pdb /
//   FableWin.pdb AAE); CShaderResource, which calls it, is its friend. Was public (QAE).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5D620, length 251 bytes (`ret 8`: CPixelShader by hidden pointer + index).
// Callees: CShaderDataBank shader-data lookup @ 0x00A61FB0 (manifest "CTCInventoryAbilities::GetAbilityLevel" is propagated),
// CBankFile::GetEntrySymbol(unsigned long) @ 0x009CC1D0 (CCharString by hidden pointer, built in the dead `index` slot),
// CShaderRenderManager::CreatePixelShader(const CArray<unsigned long>&, const CArray<CCharString>&, const CCharString&)
// @ 0x0098A9A0 (CPixelShader by hidden pointer), operator new @ 0x00BFEA1A (8 bytes), ~CCharString @ 0x0099EAE0; the shader
// data's virtual deleting destructor (slot 0, `push 1`) when its count reaches zero.
// Vtables: 0x0129A054 CPixelShader, 0x0129A030 CShaderBase (rtti-vtables.tsv).
// Layout: Ego_r.pdb CShaderResource with the retail 12-byte CArray: ShaderBank +4, Shaders (CArray<CShaderBase*>) +8,
// ShaderRenderManager +0x14. CPixelShader = {vptr, counted shader data}; the data's count sits at +8 behind its vptr and +4.
// Shape: the cached path returns a copy (inline user copy ctor: vtable, data, add-ref); the build path keeps the created
// shader in an 8-byte local, copies it into `new CPixelShader` (the data re-read from the address-taken local) and into the
// result, then runs the local's inline destructor (own vtable, the data's inline Release() over the ref base at +8 with the
// virtual deleting destructor, then CShaderBase's vtable) and the name's destructor.
void* __cdecl operator new(unsigned int size);       // 0x00BFEA1A

class CCharString { public:
    void* PStringData;
    ~CCharString();                                  // 0x0099EAE0
};
#include "engine/CArray.h"

struct CRefCount {
    long m_count;
    void AddRef() { ++m_count; }
    void DecRef() { --m_count; }
    long GetRefCount() const { return m_count; }
};
struct CShaderDataRoot {                             // polymorphic root of the shared shader data
    virtual ~CShaderDataRoot();
    void* m_pDevice;                                 // +0x04
};
struct CShaderData : CShaderDataRoot, CRefCount {    // count at +8
    void Release()
    {
        DecRef();
        if (GetRefCount() == 0)
            delete this;
    }
};

class CShaderBase { public:                                 // vtable 0x0129A030
    virtual ~CShaderBase() { }
};
class CPixelShader : public CShaderBase { public:                  // vtable 0x0129A054, 8 bytes
    CShaderData* Data;                               // +0x04
    CPixelShader(const CPixelShader& other) : Data(other.Data)
    {
        if (Data)
            Data->AddRef();
    }
    virtual ~CPixelShader()
    {
        if (Data)
            Data->Release();
    }
};

class CShaderBankEntry {                            // the bank's per-shader data
public:
    unsigned char             _pad00[8];
    CArray<unsigned long>     Code;                  // +0x08
    CArray<CCharString>       Constants;             // +0x14
};
class CBankFile
{
public:
    CCharString GetEntrySymbol(unsigned long) const;   // 0x009CC1D0
};

class CShaderDataBank : public CBankFile { public:
    CShaderBankEntry* GetPixelShader(unsigned long index) const;   // 0x00A61FB0
};
class CShaderRenderManager {
    CPixelShader CreatePixelShader(const CArray<unsigned long>& code, const CArray<CCharString>& constants,
                                   const CCharString& name);   // 0x0098A9A0 (private: Ego_r.pdb / FableWin.pdb AAE)
    friend class CShaderResource;                     // retail's GetPixelShader calls the private CreatePixelShader
};

class CShaderResource { public:
    void*                  __vftable;                // +0x00
    CShaderDataBank*       ShaderBank;               // +0x04
    mutable CArray<CShaderBase*> Shaders;                  // +0x08
    CShaderRenderManager*  ShaderRenderManager;      // +0x14
    CPixelShader GetPixelShader(unsigned long index) const;
};

CPixelShader CShaderResource::GetPixelShader(unsigned long index) const
{
    if (Shaders.begin()[index])
        return *static_cast<CPixelShader*>(Shaders.begin()[index]);
    CShaderBankEntry* data = ShaderBank->GetPixelShader(index);
    CCharString name = ShaderBank->GetEntrySymbol(index);
    CPixelShader shader = ShaderRenderManager->CreatePixelShader(data->Code, data->Constants, name);
    Shaders.begin()[index] = new CPixelShader(shader);
    return shader;
}