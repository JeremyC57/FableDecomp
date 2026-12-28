// CMainGameComponent::~CMainGameComponent() -- conditionally shut down, then destroy owned game resources.
// Leaf: ??1CMainGameComponent@@UAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Native00418b7a length193. RTTI: CGameComponent->CBaseClassNonCopyable->CBaseClass, secondary CDeviceResetCallback at4.
// Actual fable_game.h included as donor; full native vtable signatures below, no fabricated slots.
#pragma optimize("s", on)
#define CMainGameComponent CMainGameComponentDonor
#define CGameComponent CGameComponentDonor
#define CMainGameComponentInit CMainGameComponentInitDonor
#define CGame CGameDonor
#define CCharString CCharStringDonor
#include "fable_game.h"
#undef CCharString
#undef CGame
#undef CMainGameComponentInit
#undef CGameComponent
#undef CMainGameComponent
#define CWorld CWorldDonor
#include "engine/CWorld.h"
#undef CWorld
#define CPlayerManager CPlayerManagerDonor
#include "engine/CPlayerManager.h"
#undef CPlayerManager
#define CGamePlayerInterface CGamePlayerInterfaceDonor
#include "engine/CGamePlayerInterface.h"
#undef CGamePlayerInterface
#define CDisplayEngine CDisplayEngineDonor
#include "engine/CDisplayEngine.h"
#undef CDisplayEngine
#define CNetworkClient CNetworkClientDonor
#include "engine/CNetworkClient.h"
#undef CNetworkClient
#define CDiskFileWin32 CDiskFileWin32Donor
#include "engine/CDiskFileWin32.h"
#undef CDiskFileWin32
#define CFontBank CFontBankDonor
#include "engine/CFontBank.h"
#undef CFontBank
class CCharString { public: CCharStringData* Data; CCharString(); CCharString(const CCharString&); ~CCharString(); };
class CGame;class CFontBank;class CLUA;class CGraphicDataBank;class CCPPointerInfo;
namespace NGameText {class CDataBank;}
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
struct CBaseClassNonCopyable : CBaseClass { protected: CBaseClassNonCopyable(); virtual ~CBaseClassNonCopyable(); /* 0x0099A300 ??1CBaseClassNonCopyable@@MAE@XZ (protected virtual; byte twin of ~CBaseClass 0x0099A2E0, its own vtable store is dead) */ private:CBaseClassNonCopyable(const CBaseClassNonCopyable&);CBaseClassNonCopyable&operator=(const CBaseClassNonCopyable&); };
class CDeviceResetCallback { public:CDeviceResetCallback();virtual void OnPreDeviceReset()=0;virtual bool OnPostDeviceReset()=0;};
#ifdef _MSC_VER
#pragma optimize("", on)     // the deleting destructor of CGameComponent (0x00415940) is a speed copy in Fable.exe; VC7.1 gives it the mode at the class
#endif
class CGameComponent : public CBaseClassNonCopyable,public CDeviceResetCallback { public:
 bool Quit,Running; CGame* Game;
 CGameComponent(CGame&);
 virtual ~CGameComponent(){}
 virtual void Init();
 virtual bool Run(CGameComponent**)=0;
 virtual void ChangeTextureColourDepth(long)=0;
protected:
 virtual void SetQuit(); // 0x00415930 ?SetQuit@CGameComponent@@MAEXXZ (protected virtual: Ego_r / FableWin / Ego_d; NF234 in-place, q12642)
};
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
// Deleted-pointee interface views: only destructor prefix is used; fixtures supply pre-existing interface doubles, not native game constructors.
class CWorld { public: virtual ~CWorld(); };
class CPlayerManager { public: virtual ~CPlayerManager(); };
class CGamePlayerInterface { public: virtual ~CGamePlayerInterface(); };
class CDisplayEngine : public CBaseClassNonCopyable { public: virtual ~CDisplayEngine(); virtual bool InitEngine(); virtual void UninitEngine(); };
template<class T>struct scoped_ptr {
 T* ptr;
 scoped_ptr():ptr(0){}
 ~scoped_ptr(){delete ptr;}
};
// NF221 (family q12226 / q12402): FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY: retail calls each T's out-of-line ReleaseData
//   (FableWin.pdb ?ReleaseData@?$CCountedPointer@<T>@@QAEXXZ; ~CCountedPointer() { ReleaseData(); } is the 5-byte jmp thunk), so the
//   release sites bind ReleaseData<T> (was ??1<T> at the ReleaseData addresses).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CInitBaseClass : public CBaseClass { public:bool Valid;CInitBaseClass();virtual void Validate()const;};
struct CNetworkClient : CInitBaseClass {unsigned char NetworkState[0x2678];CNetworkClient();virtual ~CNetworkClient();}; //00419352
enum FileAccessType {FileRead=0};class CASuspendableProcess;
class CAFile : public CBaseClassNonCopyable { public:
 CAFile();virtual ~CAFile();
 virtual void Open(const CWideString&,FileAccessType,unsigned long)=0;
 virtual void Close()=0;
 virtual void Read(void*,long,CASuspendableProcess*)=0;
 virtual void Write(const void*,long,CASuspendableProcess*)=0;
 virtual void SetPosition(long)=0;
 virtual void MovePosition(long)=0;
 virtual long GetPosition()const=0;
 virtual void SetLength(long)=0;
 virtual long GetLength()const=0;
 virtual bool IsOpen()const=0;
 virtual CWideString GetPathname()const=0;
 virtual bool IsIOFinished()const;
 virtual long GetAlignment()const;
 virtual CAFile* Clone()const=0;
};
class CDiskFileWin32 : public CAFile { public:
 long AccessType,Position,Length;void* WinFileHandle;bool Opened;CWideString Pathname;
 CDiskFileWin32();virtual ~CDiskFileWin32(); //00401630
 virtual void Open(const CWideString&,FileAccessType,unsigned long);
 virtual void Close();virtual void Read(void*,long,CASuspendableProcess*);virtual void Write(const void*,long,CASuspendableProcess*);
 virtual void SetPosition(long);virtual void MovePosition(long);virtual long GetPosition()const;
 virtual void SetLength(long);virtual long GetLength()const;virtual bool IsOpen()const;
 virtual CWideString GetPathname()const;virtual CAFile* Clone()const;
};
struct CFrameRateSmoother : CInitBaseClass {
 unsigned char Times[0x10];long MaxNoTimes,NoTimes,NoFramesToChangeFrameRateOver,FirstTime,LastTime;double SmoothedTime;
 CFrameRateSmoother();virtual ~CFrameRateSmoother();}; //00419764
