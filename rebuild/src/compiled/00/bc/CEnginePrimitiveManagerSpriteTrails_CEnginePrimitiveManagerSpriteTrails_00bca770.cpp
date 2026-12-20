// CEnginePrimitiveManagerSpriteTrails::CEnginePrimitiveManagerSpriteTrails(CArray<CEngineScene*>&) -- initializes scene, shader and vertex-buffer pool; retail 00BCA770, 271 bytes. RTTI COL/CHD for VT 012A6A10 proves the zero-offset chain SpriteTrails -> Manager -> RenderUtil -> NonCopyable -> BaseClass; PDB signatures and retail constructor bodies establish each base constructor/dtor. The Manager vtable 012A53E8 has 13 real slots and the derived table overrides slots 0,1,2,5,7. Donor CEngine/CVertexShader/CShaderDataBank headers are included under aliases; retail engine resource is at +0x2A28, unlike donor engine extent. Pool vptrs 012A69DC/012A69EC are documented ABI views with three untyped native entries, not invented methods. Calls: 00BACDB0 manager ctor, 00A62FB0 shader ctor, 00BF2880 CEngineTreeFilerBase ctor, 00BF3180 tree Initialise(3), 00BACD80 enable hook, 0099EBF0/0099EAE0 CCharString ctor/dtor, 00A5D5F0 by-value GetVertexShader(const CCharString&). Strings are retail literals.
// Leaf: ??0CEnginePrimitiveManagerSpriteTrails@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
#include "fable_compiler.h"
// NF46 (round 7): the 0x01436E98 global is NEngineInternal::GPResourceManager (Ego_r.pdb / FableWin.pdb
//   ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A) on engine/CEngineResourceManager.h (retail branch); the shader resource
//   read at +0x2A28 is its VShaderResources[13] (retail +0x29C0 + 8 * bank, FableWin.pdb inline GetVShaderResource). Was g_pEngineData typed as a
//   CEngineResourceAccessorNativeView over a renaming-macro CEngine (CEngine_PDB) donor block.
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#include "engine/CEngineResourceManager.h"
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98
#define CVertexShader CVertexShader_PDB
#include "engine/CVertexShader.h"
#undef CVertexShader
#define CShaderDataBank CShaderDataBank_PDB
#include "engine/CShaderDataBank.h"
#undef CShaderDataBank
#include "fable_string.h"

#ifndef _MSC_VER
#define __forceinline inline
#endif

class CEngineScene;
template<class T> class CArray;
class CEngineInternalPrimitiveBase;
class CEngineSubPrimitiveBase;
class CEngineSubPrimitiveChain;
class CEnginePrimitiveTypeList;
class C3DVector;
struct CNodeHeader;
struct IDirect3DVertexDeclaration9;
struct IDirect3DVertexShader9;
struct _D3DVERTEXELEMENT9;
namespace NEngineShadowRenderer { class CShadowSceneContext; }

enum ERendered { ERenderedNativeView = 0 };
enum EEngineRenderLayer { EEngineRenderLayerNativeView = 0 };
enum EEnginePrimitiveType { EEnginePrimitiveTypeNativeView = 0 };
enum ERenderPassType { ERenderPassTypeNativeView = 0 };
enum ESubPrimitiveType { ESubPrimitiveTypeNativeView = 0 };
enum EVertexType { EVertexTypeNativeView = 0 };

// RTTI COL/CHD for vtable 012A6A10 gives the zero-offset chain
// SpriteTrails -> Manager -> RenderUtil -> NonCopyable -> BaseClass. The two
// engine PDB headers flatten that ancestry; keep its real virtual destructors
// and constructors here, with no synthetic members in these bases.
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
struct CBaseClassNonCopyable : CBaseClass {
protected:
    CBaseClassNonCopyable(); // FableWin PDB 03044740; retail native base initializer 0099A2F0
    virtual ~CBaseClassNonCopyable(); // FableWin PDB 030447B0
};
struct CEnginePrimitiveRenderUtil : CBaseClassNonCopyable {
    CEnginePrimitiveRenderUtil(); // FableWin PDB 02DBE420; retail 00B8B5E0
    virtual ~CEnginePrimitiveRenderUtil(); // FableWin PDB 02CED260; retail vtable slot 00B8B600
};

