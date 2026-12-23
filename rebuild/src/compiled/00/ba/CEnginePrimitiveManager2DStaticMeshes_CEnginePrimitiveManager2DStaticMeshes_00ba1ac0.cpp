// CEnginePrimitiveManager2DStaticMeshes::CEnginePrimitiveManager2DStaticMeshes(CArray<CEngineScene*>& scenes) -- base CEnginePrimitiveManagerStaticMeshesBase(scenes), then add the "Enable2DStaticMeshes" console variable
// Leaf: ??0CEnginePrimitiveManager2DStaticMeshes@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ba1ac0, 62 bytes, thiscall, `ret 4`, no EH frame.
// Identity (proven): it stores vtable 0x012A5160 (RTTI .?AVCEnginePrimitiveManager2DStaticMeshes@@, direct base CEnginePrimitiveManagerStaticMeshesBase by rtti_bases) and registers "Enable2DStaticMeshes" (0x012A5194); Ego_r.pdb / FableWin.pdb have ??0CEnginePrimitiveManager2DStaticMeshes@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z; caller CEnginePrimitiveRenderer2D::CEnginePrimitiveRenderer2D 0x00B4AC10.
// Callees: CEnginePrimitiveManagerStaticMeshesBase::CEnginePrimitiveManagerStaticMeshesBase(CArray<CEngineScene*>&) 0x00B9ECE0, CCharString::CCharString(const char*, long) 0x0099EBF0 /
//   ~CCharString 0x0099EAE0, CEnginePrimitiveManager::AddEnableConsoleVariable(const CCharString&) 0x00BACD80 (the Ego_r.pdb
//   name; a retail no-op, `ret 4`).
// Shape (family L115): the literal goes through the implicit const char* -> const CCharString& conversion; the temporary
//   lives in the dead argument slot. Classes as in the landed CEnginePrimitiveManager2DSprites constructor 0x00BAD040.
// Destructors (P4A_E1N1, PLAN4 E1 NEQ cluster a): the class's own destructor is left implicit (compiler-generated: both PDBs' type
//   records mark ~CEnginePrimitiveManager2DStaticMeshes compgenx, Ego_r TPI 0x5A38A / FableWin TPI 0x673E6) and
//   the direct base declares its out-of-line destructor CEnginePrimitiveManagerStaticMeshesBase::~CEnginePrimitiveManagerStaticMeshesBase (0x00BA8C70, the landed self), so this unit emits the
//   deleting destructor exactly as retail (a call of the base destructor) for its Option S thin row, and no longer emits inline copies of the
//   intermediate base destructors (they were NEQ against their homes). The constructor's bytes are unchanged (LEAFEQ).
// Types that the virtual functions below name (declarations only)
class C3DVector;
class CEngineInternalPrimitiveBase;
class CEnginePrimitiveTypeList;
class CEngineSubPrimitiveBase;
class CEngineSubPrimitiveChain;
enum EEnginePrimitiveType;
enum EEngineRenderLayer;
enum ERenderPassType;
enum ERendered;
enum ESubPrimitiveType;
namespace NEngineShadowRenderer { class CShadowSceneContext; }
class CCharString { public:
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                // 0x0099EAE0
    void* m_pData;
};
template <class T> class CArray;
class CEngineScene;

#include "engine/CEnginePrimitiveRenderUtil.h"
class CEnginePrimitiveManager : public CEnginePrimitiveRenderUtil {
public:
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
private:
 public:
    virtual ~CEnginePrimitiveManager();
    CArray<CEngineScene*>* SceneList;              // +0x04
    bool                   Enable;                 // +0x08
    CEnginePrimitiveManager(CArray<CEngineScene*>& scenes);   // 0x00BACDB0
    void AddEnableConsoleVariable(const CCharString& name);  // 0x00BACD80
};
class CEnginePrimitiveManagerOcclusionBase : public CEnginePrimitiveManager {
public:
    virtual void RenderBoundingVolume(CEngineSubPrimitiveBase&);
private:
 public:
    CEnginePrimitiveManagerOcclusionBase(CArray<CEngineScene*>& scenes);
};
class CEnginePrimitiveManagerMeshBase : public CEnginePrimitiveManagerOcclusionBase {
 public:
    CEnginePrimitiveManagerMeshBase(CArray<CEngineScene*>& scenes);
};
class CEnginePrimitiveManagerStaticMeshesBase : public CEnginePrimitiveManagerMeshBase {
public:
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType);
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList&) const;
    virtual void FrameStart();
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType);
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase&, EEngineRenderLayer, CEngineSubPrimitiveChain&);
    virtual ERendered RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase&);
    virtual bool PreloadPrimitive(CEngineInternalPrimitiveBase&, const C3DVector&, unsigned long);
private:
    virtual void AddStaticShadowData(CEngineInternalPrimitiveBase&, NEngineShadowRenderer::CShadowSceneContext&);
 public:
    CEnginePrimitiveManagerStaticMeshesBase(CArray<CEngineScene*>& scenes);     // 0x00B9ECE0
    virtual ~CEnginePrimitiveManagerStaticMeshesBase();                          // 0x00BA8C70
};
class CEnginePrimitiveManager2DStaticMeshes : public CEnginePrimitiveManagerStaticMeshesBase {
public:
    virtual CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType);
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList&) const;
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType);
    virtual void Render2DPrimitive(CEngineInternalPrimitiveBase&, CEngineSubPrimitiveChain&, ESubPrimitiveType);
private:
 public:   // vtable 0x012A5160
    CEnginePrimitiveManager2DStaticMeshes(CArray<CEngineScene*>& scenes);
};

CEnginePrimitiveManager2DStaticMeshes::CEnginePrimitiveManager2DStaticMeshes(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManagerStaticMeshesBase(scenes)
{
    AddEnableConsoleVariable("Enable2DStaticMeshes");
}