class CMainGameComponentInit { public:CWideString InitialWorldName,InitialWorldHolySiteName;CCharString InitialQuestName;CWideString SaveGameName;CMainGameComponentInit();CMainGameComponentInit(const CMainGameComponentInit&);~CMainGameComponentInit();}; //004131d0
class CMainGameComponent : public CGameComponent { public:
 void* PSampleBank;
 CCountedPointer<NGameText::CDataBank> PTextBank;
 scoped_ptr<CPlayerManager> PPlayerManager;
 scoped_ptr<CGamePlayerInterface> PPlayerInterface;
 scoped_ptr<CWorld> PWorld;
 scoped_ptr<CDisplayEngine> PDisplayEngine;
 CCountedPointer<CLUA> PLUA;
 unsigned char TimingAndPackageSet[0x13a84];
 CNetworkClient Client;
 unsigned long NoRenderFramesSinceLastGameUpdate,WorldSeed,LocalSeed;
 CCountedPointer<CFontBank> PDebugFont,PCutSceneMainFont;
 CDiskFileWin32 EventPackageFile;
 bool LoadingEventPackages,SavingEventPackages;
 unsigned long EventPackageFileHeader;
 CFrameRateSmoother FrameRateSmoother;
 double LastRenderFrameStartTime;
 float TimePassedSinceLastUpdate,LastUpdateTime;
 bool WorldUpdateTurn;
 CGameComponent* NextComponentToRun;
 CCountedPointer<CGraphicDataBank> PMainGraphicBank;
 CMainGameComponentInit InitStructure;
 bool Initialised,AllowRender,Rendered;
 long DebugNoFramesUnableToRender;
 CMainGameComponent(CGame&,const CMainGameComponentInit&);
 virtual ~CMainGameComponent();
 virtual void Init(); //slot1 004184bd
 virtual bool Run(CGameComponent**); //slot2 004189c2
 virtual void ChangeTextureColourDepth(long); //slot3 0041799b
 virtual void SetQuit(); //slot4 004197a0
protected: // NF275 (q12659, in place): slots 5..8 are protected virtuals in Ego_r.pdb / FableWin.pdb (?Update@ / ?GetInputs@ / ?Render@ / ?PostInit@CMainGameComponent@@MAEXXZ), as engine/CMainGameComponent.h's EDITOR opt-in and the 0x00418DCA port's vtable copy spell them
 virtual void Update(); //slot5 00418289
 virtual void GetInputs(); //slot6 00416e78
 virtual void Render(); //slot7 00417001
 virtual void PostInit(); //slot8 00416953
public:
 virtual bool IsEditorActive()const; //slot9 004197b0
 virtual void OnPreDeviceReset(); //secondary0 00415e83
 virtual bool OnPostDeviceReset(); //secondary1 004175da
 protected: void Shutdown(); public: //004175e5 (Ego_r + FableWin: protected, IAE)
};
#ifdef _MSC_VER
FABLE_STATIC_ASSERT(sizeof(CDiskFileWin32)==sizeof(CDiskFileWin32Donor));
FABLE_STATIC_ASSERT(sizeof(CNetworkClient)==sizeof(CNetworkClientDonor));
FABLE_STATIC_ASSERT(sizeof(CFrameRateSmoother)==0x38);
FABLE_STATIC_ASSERT(sizeof(CInitBaseClass)==8);
FABLE_STATIC_ASSERT(sizeof(CGameComponent)==16);
FABLE_STATIC_ASSERT(offsetof(CGameComponent,Quit)==8);
FABLE_STATIC_ASSERT(offsetof(CMainGameComponent,Client)==0x13ab8);
FABLE_STATIC_ASSERT(offsetof(CMainGameComponent,PDebugFont)==0x16144);
FABLE_STATIC_ASSERT(offsetof(CMainGameComponent,EventPackageFile)==0x16154);
FABLE_STATIC_ASSERT(offsetof(CMainGameComponent,FrameRateSmoother)==0x16178);
FABLE_STATIC_ASSERT(offsetof(CMainGameComponent,PMainGraphicBank)==0x161c8);
FABLE_STATIC_ASSERT(offsetof(CMainGameComponent,InitStructure)==0x161d0);
FABLE_STATIC_ASSERT(sizeof(CMainGameComponent)==0x161e8);
#endif
CMainGameComponent::~CMainGameComponent(){if(!Quit)Shutdown();}