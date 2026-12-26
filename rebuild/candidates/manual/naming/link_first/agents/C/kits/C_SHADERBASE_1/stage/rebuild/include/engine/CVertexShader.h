#ifndef FABLE_ENGINE_CVERTEXSHADER_H
#define FABLE_ENGINE_CVERTEXSHADER_H
#ifdef FABLE_RETAIL_CVERTEXSHADER
// Retail opt-in (chunk 723): CVertexShader : CShaderBase (RTTI), vtable 0x0129B3D0: slot 0 ??_G 0x009C1AE0, slot 1 GetDebugName
// 0x00987CF0, slot 2 CountReferences 0x009BE210. 8 bytes: vptr + CVertexShaderData* Data (+0x04). The destructor is the
// CPixelShader one with the count at +0x10 (Ego_r.pdb CVertexShaderData: VertexDeclaration +4, VertexShader +8, FormatDecl +0xC,
// ReferenceCount +0x10): expanded in 0x00B71880 / 0x00B67920 (`dec dword ptr [ecx+10h]`).
#include "rebuild_abi.h"
#include "engine/CShaderBase.h"
struct IDirect3DVertexDeclaration9;
struct IDirect3DVertexShader9;
struct _D3DVERTEXELEMENT9;
class CVertexShader;
#ifdef FABLE_RETAIL_CVERTEXSHADERDATA
// Opt-in (row 0x00A63020): RTTI .?AVCVertexShaderData@@ : CBaseClassNonCopyable : CBaseClass; same layout (the base has no members).
#include "engine/CBaseClassNonCopyable.h"
class CVertexShaderData : public CBaseClassNonCopyable {
#else
class CVertexShaderData {
#endif
    friend class CVertexShader;
#ifdef FABLE_RETAIL_CVERTEXSHADERDATA_DTOR_BODY
    FABLE_FORCEINLINE virtual ~CVertexShaderData();                             // the body stands below
#else
    virtual ~CVertexShaderData();                                        // slot 0 (deleting dtor called with 1); ??1 EAE (private)
#endif
public:
    IDirect3DVertexDeclaration9* VertexDeclaration;                      // +0x04
    IDirect3DVertexShader9*      VertexShader;                           // +0x08
    _D3DVERTEXELEMENT9*          FormatDecl;                             // +0x0C
    unsigned long                ReferenceCount;                         // +0x10
private:
#ifdef FABLE_RETAIL_CVERTEXSHADERDATA
    // Ego_r.pdb 0x00BCEDD0 ??0CVertexShaderData@@AAE@PAUIDirect3DVertexDeclaration9@@PAUIDirect3DVertexShader9@@PBU_D3DVERTEXELEMENT9@@ABVCCharString@@3@Z,
    // expanded by retail in 0x00A63020; the two names are not stored.
#ifdef FABLE_RETAIL_CVERTEXSHADERDATA_CTOR_DECL
    CVertexShaderData(IDirect3DVertexDeclaration9* declaration, IDirect3DVertexShader9* shader, const _D3DVERTEXELEMENT9* format, const CCharString& name, const CCharString& constantLayout);   // 0x00A62FC0
#else
    CVertexShaderData(IDirect3DVertexDeclaration9* declaration, IDirect3DVertexShader9* shader, const _D3DVERTEXELEMENT9* format, const CCharString&, const CCharString&)
        : VertexDeclaration(declaration), VertexShader(shader), FormatDecl(const_cast<_D3DVERTEXELEMENT9*>(format)), ReferenceCount(1) { }
#endif
#endif
    void AddReference() { ++ReferenceCount; }                            // ?AddReference@CVertexShaderData@@AAEXXZ
    unsigned long CountReferences() const { return ReferenceCount; }     // ?CountReferences@CVertexShaderData@@ABEKXZ
    void Release() { --ReferenceCount; if (CountReferences() == 0) delete this; }   // ?Release@CVertexShaderData@@AAEXXZ
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CVertexShaderData) == 0x14);
#ifdef FABLE_RETAIL_CVERTEXSHADERDATA_DTOR_BODY
// Opt-in: the destructor as retail expands it in the deleting destructor 0x00A630D0, so that a unit which writes the class table writes the same copy of it.
// IUnknown is the interface of engine/Direct3DSurface9.h; Release is its slot 2.
#include "engine/Direct3DSurface9.h"
struct IDirect3DVertexDeclaration9 : public IUnknown { };
struct IDirect3DVertexShader9 : public IUnknown { };
FABLE_FORCEINLINE CVertexShaderData::~CVertexShaderData()
{
    if (VertexShader)
        VertexShader->Release();
    if (VertexDeclaration)
        VertexDeclaration->Release();
}
#endif
class CVertexShader : public CShaderBase {
public:
    CVertexShader();                                                     // 0x00A62FB0 ??0CVertexShader@@QAE@XZ
#ifdef FABLE_RETAIL_CVERTEXSHADER_COPYCTOR
    // Retail opt-in (wfE6, row 0x00B73760 CEngineWaterRenderer ctor): FableWin.pdb ??0CVertexShader@@QAE@ABV0@@Z (debug 0x02C93850), inline
    // in retail: the push_back expansions construct in place `mov [ecx],0129B3D0h ; mov eax,[eax+4] ; mov [ecx+4],eax ; test ; inc [eax+10h]`
    // (0x00B73C43..0x00B73C53). Same text as FABLE_RETAIL_CPIXELSHADER_COPYCTOR.
    CVertexShader(const CVertexShader& other) : Data(other.Data) { if (Data) Data->AddReference(); }
#endif
    // operator= (??4CVertexShader@@QAEABV0@ABV0@@Z, inline): drops the old reference through a local copy of Data
    // (`mov ecx,[x+4] ; test ; dec [ecx+10h]`, 0x00BC14E0 / 0x00B8B630), then shares the other's data.
    const CVertexShader& operator=(const CVertexShader& other)
    {
        CVertexShaderData* data = Data;
        if (data) {
            if (--data->ReferenceCount == 0)
                delete data;
        }
        Data = other.Data;
        Data->AddReference();
        return *this;
    }
    // The destructor releases through CVertexShaderData::Release: by-value temporaries expand it as
    // `mov esi,[eax+10h] ; dec esi ; mov [eax+10h],esi` (0x00BC14E0); out of line at 0x009BE1E0.
#ifdef FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_DATA
    // Opt-in: the same release through a local copy of Data. Always expanded, so the unit's deleting destructor equals its home 0x009C1AE0.
    FABLE_FORCEINLINE virtual ~CVertexShader()
    {
        CVertexShaderData* data = Data;
        if (data) {
            if (--data->ReferenceCount == 0)
                delete data;
        }
    }
#else
    virtual ~CVertexShader()                                             // slot 0  ??_G 0x009C1AE0
    {
        if (Data)
            Data->Release();
    }
#endif
#ifndef FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE   // retail's slot 1 is CShaderBase's 0x00987CF0; the override exists in the debug PDB only
    virtual CCharString GetDebugName() const;                            // slot 1  ?GetDebugName@CVertexShader@@UBE?AVCCharString@@XZ
#endif
    IDirect3DVertexShader9* GetD3DVertexShader() const;                  // ?GetD3DVertexShader@CVertexShader@@QBEPAUIDirect3DVertexShader9@@XZ
#ifdef FABLE_RETAIL_CVERTEXSHADER_UNINITIALISE
    // Opt-in (row 0x00B8DA80): ?Uninitialise@CVertexShader@@QAEXXZ (Ego_d.pdb; FableWin.pdb has it in Engine_Occlusion_Manager.obj), expanded in retail.
    void Uninitialise()
    {
        CVertexShaderData* data = Data;
        if (data) {
            if (--data->ReferenceCount == 0)
                delete data;
        }
        Data = 0;
    }
#endif
private:
#ifdef FABLE_RETAIL_CVERTEXSHADER_CREATE_CTOR
    // Opt-in: the private creating constructor (0x00A63020, Ego_r.pdb 0x00BCEE30 ??0CVertexShader@@AAE@ABV?$CArray@K@@PBU_D3DVERTEXELEMENT9@@ABVCCharString@@2@Z). Declaration only.
    CVertexShader(const CArray<unsigned long>& code, const _D3DVERTEXELEMENT9* declaration, const CCharString& name, const CCharString& constantLayout);
    friend class CShaderResource;
#endif
    virtual unsigned long CountReferences();                             // slot 2  0x009BE210 ?CountReferences@CVertexShader@@EAEKXZ
public:
    CVertexShaderData* Data;                                             // +0x04
};
FABLE_STATIC_ASSERT_AT(58, sizeof(CVertexShader) == 0x8);
#else // flattened Ego_r layout (the landed default, unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CVertexShader = 0x8.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

struct CVertexShaderData;

#pragma pack(push, 1)
class CVertexShader {
public:
    void*              __vftable;                            // +0x00 vptr, or first dword of a flattened base subobject
    CVertexShaderData* Data;                                 // +0x04
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(78, sizeof(CVertexShader) == 0x8);
FABLE_STATIC_ASSERT_AT(79, offsetof(CVertexShader, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(80, offsetof(CVertexShader, Data) == 0x4);
#endif // FABLE_RETAIL_CVERTEXSHADER

#endif // FABLE_ENGINE_CVERTEXSHADER_H
