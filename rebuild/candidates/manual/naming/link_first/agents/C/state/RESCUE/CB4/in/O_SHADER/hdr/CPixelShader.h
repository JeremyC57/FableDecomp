#ifndef FABLE_ENGINE_CPIXELSHADER_H
#define FABLE_ENGINE_CPIXELSHADER_H
// Hand-written (chunk 723): CPixelShader : CShaderBase (RTTI), vtable 0x0129A054: slot 0 ??_G 0x0098C3D0, slot 1 GetDebugName
// 0x00987CF0, slot 2 CountReferences 0x00987EE0. 8 bytes: vptr + the shared CPixelShaderData* Data (+0x04). The destructor drops
// one reference on Data and deletes it (virtual, flag 1) at zero, in the landed ??_G 0x0098C3D0 shape: null test on a local copy,
// `dec [Data+8]`; expanded inline by every owner (0x00B36EC0, 0x00B67920, 0x00B71880). CPixelShaderData: Ego_r.pdb, 0x14 bytes.
// Functions: Ego_r.pdb / FableWin.pdb publics.
#include "rebuild_abi.h"
#include "engine/CShaderBase.h"
struct IDirect3DPixelShader9;
class CPixelShader;
#ifdef FABLE_RETAIL_CPIXELSHADERDATA
// Retail opt-in (chunk 761, row 0x00A5EC10 ~CPixelShaderData): RTTI .?AVCPixelShaderData@@ : CBaseClassNonCopyable : CBaseClass
// (ghidra_out/rtti_bases.tsv); the destructor tail-jumps ~CBaseClassNonCopyable 0x0099A300. Same layout (the base has no members).
#include "engine/CBaseClassNonCopyable.h"
class CPixelShaderData : public CBaseClassNonCopyable {
#else
class CPixelShaderData {
#endif
    friend class CPixelShader;
#ifdef FABLE_RETAIL_CPIXELSHADERDATA_DTOR_BODY
    FABLE_FORCEINLINE virtual ~CPixelShaderData();                             // the body stands below
#else
    virtual ~CPixelShaderData();                                         // slot 0 (deleting dtor called with 1); ??1 EAE (private)
#endif
public:
    IDirect3DPixelShader9* PixelShader;                                  // +0x04
    unsigned long          ReferenceCount;                               // +0x08
    unsigned long          ConstCount;                                   // +0x0C
    long*                  ConstIndices;                                 // +0x10
private:
#ifdef FABLE_RETAIL_CPIXELSHADER_CREATE_CTOR
    // Ego_r.pdb 0x00BCF820 ??0CPixelShaderData@@AAE@PAUIDirect3DPixelShader9@@ABV?$CArray@J@@ABVCCharString@@@Z. Declaration only.
    CPixelShaderData(IDirect3DPixelShader9* shader, const CArray<long>& constIndices, const CCharString& name);   // 0x00A5EC40
#endif
    void AddReference() { ++ReferenceCount; }                            // ?AddReference@CPixelShaderData@@AAEXXZ
    unsigned long CountReferences() const { return ReferenceCount; }     // ?CountReferences@CPixelShaderData@@ABEKXZ
    void Release() { --ReferenceCount; if (CountReferences() == 0) delete this; }   // ?Release@CPixelShaderData@@AAEXXZ
};
FABLE_STATIC_ASSERT_AT(32, sizeof(CPixelShaderData) == 0x14);
#ifdef FABLE_RETAIL_CPIXELSHADERDATA_DTOR_BODY
// Opt-in: the destructor as retail expands it in the deleting destructor 0x00A5ED00, so that a unit which writes the class table writes the same copy of it.
// IUnknown is the interface of engine/Direct3DSurface9.h; Release is its slot 2.
#include "engine/Direct3DSurface9.h"
struct IDirect3DPixelShader9 : public IUnknown { };
void __cdecl operator delete[](void* block);                         // 0x00BFEB1C
FABLE_FORCEINLINE CPixelShaderData::~CPixelShaderData()
{
    if (PixelShader)
        PixelShader->Release();
    delete[] ConstIndices;
}
#endif
class CPixelShader : public CShaderBase {
public:
#ifdef FABLE_RETAIL_CPIXELSHADER_CTOR_INLINE
    CPixelShader() : Data(0) { }                                       // Opt-in: expanded where retail expands it
#else
    CPixelShader();                                                      // 0x00A5EC00 ??0CPixelShader@@QAE@XZ
#endif
#ifdef FABLE_RETAIL_CPIXELSHADER_COPYCTOR
    // Retail opt-in (row 0x00B5FAB0): FableWin.pdb ??0CPixelShader@@QAE@ABV0@@Z, inline in retail: share the data, add a reference.
    CPixelShader(const CPixelShader& other) : Data(other.Data) { if (Data) Data->AddReference(); }
#endif
    // operator= (??4CPixelShader@@QAEXABV0@@Z, returns void; out of line at 0x00987E50): release and null Data through a local
    // copy, then share the other's data.
    void operator=(const CPixelShader& other)
    {
        CPixelShaderData* data = Data;
        if (data) {
            if (--data->ReferenceCount == 0)
                delete data;
            Data = 0;
        }
        Data = other.Data;
        Data->AddReference();
    }
#ifdef FABLE_RETAIL_CPIXELSHADER_DTOR_DECL
    // Opt-in (row 0x00987E20): the destructor declared only; the row defines it.
    virtual ~CPixelShader();
#elif defined(FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_COPY)
    // Opt-in: the same release through a local copy of Data. Always expanded, so the unit's deleting destructor equals its home 0x0098C3D0.
    FABLE_FORCEINLINE virtual ~CPixelShader()
    {
        CPixelShaderData* data = Data;
        if (data) {
            if (--data->ReferenceCount == 0)
                delete data;
        }
    }
#else
    virtual ~CPixelShader()                                              // slot 0  ??_G 0x0098C3D0; out of line 0x00987E20
    {
        if (Data)
            Data->Release();
    }
#endif
#ifndef FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE   // retail's slot 1 is CShaderBase's 0x00987CF0; the override exists in the debug PDB only
    virtual CCharString GetDebugName() const;                            // slot 1  ?GetDebugName@CPixelShader@@UBE?AVCCharString@@XZ
#endif
    IDirect3DPixelShader9* GetD3DPixelShader() const;                    // ?GetD3DPixelShader@CPixelShader@@QBEPAUIDirect3DPixelShader9@@XZ
    bool IsInitialised() const;                                          // ?IsInitialised@CPixelShader@@QBE_NXZ
#ifdef FABLE_RETAIL_PIXEL_SHADER_UNINITIALISE_PASS33
    // FableWin 03032B40. The null assignment follows the last-release callback.
    void Uninitialise()
    {
        if (Data)
            Data->Release();
        Data = 0;
    }
#else
    void Uninitialise();                                                 // ?Uninitialise@CPixelShader@@QAEXXZ
#endif
private:
#ifdef FABLE_RETAIL_CPIXELSHADER_CREATE_CTOR
    // Opt-in: the private creating constructor (0x00A5ECB0, Ego_r.pdb 0x00BCF8A0 ??0CPixelShader@@AAE@PAUIDirect3DPixelShader9@@ABV?$CArray@J@@ABVCCharString@@@Z). Declaration only.
    CPixelShader(IDirect3DPixelShader9* shader, const CArray<long>& constIndices, const CCharString& name);
    friend class CShaderRenderManager;
#endif
    virtual unsigned long CountReferences();                             // slot 2  0x00987EE0 ?CountReferences@CPixelShader@@EAEKXZ
public:
    CPixelShaderData* Data;                                              // +0x04
};
FABLE_STATIC_ASSERT_AT(67, sizeof(CPixelShader) == 0x8);

#endif // FABLE_ENGINE_CPIXELSHADER_H
