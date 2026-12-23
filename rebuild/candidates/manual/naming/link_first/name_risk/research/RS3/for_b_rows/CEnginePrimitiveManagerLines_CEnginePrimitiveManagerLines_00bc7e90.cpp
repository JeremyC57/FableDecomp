// CEnginePrimitiveManagerLines::CEnginePrimitiveManagerLines -- constructs line manager, registers EnableLines, and acquires VSHADER_TRANSFORM_COL_TEX0; retail00bc7e90 210bytes. Shader header is a flat record with no constructors/destructor, so this polymorphic method model follows its same8byte layout and existing landed destructor00bc9a00. Calls base00bacdb0, shader null ctor00a62fb0, string ctor/dtor0099ebf0/0099eae0, enable hook00bacd80, shader resource getter00a5d5f0. Global01436e98 resource+2a28. Getter uses explicit hidden-result ABI: it placement-constructs the shader in caller storage and returns its address; caller destroys that result after assignment.
// Leaf: ??0CEnginePrimitiveManagerLines@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Name fix (PLAN3 S2_PMC, Ego_r.pdb / FableWin.pdb): this constructor and its base constructor CEnginePrimitiveManager 0x00BACDB0 take the scene list as
//   `CArray<CEngineScene*>&` (both PDB sets for both); the row passed a stand-in pointer of the same width, so the bytes are unchanged.
// NF46 (round 7): the 0x01436E98 global is NEngineInternal::GPResourceManager (Ego_r.pdb / FableWin.pdb
// ?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A); vertex shader resource +0x2A28 = CEngineResourceManager::VShaderResources[13]
// (FableWin.pdb inline GetVShaderResource). Shader classes from the shared headers (CShaderResource::GetVertexShader const by value,
// Ego_r.pdb / FableWin.pdb); were a local CEngineData / g_pEngineData stand-in, a CVertexShader model and an explicit
// hidden-result call.
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADER
#include "fable_string.h"
#include "engine/CVertexShader.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderResource.h"
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }   // 0x01436E98
struct CEngineSceneArray;
template <class T> class CArray;                  // engine/CArray.h (forward declaration only): the scene list the PDB constructors take
class CEngineScene;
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
class CEnginePrimitiveManager { public:
    virtual ~CEnginePrimitiveManager();
    virtual CEngineInternalPrimitiveBase *CreateInternalPrimitive(EEnginePrimitiveType) = 0;   // slot 1
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList &) const = 0;                      // slot 2
    virtual void FrameStart();                                                                 // slot 3  0x00BACD90
    virtual void FrameEnd();                                                                   // slot 4  0x00BACDA0
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase &, ERenderPassType);               // slot 5  0x00B4A450
    virtual void RenderBoundingVolume(CEngineSubPrimitiveBase &);                              // slot 6  0x00B4A460
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase &, EEngineRenderLayer, CEngineSubPrimitiveChain &) = 0; // slot 7
    virtual ERendered RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase &);           // slot 8  0x00B38810
    virtual bool PreloadPrimitive(CEngineInternalPrimitiveBase &, const C3DVector &, unsigned long); // slot 9  0x00B38820
    virtual void Render2DPrimitive(CEngineInternalPrimitiveBase &, CEngineSubPrimitiveChain &, ESubPrimitiveType); // slot 10  0x00B38830
    virtual void RenderNonsortedPrimitives();                                                  // slot 11  0x00B38840
    virtual void AddStaticShadowData(CEngineInternalPrimitiveBase &, NEngineShadowRenderer::CShadowSceneContext &); // slot 12  0x00B38850
public:
 
 CEngineSceneArray* SceneList;bool Enable;
 CEnginePrimitiveManager(CArray<CEngineScene*>&); //00bacdb0
 void AddEnableConsoleVariable(const CCharString&); //00bacd80, retail no-op
};
class CEnginePrimitiveManagerLines : public CEnginePrimitiveManager {
public:
    // slot 0: the implicit destructor, 0x00BC99E0
    virtual CEngineInternalPrimitiveBase *CreateInternalPrimitive(EEnginePrimitiveType);       // slot 1  0x00BC7E50
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList &) const;                          // slot 2  0x00BC97C0
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase &, EEngineRenderLayer, CEngineSubPrimitiveChain &); // slot 7  0x00BC9800
private: public:
 CVertexShader VertexShader;
 CEnginePrimitiveManagerLines(CArray<CEngineScene*>&);
};
CEnginePrimitiveManagerLines::CEnginePrimitiveManagerLines(CArray<CEngineScene*>& scenes):CEnginePrimitiveManager(scenes),VertexShader()
{
 { CCharString name("EnableLines",-1); AddEnableConsoleVariable(name); }
 VertexShader = NEngineInternal::GPResourceManager->GetVShaderResource((EShaderBankNo)13)->GetVertexShader("VSHADER_TRANSFORM_COL_TEX0");
}