// Manager extends the actual RenderUtil base chain and owns only the fields
// proven at +4/+8 by BACDB0; native base extent remains 0x0C.
class CEnginePrimitiveManager : public CEnginePrimitiveRenderUtil { public:
    virtual ~CEnginePrimitiveManager();
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType) = 0;
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList&) const = 0;
    virtual void FrameStart();
    virtual void FrameEnd();
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType);
    virtual void RenderBoundingVolume(CEngineSubPrimitiveBase&);
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase&, EEngineRenderLayer, CEngineSubPrimitiveChain&) = 0;
    virtual ERendered RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase&);
    virtual bool PreloadPrimitive(CEngineInternalPrimitiveBase&, const C3DVector&, unsigned long);
    virtual void Render2DPrimitive(CEngineInternalPrimitiveBase&, CEngineSubPrimitiveChain&, ESubPrimitiveType);
    virtual void RenderNonsortedPrimitives();
    virtual void AddStaticShadowData(CEngineInternalPrimitiveBase&, NEngineShadowRenderer::CShadowSceneContext&);
    CArray<CEngineScene*>* Scenes;
    bool Enable;
    CEnginePrimitiveManager(CArray<CEngineScene*>&); // 00BACDB0
    void AddEnableConsoleVariable(const CCharString&); // 00BACD80, retail hook
};

class CShaderBase {
protected:
    CShaderBase(); // FableWin PDB: 02C938E0
    FABLE_FORCEINLINE virtual ~CShaderBase() { } // FableWin PDB: 02C8DBF0, empty body
    virtual CCharString GetDebugName() const; // FableWin PDB: 02C8DC10
};

struct CVertexShaderDataTestFactory;
struct CVertexShaderData {
    virtual ~CVertexShaderData(); // FableWin PDB: 032F39A0
    IDirect3DVertexDeclaration9* VertexDeclaration; // +04
    IDirect3DVertexShader9* VertexShader; // +08
    const _D3DVERTEXELEMENT9* FormatDecl; // +0C
    unsigned long ReferenceCount; // +10
    void ReleaseReference() { if (--ReferenceCount == 0) delete this; }
private:
    CVertexShaderData(IDirect3DVertexDeclaration9*, IDirect3DVertexShader9*,
        const _D3DVERTEXELEMENT9*, const CCharString&, const CCharString&); // genuine private FableWin PDB ctor 032F3880
    friend struct CVertexShaderDataTestFactory;
};

// CVertexShader.h is a flattened donor record; retail RTTI/vtable plus PDB
// signatures prove the real CShaderBase -> CVertexShader virtual hierarchy.
class CVertexShader : public CShaderBase { public:
    CVertexShaderData* Data;
    CVertexShader(); // retail helper 00A62FB0; FableWin PDB 032F34F0
    CVertexShader(const CVertexShader& other) : CShaderBase(other), Data(other.Data) {
        if (Data) ++Data->ReferenceCount;
    }
    CVertexShader& operator=(const CVertexShader& other) {
        if (Data) Data->ReleaseReference();
        Data = other.Data;
        ++Data->ReferenceCount;
        return *this;
    }
    FABLE_FORCEINLINE virtual ~CVertexShader() { if (Data) Data->ReleaseReference(); }
    virtual CCharString GetDebugName() const; // PDB: 032F37E0
    virtual unsigned long CountReferences(); // PDB: 009AD1C0
};

struct CShaderResourceTestFactory;
class CShaderResource {
public:
    virtual ~CShaderResource();
    const CShaderDataBank_PDB* ShaderBank; // +04
    unsigned char NativeShaderArray[0x10]; // +08, retail CArray<CShaderBase*>
    unsigned char NativeVertexShaderInput[0x1c]; // +18, donor input is 0x24; retail setters begin at +34
    const _D3DVERTEXELEMENT9* VertexShaderDeclaration; // +34
    EVertexType VertexFormat; // +38
    CVertexShader* GetVertexShader(CVertexShader* result, const CCharString&) const; // ABI view of FableWin PDB by-value method 032EA750; hidden result, retail helper 00A5D5F0
private:
    CShaderResource(); // genuine private FableWin PDB default ctor 032E99A0
    friend struct CShaderResourceTestFactory;
};

#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_PASS31_TREEFILER_CONSTRUCTOR
#define FABLE_RETAIL_CENGINETREEFILER_INITIALISE
#include "engine/CEngineTreeFiler.h"   // CEngineTreeFilerBase: out-of-line ctor 0x00BF2880, Initialise 0x00BF3180 (LF3_TREEFILER_1, shared model)

extern char CEngineDynamic3DResourceManagerNativeVTable[]; // 012A69DC, three audited native slots
extern char CEngineVertexBufferPoolNativeVTable[]; // 012A69EC, three audited native slots

