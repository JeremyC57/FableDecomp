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
    virtual ~CPixelShaderData();                                         // slot 0 (deleting dtor called with 1); ??1 EAE (private)
public:
    IDirect3DPixelShader9* PixelShader;                                  // +0x04
    unsigned long          ReferenceCount;                               // +0x08
    unsigned long          ConstCount;                                   // +0x0C
    long*                  ConstIndices;                                 // +0x10
private:
    void AddReference() { ++ReferenceCount; }                            // ?AddReference@CPixelShaderData@@AAEXXZ
    unsigned long CountReferences() const { return ReferenceCount; }     // ?CountReferences@CPixelShaderData@@ABEKXZ
    void Release() { --ReferenceCount; if (CountReferences() == 0) delete this; }   // ?Release@CPixelShaderData@@AAEXXZ
};
FABLE_STATIC_ASSERT(sizeof(CPixelShaderData) == 0x14);
class CPixelShader : public CShaderBase {
public:
    CPixelShader();                                                      // 0x00A5EC00 ??0CPixelShader@@QAE@XZ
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
    virtual ~CPixelShader()                                              // slot 0  ??_G 0x0098C3D0; out of line 0x00987E20
    {
        if (Data)
            Data->Release();
    }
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
    virtual unsigned long CountReferences();                             // slot 2  0x00987EE0 ?CountReferences@CPixelShader@@EAEKXZ
public:
    CPixelShaderData* Data;                                              // +0x04
};
FABLE_STATIC_ASSERT_AT(67, sizeof(CPixelShader) == 0x8);

#endif // FABLE_ENGINE_CPIXELSHADER_H
