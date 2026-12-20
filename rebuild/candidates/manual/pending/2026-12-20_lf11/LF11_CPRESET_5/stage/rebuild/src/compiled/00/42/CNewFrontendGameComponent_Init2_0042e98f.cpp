// CNewFrontendGameComponent::Init2() -- second-stage front-end start-up: create the front-end manager, graphics/sounds/input, load the localised text bank, initialise the UI and set the 1024x768 display mode
// Leaf: ?Init2@CNewFrontendGameComponent@@AAEXXZ (Ego_r.pdb AAEXXZ @ 0x0043B547, private)
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data are the header CCountedPointer's (same offsets).
// Naming wave 35c (caller respell): calls 0x00AEAA80 under its PDB name NParticleEngine::SetGraphicBank(const CGraphicDataBank&) (?SetGraphicBank@NParticleEngine@@YIXABVCGraphicDataBank@@@Z; was SetCurrentGraphicBank(CGraphicDataBank*)).
// Naming wave 18: PDisplayManager is GPDisplayManager (?GPDisplayManager@@3PAVCDisplayManager@@A); ChatGPT pass 10 audit, raw Ego_r public.
// Retail: Fable.exe @ 0x0042E98F, 256 bytes, plain `ret` after `leave`.
// Body: m_pFrontEndManager = CFrontEndManager::GetInstance() (0x00595582, static fastcall, creates the 0xe0-byte
// singleton); its PGameComponent (+0x1c) = this; its +0xc0 flag = !g_byte_01375448; InitialiseGraphics() (0x0042DDB3);
// InitialiseSounds() (0x0042E17C); InitialiseInput() (0x0042DEC5); a fastcall global setter (0x00AEAA80, stores ecx to
// 0x013D2E08) gets m_pFrontEndGraphicBank's object; m_pTextBank.Reset(new NGameText::CDataBank) (0x214 bytes, ctor
// 0x009C85A0, Reset 0x00403E40); m_pTextBank->OpenReadOnly(NLocalisation::GetTextBankName(), 0x100) (slot 1, +4;
// GetTextBankName 0x00415260 is __fastcall with the hidden result in ecx; ~CCharString 0x0099EAE0);
// NUISystem::CManager::Clear() (0x0042FB40); m_pFrontEndManager->Init(m_pFrontEndGraphicBank, m_pMeshBank,
// m_pInputManager, GetDefinitionManager()) (0x005958F5; by-value CCountedPointer copies 0x0041BA30 / 0x00428905; the
// getter 0x0043368D returns the global 0x013B8760); m_pFrontEndManager->BuildComponents(!WindowsMediaPlayerInstalled)
// (0x00598A1C); g_pDisplayManager (0x013B8390)->SetDisplayMode(C2DExtentsI(1024, 768), 16, 0, 60) (0x009BFF40).
// Names: PDB symbols except the 0x00AEAA80 setter (labelled SetCurrentThingManager by body folding; it publishes the
// front-end graphic bank), the 0x01375448 flag and the CFrontEndManager +0xc0 flag (m_bQuitFromGame in the matched
// 0x005953E2 layout); OpenReadOnly is the CBankFile slot-1 name (Ego_r.pdb ?OpenReadOnly@CBankFile@@UAE_NABVCCharString@@K@Z).
// Layout: retail CNewFrontendGameComponent (Ego_r.pdb, 8 lower after the two STLport vectors at +0x6c):
// m_pFrontEndGraphicBank +0x40, m_pMeshBank +0x48, m_pTextBank +0x60, m_pInputManager +0x68, m_pFrontEndManager +0xb4
// (Ego_r +0xbc), WindowsMediaPlayerInstalled +0x144 (Ego_r +0x14c). CFrontEndManager PGameComponent +0x1c.
// Opt: size TU (unaligned entry) with a frame pointer (`leave`).
// Layout (supersedes any local-model note above): engine/CFrontEndManager.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
#define CFrontEndManager CFrontEndManagerDonor
#include "engine/CFrontEndManager.h"
#undef CFrontEndManager
#pragma optimize("s", on)
#pragma optimize("y", off)
class CCharString {
public:
    void* PStringData;
    ~CCharString();                                      // 0x0099EAE0
};
namespace NLocalisation {
CCharString __fastcall GetTextBankName();                // 0x00415260
}
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY        // R4b (LF11): retail calls the Reset home 0x00403E40; no differing size-TU copy
#include "engine/CCountedPointer.h"
class CGraphicDataBank;
class CMeshDataBank;
class CInputManager;
class CDefinitionManager { };                           // only passed on here
class CStartupDefinitionManager : public CDefinitionManager { public:
    static CStartupDefinitionManager& __fastcall Get();  // 0x0043368D ?Get@CStartupDefinitionManager@@SIAAV1@XZ (Ego_r / FableWin)
};
namespace NParticleEngine { void __fastcall SetGraphicBank(const CGraphicDataBank& bank); }   // 0x00AEAA80
namespace NGameText {
class CDataBank {
public:
    CDataBank();                                         // 0x009C85A0
    virtual ~CDataBank();
    virtual bool OpenReadOnly(const CCharString& name, unsigned long flags);   // slot 1 (+4)
    unsigned char _pad004[0x214 - 4];
};
}
class C2DExtentsI {
public:
    long X;
    long Y;
    C2DExtentsI(long x, long y) : X(x), Y(y) {}
};
enum ESurfaceMultisampleType { SURFACE_MULTISAMPLE_NONE = 0 };
class CDisplayManager {
public:
    enum ECreateDeviceSuccess { CREATE_DEVICE_0 };
    ECreateDeviceSuccess SetDisplayMode(const C2DExtentsI& size, unsigned long bitDepth, ESurfaceMultisampleType multisample,
                                        unsigned long refreshRate);   // 0x009BFF40
};
extern CDisplayManager* GPDisplayManager;               // 0x013B8390
extern bool g_bFrontEndFlag_01375448;                    // 0x01375448 (name not recovered)
class CNewFrontendGameComponent;
namespace NUISystem {
class CManager {
public:
    static void __fastcall Clear();                      // 0x0042FB40
};
class CFrontEndManager : public CFrontEndManagerDonor {
public:
    static CFrontEndManager* __fastcall GetInstance_00595582();   // 0x00595582
    void Init(CCountedPointer<CGraphicDataBank> graphics, CCountedPointer<CMeshDataBank> meshes, CInputManager* input,
              CDefinitionManager* defs);                 // 0x005958F5
    void BuildComponents(bool flag);                     // 0x00598A1C
};
}
class CNewFrontendGameComponent {
public:
    virtual ~CNewFrontendGameComponent();
    unsigned char                         _pad004[0x40 - 4];
    CCountedPointer<CGraphicDataBank>     m_pFrontEndGraphicBank;   // +0x40
    CCountedPointer<CMeshDataBank>        m_pMeshBank;              // +0x48
    unsigned char                         _pad050[0x60 - 0x50];
    CCountedPointer<NGameText::CDataBank> m_pTextBank;              // +0x60
    CInputManager*                        m_pInputManager;          // +0x68
    unsigned char                         _pad06c[0xb4 - 0x6c];
    NUISystem::CFrontEndManager*          m_pFrontEndManager;       // +0xb4
    unsigned char                         _pad0b8[0x144 - 0xb8];
    bool                                  WindowsMediaPlayerInstalled;   // +0x144
    private:
    bool InitialiseGraphics();
    public:
                           // 0x0042DDB3
    private: void InitialiseSounds(); public:                             // 0x0042E17C
    private:
    void InitialiseInput();
    public:
                              // 0x0042DEC5
    private: void Init2(); public:
};
void CNewFrontendGameComponent::Init2()
{
    m_pFrontEndManager = NUISystem::CFrontEndManager::GetInstance_00595582();
    m_pFrontEndManager->PGameComponent = this;
    m_pFrontEndManager->m_bQuitFromGame = !g_bFrontEndFlag_01375448;
    InitialiseGraphics();
    InitialiseSounds();
    InitialiseInput();
    NParticleEngine::SetGraphicBank(*m_pFrontEndGraphicBank.Data);
    m_pTextBank.Reset(new NGameText::CDataBank);
    m_pTextBank->OpenReadOnly(NLocalisation::GetTextBankName(), 0x100);
    NUISystem::CManager::Clear();
    m_pFrontEndManager->Init(m_pFrontEndGraphicBank, m_pMeshBank, m_pInputManager, &CStartupDefinitionManager::Get());
    m_pFrontEndManager->BuildComponents(!WindowsMediaPlayerInstalled);
    GPDisplayManager->SetDisplayMode(C2DExtentsI(1024, 768), 16, SURFACE_MULTISAMPLE_NONE, 60);
}