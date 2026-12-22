// CShaderRenderManager::CreatePixelShader(const CArray<unsigned long>& code, const CArray<CCharString>& constNames, const CCharString& name) -- create the D3D pixel shader and wrap it with the PSConstNames indices of its named constants
// Leaf: ?CreatePixelShader@CShaderRenderManager@@AAE?AVCPixelShader@@ABV?$CArray@K@@ABV?$CArray@VCCharString@@@@ABVCCharString@@@Z
// Naming wave 27 (family pxs, DECISIONS_W26 D4): CreatePixelShader and the CPixelShader ctor 0x00A5ECB0 are
//   private (Ego_r.pdb / FableWin.pdb AAE); CPixelShader declares CShaderRenderManager a friend. Was public (QAE).
// Naming wave 26 (family vlong): the vector is STLport 4.6 std::vector<long, allocator<long> >; its grow-insert 0x00440990 is the
//   protected ?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z (size_type unsigned int; the
//   own row's spelling, c689 queue). Was CLongArray::InsertGrow(..., const SScalarTag&, unsigned long, bool). The local is CArray<long>
//   (CArray<T> : std::vector<T>, the landed 0x00B1B380 model), the CPixelShader ctor 0x00A5ECB0's PDB parameter type.
// Retail 0x0098A9A0, 345 bytes, `ret 0x10` (hidden CPixelShader result). Callees: IDirect3DDevice9::CreatePixelShader
// (COM slot 106, +0x1A8), CCharString copy 0x0099EC30 / dtor 0x0099EAE0, the PSConstNames index map's find 0x0042B467,
// the STLport vector<long> growth insert 0x00440990, CPixelShader(IDirect3DPixelShader9*, const CArray<long>&, const
// CCharString&) 0x00A5ECB0 (landed), CRT free 0x00BFEA14 (the import thunk; written free()). Vtables: CPixelShader 0x0129A054,
// CShaderBase 0x0129A030.
// Layout: no engine header; the PDB D3DDevice +0x1E4 / PSConstNames +0x3C8 sit 0x10 / 0x14 higher than retail
// (D3DDevice +0x1D4 as in the landed UpdateAmbient 0x00989700; the name -> index map +0x3C0 as in the landed
// SetPixelShaderConstant 0x0098B390).
// Shape: the loop's CCharString copy is a named local; GetIndex is an inline `it != end ? it->index : -1`; the result is
// a named CPixelShader copied out (no NRVO) and destroyed through the inline release (DecRef / GetRefCount / delete
// this, the landed SetQuestInfoText ReleaseTemporary idiom). The same-TU noinline growth-insert stand-in is what lets
// VC7.1 home push_back's empty tag over the live CCharString in the dead `code` slot (declared-only: frame 0x1C).
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_MAP_CCHARSTRING_LONG_CONSTFIND_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include <stdlib.h>
struct IDirect3DPixelShader9;
struct IDirect3DDevice9;
struct IDirect3DDevice9Vtbl {
    void* _slots[106];
    long (__stdcall *CreatePixelShader)(IDirect3DDevice9* self, const unsigned long* function, IDirect3DPixelShader9** shader);   // slot 106 (+0x1a8)
};
struct IDirect3DDevice9 { IDirect3DDevice9Vtbl* lpVtbl; };







struct CNameIndexMap : std::map<CCharString, long> {
    long GetIndex(const CCharString& name) const
    {
        const_iterator it = find(name);
        if (it != end())
            return it->second;
        return -1;
    }
};

struct CPixelShaderData {
    virtual ~CPixelShaderData();
    IDirect3DPixelShader9* PixelShader;
    unsigned long          ReferenceCount;      // +0x08
    void DecRef() { --ReferenceCount; }
    unsigned long GetRefCount() const { return ReferenceCount; }
    void ReleaseTemporary()
    {
        DecRef();
        if (GetRefCount() == 0)
            delete this;
    }
};

class CShaderBase { public:                            // vtable 0x0129A030
    virtual ~CShaderBase() { }
};

class CPixelShader : public CShaderBase { public:             // vtable 0x0129A054
    CPixelShaderData* Data;
private:
    CPixelShader(IDirect3DPixelShader9* shader, const CArray<long>& constIndices, const CCharString& name);   // 0x00A5ECB0 (private, AAE)
    friend class CShaderRenderManager;
public:
    CPixelShader(const CPixelShader& other) : Data(other.Data) { if (Data) ++Data->ReferenceCount; }
    virtual ~CPixelShader()
    {
        if (Data)
            Data->ReleaseTemporary();
    }
};

class CShaderRenderManager { public:
    unsigned char     _pad000[0x1d4];
    IDirect3DDevice9* D3DDevice;                // +0x1d4
    unsigned char     _pad1d8[0x1e8];
    CNameIndexMap     PSConstIndexMap;          // +0x3c0 (PSConstNames +0x3b4, its map at +0xc)
private:                                        // private (Ego_r.pdb / FableWin.pdb AAE)
    CPixelShader CreatePixelShader(const CArray<unsigned long>& code, const CArray<CCharString>& constNames, const CCharString& name);
};

CPixelShader CShaderRenderManager::CreatePixelShader(const CArray<unsigned long>& code, const CArray<CCharString>& constNames, const CCharString& name)
{
    IDirect3DPixelShader9* shader = 0;
    D3DDevice->lpVtbl->CreatePixelShader(D3DDevice, code.GetAsCArray(), &shader);
    CArray<long> indices;
    for (unsigned long i = 0; i < constNames.size(); ++i) {
        CCharString constName(constNames[i]);
        long index = PSConstIndexMap.GetIndex(constName);
        if (index != -1)
            indices.push_back(index);
    }
    CPixelShader result(shader, indices, name);
    return result;
}