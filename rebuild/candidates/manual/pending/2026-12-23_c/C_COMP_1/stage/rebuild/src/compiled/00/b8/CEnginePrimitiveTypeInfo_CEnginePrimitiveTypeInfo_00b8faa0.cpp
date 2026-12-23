// CEnginePrimitiveTypeInfo::CEnginePrimitiveTypeInfo() -- both bases (CEngineComponent, CBaseClassNonCopyable at +0x0C), both vtables, the 47 primitive-manager slots cleared
// Leaf: ??0CEnginePrimitiveTypeInfo@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B8FAA0, 48 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtables 0x012A3D4C (the CBaseClassNonCopyable-in-CEnginePrimitiveTypeInfo table) and
//   0x012A3D14 (primary), RTTI .?AVCEnginePrimitiveTypeInfo@@ : CEngineComponent@0, CBaseClassNonCopyable@12; Ego_r.pdb
//   ??0CEnginePrimitiveTypeInfo@@QAE@XZ, PrimitiveManagers CEnginePrimitiveManager*[47] at +0x10 (`rep stosd`, ecx 0x2F).
// Callees: CEngineComponent::CEngineComponent 0x00B59710, CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
// Layout note: engine/CEnginePrimitiveTypeInfo.h flattens both bases into pads; the constructor has to run them, so the
//   class is modelled locally with its RTTI bases (Header debt).
// Shape: the two base constructors, then the slot array cleared by a counted loop, which VC7.1 turns into `rep stosd` (memset puts
//   the `xor eax,eax` before the `lea edi`).
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
// Types that the virtual functions below name (declarations only)
class CCharString;
class CEngineComponentLoadNewSceneParams;
class CEngineComponentParams;
class CEngineComponentRenderParams;
class CBaseClassNonCopyable : public CBaseClass {
protected:
    CBaseClassNonCopyable();                         // 0x0099A2F0
    virtual ~CBaseClassNonCopyable();                         // 0x0099A300 (protected virtual: Ego_r.pdb ??1CBaseClassNonCopyable@@MAE@XZ)
};
class CEngineComponent {
public:
    CEngineComponent();                              // 0x00B59710
    virtual ~CEngineComponent();
    virtual void FrameStart(const CEngineComponentParams&);
    virtual void FrameEnd(const CEngineComponentParams&);
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams&);
    virtual void Render(const CEngineComponentRenderParams&);
    virtual void PreLayerRender(const CEngineComponentRenderParams&);
    virtual void PostLayerRender(const CEngineComponentRenderParams&);
    virtual void WorldFrameUpdate(bool);
    virtual void PausedWorldFrameUpdate();
    virtual CCharString GetConsoleEnableFunctionName();
    virtual unsigned long PeekSceneFilterFlags() const = 0;
    virtual void OnReleaseDefaultPoolResources();
    virtual bool OnRestoreDefaultPoolResources();

    void** GlobalPointerAddress;                     // +0x04
    bool RenderEnabled;                              // +0x08
    bool KeepAlive;                                  // +0x09
};
class CEnginePrimitiveManager;

class CEnginePrimitiveTypeInfo : public CEngineComponent, public CBaseClassNonCopyable {
public:
    virtual unsigned long PeekSceneFilterFlags() const;
private:
public:
    CEnginePrimitiveTypeInfo();
    CEnginePrimitiveManager* PrimitiveManagers[47];  // +0x10
};

CEnginePrimitiveTypeInfo::CEnginePrimitiveTypeInfo()
{
    for (long i = 0; i < 47; ++i)
        PrimitiveManagers[i] = 0;
}