// Native ABI projection from the donor's CEngineDynamic3DResourceManager<...>
// layout: AllocCount/+4, FreePoolMem/+8, TotalMemAllocated/+C, tree filer/+10.
// The actual three vtable targets are known but their signatures are not in PDB;
// the explicit vptr is therefore data, not invented C++ virtual methods.
struct CEngineDynamic3DResourceManagerNativeView {
    void* NativeVptr;
    long AllocCount;
    long FreePoolMem;
    long TotalMemAllocated;
    CEngineTreeFilerBase ResourceMappingTree;
    FABLE_FORCEINLINE CEngineDynamic3DResourceManagerNativeView()
        : NativeVptr(CEngineDynamic3DResourceManagerNativeVTable), ResourceMappingTree() {
        AllocCount = 0;
        FreePoolMem = 0;
        TotalMemAllocated = 0;
        ResourceMappingTree.Initialise(3);
    }
};
struct CEngineVertexBufferPoolNativeView : CEngineDynamic3DResourceManagerNativeView {
    long SizeGranularity;
    FABLE_FORCEINLINE CEngineVertexBufferPoolNativeView()
        : CEngineDynamic3DResourceManagerNativeView() {
        NativeVptr = CEngineVertexBufferPoolNativeVTable;
        SizeGranularity = 0x400;
    }
};

class CEnginePrimitiveManagerSpriteTrails : public CEnginePrimitiveManager { public:
    CVertexShader VertexShaderZSortedUnlit; // +0x0C, PDB layout
    CEngineVertexBufferPoolNativeView VertexBufferPool; // +0x14, PDB layout / native vptr audit
    CEnginePrimitiveManagerSpriteTrails(CArray<CEngineScene*>&);
    virtual ~CEnginePrimitiveManagerSpriteTrails();
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType);
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList&) const;
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType);
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase&, EEngineRenderLayer, CEngineSubPrimitiveChain&);
};

// The donor CEngine ends at 0x188. Retail code follows its global pointer at
// 01436E98 and loads the shader resource at +0x2A28; keep donor state aliased,
// then expose only that proven native field in this projection.

CEnginePrimitiveManagerSpriteTrails::CEnginePrimitiveManagerSpriteTrails(
    CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManager(scenes), VertexShaderZSortedUnlit(), VertexBufferPool()
{
    {
        CCharString name("EnableSpriteTrails", -1);
        AddEnableConsoleVariable(name);
    }
    {
        CCharString name("VSHADER_TRANSFORM_COL_TEX0", -1);
        union ShaderReturnStorage {
            unsigned char Bytes[sizeof(CVertexShader)];
            void* Alignment;
        } result;
        CVertexShader* temporary = reinterpret_cast<CVertexShader*>(result.Bytes);
        const CShaderResource* resource = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)13);
        CVertexShader* shader = resource->GetVertexShader(temporary, name);
        VertexShaderZSortedUnlit = *shader;
        temporary->CVertexShader::~CVertexShader();
    }
}

#ifdef _MSC_VER
typedef char CShaderBaseNativeSize[(sizeof(CShaderBase) == 4) ? 1 : -1];
typedef char CVertexShaderNativeSize[(sizeof(CVertexShader) == 8) ? 1 : -1];
typedef char CVertexShaderDataNativeSize[(sizeof(CVertexShaderData) == 0x14) ? 1 : -1];
typedef char CEngineTreeFilerBaseNativeSize[(sizeof(CEngineTreeFilerBase) == 8) ? 1 : -1];
typedef char CEngineDynamicManagerNativeSize[(sizeof(CEngineDynamic3DResourceManagerNativeView) == 0x18) ? 1 : -1];
typedef char CEngineVertexBufferPoolNativeSize[(sizeof(CEngineVertexBufferPoolNativeView) == 0x1c) ? 1 : -1];
typedef char CEnginePrimitiveManagerBaseNativeSize[(sizeof(CEnginePrimitiveManager) == 0x0c) ? 1 : -1];
typedef char CBaseClassNativeSize[(sizeof(CBaseClass) == 4) ? 1 : -1];
typedef char CBaseClassNonCopyableNativeSize[(sizeof(CBaseClassNonCopyable) == 4) ? 1 : -1];
typedef char CEnginePrimitiveRenderUtilNativeSize[(sizeof(CEnginePrimitiveRenderUtil) == 4) ? 1 : -1];
typedef char CEnginePrimitiveManagerSpriteTrailsNativeSize[(sizeof(CEnginePrimitiveManagerSpriteTrails) == 0x30) ? 1 : -1];
#endif