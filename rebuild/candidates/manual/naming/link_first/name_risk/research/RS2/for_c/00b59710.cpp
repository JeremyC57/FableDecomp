// CEngineComponent::CEngineComponent() -- this class's vtable (0x012A2544), the dword at +4 cleared, the byte +8 set and +9 cleared
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B59710, length 32 bytes.
// Vtable 0x012A2544 names the class; the chunk label is propagated. Shape: no frame, one zero register, `ret`.
class CCharString; class CEngineComponentLoadNewSceneParams; class CEngineComponentParams; class CEngineComponentRenderParams;
class CEngineComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CEngineComponent();
    virtual void FrameStart(const CEngineComponentParams &);
    virtual void FrameEnd(const CEngineComponentParams &);
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams &);
    virtual void Render(const CEngineComponentRenderParams &);
    virtual void PreLayerRender(const CEngineComponentRenderParams &);
    virtual void PostLayerRender(const CEngineComponentRenderParams &);
    virtual void WorldFrameUpdate(bool);
    virtual void PausedWorldFrameUpdate();
    virtual CCharString GetConsoleEnableFunctionName();
    virtual unsigned long PeekSceneFilterFlags() const = 0;
    virtual void OnReleaseDefaultPoolResources();
    virtual bool OnRestoreDefaultPoolResources();
 public:                          // vtable 0x012A2544
    long GlobalPointerAddress;                                      // +0x04
    bool m_enabled;                                // +0x08
    bool KeepAlive;                                      // +0x09
    CEngineComponent();
};

CEngineComponent::CEngineComponent()
    : GlobalPointerAddress(0), m_enabled(true), KeepAlive(false)
{
}