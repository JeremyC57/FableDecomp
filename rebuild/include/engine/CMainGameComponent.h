#ifndef FABLE_ENGINE_CMAINGAMECOMPONENT_H
#define FABLE_ENGINE_CMAINGAMECOMPONENT_H
// Retail class (header wave 2026-11-03, from Codex pass 12): base CGameComponent (0x10), members in Ego_r.pdb order and
// spelling (ghidra_out/struct_layouts_egor.tsv) with retail sizes; sizeof 0x161E8 (caller 0x0042F4B1 allocates 0x161E8 before
// the ctor 0x00418DCA; the ctor stores the members through +0x161E4; Ego_r's 0x38 CFrameRateSmoother is 0x30 in retail).
// Statics: ?PMainGameComponent@CMainGameComponent@@1PAV1@A and ?ConstantFPS@CMainGameComponent@@1JA 0x01375550 (protected),
// read through the inline public accessors Get() / GetConstantFPS() (Ego_r + FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ).
// Members whose classes have no shared header are opaque `unsigned char X[N]` carrying their real type in a comment.
#include "engine/CGameComponent.h"
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_INITSTRUCTURE
#include "engine/CMainGameComponentInit.h"
#endif
class CGame;
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT
class CGameDefinitionManager;
#endif
class CASoundBank;
#if defined(FABLE_RETAIL_CMAINGAMECOMPONENT) && defined(FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER)
class CPlayerManager;
#endif
#if defined(FABLE_RETAIL_CMAINGAMECOMPONENT) && defined(FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD)
class CWorld;
#endif
#if defined(FABLE_RETAIL_CMAINGAMECOMPONENT) && defined(FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE)
class CDisplayEngine;
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_PEEKDISPLAYENGINE
class CDisplayEngine;                               // agentNF14: PeekDisplayEngine's return type
#endif
#if defined(FABLE_RETAIL_CMAINGAMECOMPONENT) && defined(FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK)
namespace NGameText { class CDataBank; }
class CFontBank;
#endif
#if defined(FABLE_RETAIL_CMAINGAMECOMPONENT_MAINFONT)||defined(FABLE_RETAIL_STEALTH_DRAW)||defined(FABLE_RETAIL_PASS22_CREATURE_GENERATOR_DEBUG) || defined(FABLE_RETAIL_CTHINGPHYSICAL_DEBUGDRAW_PASS24)
#include "engine/CCountedPointer.h"
class CFontBank;
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
// Retail opt-in (agent4007, row 0x0061B610 CTCInventoryQuests::ConstructQuestList): PTextBank and PWorld carry their Ego_r.pdb
// types (CCountedPointer<NGameText::CDataBank> +0x14, boost::scoped_ptr<CWorld> +0x24) and GetTextBank / GetWorld / PeekWorld
// read them through the smart pointers' own operator*, one more inline layer than the opaque word read. Evidence: FableWin.pdb
// ?GetWorld@CMainGameComponent@@QAEAAVCWorld@@XZ and ?GetTextBank@CMainGameComponent@@QBEABVCDataBank@NGameText@@XZ are 10
// instructions each at /Od (a call to the operator* and a ret), the opaque word read compiles to 9 with no call. Same retail
// bytes for every caller (the layer is expanded); layout unchanged (8 and 4 bytes). Default text is unchanged.
#include "engine/CCountedPointer.h"
#include "boost/scoped_ptr.h"
class CWorld;
namespace NGameText { class CDataBank; }
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_PPLAYERINTERFACE
// NF94 opt-in (round 8, q11265 row 0x00416359 GetPPlayerInterface; needs FABLE_RETAIL_SCOPED_PTR): PPlayerInterface carries its Ego_r.pdb type
// boost::scoped_ptr<CGamePlayerInterface> (+0x20, 4 bytes; layout unchanged), so the out-of-line getter reads it through get().
#include "boost/scoped_ptr.h"
class CGamePlayerInterface;
#endif
class CMainGameComponentInit;
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_ADDGAMEEVENT
class CGameEvent;
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_PROCESSEVENT
class CGameEvent;                                   // NF280 opt-in below
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_UPDATE
#include "engine/CGameEventPackageSet.h"
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_FORCEDTICK
#include "engine/CInterpolationInfo.h"
#include "engine/CRoughFrameCounter.h"
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGES
#include "boost/scoped_ptr.h"
#include "engine/CNetworkClient.h"
class CWorld; class CDisplayEngine; class CGameEventPackage; class CGameEventPackageSet;
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTDISPATCH
class CGameEventDispatch;
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_PEEKEVENTDISPATCHTABLEENTRY
#include "engine/CGameEventDispatch.h"
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_CTOR
// NF275 opt-in (row 0x00418DCA, the ctor ??0CMainGameComponent@@QAE@AAVCGame@@ABVCMainGameComponentInit@@@Z): the members the ctor
// constructs that the default path keeps opaque, typed as Ego_r.pdb declares them (PPlayerManager boost::scoped_ptr<CPlayerManager>
// +0x1C, PLUA CCountedPointer<CLUA> +0x2C, PDebugFont CCountedPointer<CFontBank> +0x16144, EventPackageFile CDiskFileWin32 +0x16154,
// FrameRateSmoother CFrameRateSmoother +0x16178). Retail 0x00418DCA zero-stores the smart pointers in place (0x00418DEF, 0x00418DFB /
// 0x00418DFE, 0x00418E55 / 0x00418E57) and calls the two class ctors out of line (0x00418E6B 0x00415C30, 0x00418E82 0x00419747).
// Same sizes and offsets. The other members the ctor builds come from the existing opt-ins (SMART_POINTER_ACCESSORS / PPLAYERINTERFACE /
// EVENTPACKAGES / FORCEDTICK / UPDATE / MAINFONT / ENGINEGRAPHICS / INITSTRUCTURE). Needs FABLE_RETAIL_SCOPED_PTR, FABLE_RETAIL_CDISKFILEWIN32
// (+ FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR_OUTOFLINE for the out-of-line default ctor); not combinable with the PLAYERMANAGER accessors,
// which read PPlayerManager as an opaque word.
#include "engine/CCountedPointer.h"
#include "boost/scoped_ptr.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CFrameRateSmoother.h"
class CPlayerManager; class CLUA; class CFontBank;
#endif
class CMainGameComponent : public CGameComponent {
#ifdef FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
public:
    static long FABLE_FASTCALL ConvertSecondsToWF(float);
#endif

#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_VALIDATEDEFINITIONS
protected:
    // Opt-in (row 0x00415E84): Ego_r.pdb / FableWin.pdb ?ValidateDefinitions@CMainGameComponent@@IAEXXZ, empty in retail. Declaration only.
    void ValidateDefinitions();                                             // 0x00415E84
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_INPUTRECORDING
protected:
    // Opt-in (rows 0x00416268, 0x0041627F): Ego_r.pdb / FableWin.pdb ?BeginInputSaving@ / ?BeginInputLoading@CMainGameComponent@@IAEXABVCWideString@@@Z.
    // Declarations only.
    void BeginInputSaving(const class CWideString& file_name);              // 0x00416268
    void BeginInputLoading(const class CWideString& file_name);             // 0x0041627F
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30
protected:
    // FableWin and Ego_r declarations, called out of line by the native Init.
    void InitialiseText();
    void InitialiseFonts();
    bool InitDefinitions(bool);
    bool InitGraphics();
    void InitPlayerManager();
    void InitWorld();
#ifdef FABLE_RETAIL_INIT_WORLD_PASS33
    bool InitEventPackageLoading(const wchar_t* name);
    bool InitEventPackageSaving(const wchar_t* name);
#endif
    void InitDisplayEngine();
    void CreatePlayers();
    void InitParticleEngine();
    static void FABLE_FASTCALL AppReinitFunc(void*);
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_INITSOUND
protected:
    // Retail opt-in (Codex 2026-11-10): both PDB InitSound names and native00417a58/caller00418886.
    void InitSound();
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTDISPATCH
protected:
    // agentE12 (row 0x0121B9B0): the game-event dispatch table, one CGameEventDispatch per event type (87 = NO_GAME_EVENTS), at
    // 0x013B9288 (read by CWorld::GetEventDispatchTableEntry 0x0049D8E0 / ProcessEvent 0x0049D980). Ego_r.pdb and FableWin.pdb name
    // its initializer `dynamic initializer for 'CMainGameComponent::EventDispatch'' (retail 0x0121B9B0); the Anniversary PDB
    // (WellingtonGame-Xbox360-Test) gives the member: LF_STMEMBER EventDispatch, protected, const CGameEventDispatch[5568 bytes].
    static const CGameEventDispatch EventDispatch[87];
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_PEEKEVENTDISPATCHTABLEENTRY
public:
    // Nested opt-in (NF52, rows 0x00434A30 / 0x00434A60 / 0x0049D8C0 / 0x0049D8E0 / 0x0049D980 / 0x0049DFB0 / 0x0049E1D0): FableWin.pdb
    // ?PeekEventDispatchTableEntry@CMainGameComponent@@QBEPBVCGameEventDispatch@@J@Z (public, const), inline in retail: every reader
    // forms `shl eax,6 ; add eax,0x013B9288` in place with no load of PMainGameComponent (the unused `this` folds away).
    const CGameEventDispatch* PeekEventDispatchTableEntry(long type) const { return &EventDispatch[type]; }
#endif
#endif
protected:
    static CMainGameComponent* PMainGameComponent;
    static long ConstantFPS;
    CASoundBank* PSampleBank;                       // +0x10
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
    CCountedPointer<NGameText::CDataBank> PTextBank; // +0x14
#else
    unsigned char PTextBank[8];                     // +0x14 CCountedPointer<NGameText::CDataBank>
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_CTOR
    boost::scoped_ptr<CPlayerManager> PPlayerManager; // +0x1C (NF275 opt-in)
#else
    unsigned char PPlayerManager[4];                // +0x1C boost::scoped_ptr<CPlayerManager>
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_PPLAYERINTERFACE
    boost::scoped_ptr<CGamePlayerInterface> PPlayerInterface; // +0x20 (NF94 opt-in)
#else
    unsigned char PPlayerInterface[4];              // +0x20 boost::scoped_ptr<CGamePlayerInterface>
#endif
#if defined(FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGES) || defined(FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS)
    boost::scoped_ptr<CWorld> PWorld;
#else
    unsigned char PWorld[4];                        // +0x24 boost::scoped_ptr<CWorld>
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGES
    boost::scoped_ptr<CDisplayEngine> PDisplayEngine;
#else
    unsigned char PDisplayEngine[4];                // +0x28 boost::scoped_ptr<CDisplayEngine>
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_CTOR
    CCountedPointer<CLUA> PLUA;                     // +0x2C (NF275 opt-in)
#else
    unsigned char PLUA[8];                          // +0x2C CCountedPointer<CLUA>
#endif
    bool ForceUpdateTick;                           // +0x34
    float ForceUpdateTickSpeedMultipler;            // +0x38
    float ForceUpdateTickSpeedDesiredFramerate;     // +0x3C
    long ForceUpdateNoFailedUpdates;                // +0x40
    bool FirstWorldFrameUpdate;                     // +0x44
    long CurrentServerFrame;                        // +0x48
    long InputServerFrame;                          // +0x4C
    long LastGameTurnForceRendered;                 // +0x50
    double CurrentFrameStartGameTime;               // +0x58
    double GameStartTime;                           // +0x60
    double LastFrameRenderDuration;                 // +0x68
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_FORCEDTICK
    CInterpolationInfo LastInterpolationInfo;       // +0x70
#else
    unsigned char LastInterpolationInfo[0x34];      // +0x70 CInterpolationInfo
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_UPDATE
    CGameEventPackageSet EventPackageSet;            // +0xA4 (0x13A14 bytes)
#else
    unsigned char EventPackageSet[0x13A14];         // +0xA4 CGameEventPackageSet
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGES
    CNetworkClient Client;
#else
    unsigned char Client[0x2680];                   // +0x13AB8 CNetworkClient
#endif
    unsigned long NoRenderFramesSinceLastGameUpdate; // +0x16138
    unsigned long WorldSeed;                        // +0x1613C
    unsigned long LocalSeed;                        // +0x16140
#if defined(FABLE_RETAIL_STEALTH_DRAW) || defined(FABLE_RETAIL_PASS22_CREATURE_GENERATOR_DEBUG) || defined(FABLE_RETAIL_CTHINGPHYSICAL_DEBUGDRAW_PASS24) || defined(FABLE_RETAIL_CMAINGAMECOMPONENT_CTOR)
    CCountedPointer<CFontBank> PDebugFont;
#else
    unsigned char PDebugFont[8];
#endif                    // +0x16144 CCountedPointer<CFontBank>
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_MAINFONT
    // Retail opt-in (Codex2026-11-10): both PDB field names/types, FableWin01ae1860.
    CCountedPointer<CFontBank> PCutSceneMainFont;
#else
    unsigned char PCutSceneMainFont[8];
#endif             // +0x1614C CCountedPointer<CFontBank>
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_CTOR
    CDiskFileWin32 EventPackageFile;                // +0x16154 (NF275 opt-in)
#else
    unsigned char EventPackageFile[0x1C];           // +0x16154 CDiskFileWin32
#endif
    bool LoadingEventPackages;                      // +0x16170
    bool SavingEventPackages;                       // +0x16171
    unsigned char _pad_0x16172[2];
    unsigned char EventPackageFileHeader[4];        // +0x16174 CEventPackageFileHeader
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_CTOR
    CFrameRateSmoother FrameRateSmoother;           // +0x16178 (NF275 opt-in)
#else
    unsigned char FrameRateSmoother[0x30];          // +0x16178 CFrameRateSmoother
#endif
    double LastRenderFrameStartTime;                // +0x161A8
    float TimePassedSinceLastUpdate;                // +0x161B0
    float LastUpdateTime;                           // +0x161B4
    bool WorldUpdateTurn;                           // +0x161B8
    unsigned char _pad_0x161B9[3];
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_FORCEDTICK
    CRoughFrameCounter RoughFPSCounter;             // +0x161BC
#else
    unsigned char RoughFPSCounter[8];               // +0x161BC CRoughFrameCounter
#endif
    CGameComponent* NextComponentToRun;             // +0x161C4
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_FRIEND_DISPLAYENGINE
    // Opt-in (wfA2, row 0x00435530 CDisplayEngine::DoRender): DoRender reads the protected DebugNoFramesUnableToRender +0x161E4 in place
    // (`mov ecx,[eax+161E4h] ; test ecx,ecx`, 0x00435AB9) and neither PDB has an accessor for it (FableWin.pdb keeps every inline
    // accessor of the class out of line), so CDisplayEngine is a friend. No layout change.
    friend class CDisplayEngine;
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_ENGINEGRAPHICS
    friend class CGraphicDataBank;
    CCountedPointer<CGraphicDataBank> PMainGraphicBank;  // +0x161C8 (typed: opt-in below)
#else
    unsigned char PMainGraphicBank[8];              // +0x161C8 CCountedPointer<CGraphicDataBank>
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_INITSTRUCTURE
    // NF73 opt-in (row 0x00416953 PostInit): the member typed, Ego_r.pdb CMainGameComponent::InitStructure (CMainGameComponentInit,
    // engine/CMainGameComponentInit.h: InitialWorldName +0x0, InitialWorldHolySiteName +0x4, InitialQuestName +0x8, SaveGameName +0xC),
    // read in place by PostInit (0x00416979 `cmp [esi+161DCh]`). Same size and offset.
    CMainGameComponentInit InitStructure;           // +0x161D0
#else
    unsigned char InitStructure[0x10];              // +0x161D0 CMainGameComponentInit
#endif
    bool Initialised;                               // +0x161E0
    bool AllowRender;                               // +0x161E1
    bool Rendered;                                  // +0x161E2
    long DebugNoFramesUnableToRender;               // +0x161E4
#if defined(FABLE_RETAIL_CMAINGAMECOMPONENT_SERVERFRAME_OUTOFLINE) && !defined(FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGES)
    // Opt-in (wf10 row 0x006E3580 CTCTalk::PlaySpeech): Ego_r.pdb / FableWin.pdb ?GetCurrentServerFrame@CMainGameComponent@@QBEJXZ called out
    // of line in retail at 0x00416225 (`mov eax,[ecx+48h] ; ret`, the COMDAT the CTCTalk TU calls). Declaration only.
public:
    long GetCurrentServerFrame() const;                                  // 0x00416225
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGES
    // Retail opt-in (Codex pass 17): original accessors/callees proven by both
    // PDBs and debug UpdateFromEventPackageSet 018A7E6D.
    void UpdateFromEventPackageSet(const CGameEventPackageSet* event_package_set);
    void ProcessEventPackage(const CGameEventPackage* event_package);
public:
    unsigned long PeekWorldChecksum() const;
    unsigned long PeekWorldSeed() const { return WorldSeed; }
    long GetCurrentServerFrame() const { return CurrentServerFrame; }
#endif
public:
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_HASRENDERED
    // Opt-in (row 0x00490927): FableWin.pdb + Ego_d.pdb ?HasRendered@CMainGameComponent@@QBE_NXZ, inline in Fable.exe (the row tests +0x161E2). No layout change.
    bool HasRendered() const { return Rendered; }
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_MAINFONT
    const CFontBank& PeekMainFont()const{return *PCutSceneMainFont;}
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_UPDATE
    // Retail opt-in (chunk 1022, row 0x00418289 Update): the members Update calls out of line, Ego_r.pdb / FableWin.pdb spellings
    // (retail addresses from the landed rows; 0x00416047 follows Ego_r's order InitDefinitions, SignalFrameUpdate, InitEventPackageLoading
    // and is 15 bytes as Ego_r's 0x00415265: FirstWorldFrameUpdate = false, then the memory allocator tail call). Declarations only.
    bool IsControllerDisconnected() const;                                       // 0x00416296
    void SignalFrameUpdate();                                                    // 0x00416047
    bool IsTimeForServerUpdate(long frame) const;                                // 0x0041674A
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_FORCEDTICK
    // Nested opt-in (chunk 1022, row 0x00417747 UpdateForcedTickSpeed): Ego_r.pdb / FableWin.pdb ?UpdateForcedTickSpeed@CMainGameComponent@@QAEXXZ
    // and the protected ?GetPredictedTimeSinceLastRenderFrame@CMainGameComponent@@IBENXZ (out of line 0x00416258, landed).
    void UpdateForcedTickSpeed();                                                // 0x00417747
protected:
    double GetPredictedTimeSinceLastRenderFrame() const;                         // 0x00416258
public:
#endif
protected:
    bool GetEventPackageSetFromSave(CGameEventPackageSet* event_package_set);    // 0x00416148
    void AddEventPackageSetToSave(const CGameEventPackageSet* event_package_set);   // 0x004161A7
public:
#endif
#if defined(FABLE_RETAIL_STEALTH_DRAW) || defined(FABLE_RETAIL_PASS22_CREATURE_GENERATOR_DEBUG) || defined(FABLE_RETAIL_CTHINGPHYSICAL_DEBUGDRAW_PASS24) || defined(FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30)
    const CFontBank& PeekDebugFont()const{return *PDebugFont;}
#endif
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_GENERATEMETFILES
    // b24c4 opt-in (row 0x00402510 GFMain): Ego_r.pdb / FableWin.pdb ?GenerateMetFilesFromLugFiles@CMainGameComponent@@SIXXZ,
    // out of line at 0x00418C3B (GFMain 0x0040337F). Declaration only.
    static void __fastcall GenerateMetFilesFromLugFiles();               // 0x00418C3B
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_GETPPLAYERINTERFACE
    // e06 egod opt-in (row 0x00805600): Ego_r.pdb / FableWin.pdb ?GetPPlayerInterface@CMainGameComponent@@QAEPAVCGamePlayerInterface@@XZ,
    // out of line at 0x00416359 (landed local models call it GetGamePlayerInterface: name fix). Declaration only.
    CGamePlayerInterface* GetPPlayerInterface();                         // 0x00416359
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
    // Opt-in (chunk 1024, row 0x006B3B80 CEnvironment::LightingFlash): Ego_r.pdb ?GetSampleBank@CMainGameComponent@@QBEAAVCASoundBank@@XZ
    // and ?GetWorldSeed@CMainGameComponent@@QBEPAKXZ, inline in retail (the caller reads PSampleBank +0x10 in place and forms
    // `PMainGameComponent + 0x1613C` for the GFFloatRandom seed, 0x006B3CEB / 0x006B3D8C).
    CASoundBank& GetSampleBank() const { return *PSampleBank; }
    unsigned long* GetWorldSeed() const { return const_cast<unsigned long*>(&WorldSeed); }
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_GETLOCALSEED
    // NF250 opt-in (row 0x0049D800 CWorld::GetLocalSeed): FableWin.pdb ?GetLocalSeed@CMainGameComponent@@QBEPAKXZ, inline in retail
    // (CWorld::GetLocalSeed 0x0049D800 forms `Component + 0x16140` in place). LocalSeed +0x16140 (Ego_r.pdb). No layout change.
    unsigned long* GetLocalSeed() const { return const_cast<unsigned long*>(&LocalSeed); }
#endif
    static long __fastcall GetConstantFPS() { return ConstantFPS; }
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTWFTOSECONDS
    // Opt-in (agent BEH28, 2026-12-06, rows 0x00415FD3 / 0x00702C60 CThingObject::DrawIsDrawable / 0x0096F570): Ego_r.pdb 0x00415179 +
    // FableWin.pdb 0x018A6649 ?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z (public static __fastcall; the float goes on the stack, so retail
    // 0x00415FD3 is `fild [ConstantFPS] ; fdivr [esp+4] ; ret 4` with ecx unused). Retail places it right after ConvertSecondsToWF 0x00415FC1,
    // as both PDBs do (0x00415167 / 0x018A662F). Declaration only; no layout change.
    static float FABLE_FASTCALL ConvertWFToSeconds(float);                       // 0x00415FD3
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_RUN
    // Opt-in (row 0x004189C2 Run): Ego_r.pdb and FableWin.pdb. Declarations only: no layout change.
    void UpdateRegular();                                          // 0x004162B5
protected:
    void UpdateAverageFrameDuration(double duration);              // 0x00416202
    void Shutdown();                                               // 0x004175E5
public:
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_INITLUA
    // Opt-in (agentNF26, 2026-11-12, row 0x004BBC00 and its caller 0x00416953 PostInit): Ego_r.pdb + FableWin.pdb protected
    // ?InitLUA@CMainGameComponent@@IAEXABVCCharString@@@Z, out of line and empty in retail at 0x004BBC00 (`ret 4`; Ego_r's copy is the same
    // 3-byte body, signature hash 57b80449b3ee4b71); PostInit passes GRunLUAScript (0x013B8674). Declaration only.
protected:
    void InitLUA(const class CCharString& script);                 // 0x004BBC00
public:
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_ENGINEGRAPHICS
    // Opt-in (chunk 2051, row 0x004A6E30 CWorld::Init): Ego_r.pdb ?PeekEngineGraphics@CMainGameComponent@@QBEABVCGraphicDataBank@@XZ, inline in retail (0x004A756C
    // `mov ecx,[world+8] ; mov ecx,[ecx+161C8h]`: PMainGraphicBank's Data read in place); the member typed as Ego_r.pdb declares it.
    const CGraphicDataBank& PeekEngineGraphics() const { return *PMainGraphicBank; }
#endif
#ifdef FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE
    CASoundBank& GetSampleBank() const {return *PSampleBank;} // Both original PDBs; FableWin01b50310.
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT
    // Retail opt-in (chunk 728, row 0x0074B770): Ego_r.pdb (0x00415162) / FableWin.pdb
    // ?PeekDefinitionManager@CMainGameComponent@@QBEABVCGameDefinitionManager@@XZ, out of line in retail (the jmp thunk 0x00415FBC
    // every caller calls, the only spelling bound there). A declaration only: no layout or vtable change.
    const CGameDefinitionManager& PeekDefinitionManager() const;   // 0x00415FBC
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_ADDGAMEEVENT
    // Nested opt-in (chunk 886, row 0x0041E6D3 NUISystem::CManager::Action): Ego_r.pdb / FableWin.pdb
    // ?AddGameEvent@CMainGameComponent@@QAEXABVCGameEvent@@@Z (out of line, 0x0041649C).
    void AddGameEvent(const CGameEvent& event);                     // 0x0041649C
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTISSYSTEMEVENT
    // NF56 opt-in (row 0x0041649C AddGameEvent): Ego_r.pdb 0x004151A6 / FableWin.pdb 0x018A8762
    // ?EventIsSystemEvent@CMainGameComponent@@IAE_NPBVCGameEvent@@@Z (protected), out of line in retail at 0x00415FF2. Declaration only.
protected:
    bool EventIsSystemEvent(const CGameEvent* event);              // 0x00415FF2
public:
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
    // Nested opt-in (chunk 755, row 0x00775B40 CTCShop::FrameUpdate): FableWin.pdb ?PeekPlayerManager@CMainGameComponent@@QBEABVCPlayerManager@@XZ
    // (0x018846C0; inline in Ego_r and retail: the caller reads the scoped_ptr word +0x1C in place, 0x00775B4B). PPlayerManager
    // stays opaque here (boost::scoped_ptr<CPlayerManager>, one pointer word), read as that word.
    const CPlayerManager& PeekPlayerManager() const { return **reinterpret_cast<CPlayerManager* const*>(PPlayerManager); }
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
    // Nested opt-in (chunk 886, row 0x0041E6D3 NUISystem::CManager::Action): FableWin.pdb
    // ?GetPlayerManager@CMainGameComponent@@QAEAAVCPlayerManager@@XZ (0x0187F010), inline in retail: the caller reads the
    // scoped_ptr word +0x1C in place and calls the non-const CPlayerManager::GetMainPlayer 0x00449970 (`mov ecx,[esi+1Ch]`).
    CPlayerManager& GetPlayerManager() { return **reinterpret_cast<CPlayerManager* const*>(PPlayerManager); }
#endif
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
    // Nested opt-in (chunk 755, row 0x0090C540 CAIStateGroup_MinionGuardFollowPlayer::Update): FableWin.pdb
    // ?PeekWorld@CMainGameComponent@@QBEABVCWorld@@XZ (0x0187EFF0; inline in Ego_r and retail: the caller reads the scoped_ptr word
    // +0x24 in place, 0x0090C55D). PWorld stays opaque here (boost::scoped_ptr<CWorld>, one pointer word), read as that word.
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
    const CWorld& PeekWorld() const { return *PWorld; }
#else
    const CWorld& PeekWorld() const { return **reinterpret_cast<CWorld* const*>(PWorld); }
#endif
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
    // Nested opt-in (chunk 886, row 0x0041E6D3 NUISystem::CManager::Action): FableWin.pdb ?GetWorld@CMainGameComponent@@QAEAAVCWorld@@XZ
    // (0x018A3A80), inline in retail: the caller reads the scoped_ptr word +0x24 in place and calls the non-const
    // CWorld::ResetToFrontEnd 0x0049DCC0 (`mov ecx,[esi+24h]`, 0x0041F8A9).
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
    CWorld& GetWorld() { return *PWorld; }
#else
    CWorld& GetWorld() { return **reinterpret_cast<CWorld* const*>(PWorld); }
#endif
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
    // Retail opt-in (chunk 795, row 0x0092FAB0 CAIStateGroup_MinionReactToPlayerInteraction::TestOrDoInteraction): Ego_r.pdb
    // ?GetTextBank@CMainGameComponent@@QBEABVCDataBank@NGameText@@XZ and ?PeekCutSceneMainFont@CMainGameComponent@@QBEABVCFontBank@@XZ,
    // inline in retail (the caller reads the counted pointers' object words +0x14 / +0x1614C in place, 0x0093033B / 0x00930372; as the
    // landed CTCChest::DisplayLockedMessage 0x00750110 model). The members stay opaque (CCountedPointer: object word first).
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
    const NGameText::CDataBank& GetTextBank() const { return *PTextBank; }
#else
    const NGameText::CDataBank& GetTextBank() const { return **reinterpret_cast<NGameText::CDataBank* const*>(PTextBank); }
#endif
#ifdef FABLE_RETAIL_REGION_DRAW_PASS29
    const CFontBank& PeekCutSceneMainFont() const {return *PCutSceneMainFont;}
#else
    const CFontBank& PeekCutSceneMainFont() const { return **reinterpret_cast<CFontBank* const*>(PCutSceneMainFont); }
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK_INITIALISED
    // Nested opt-in (chunk 890, row 0x00498490 CProgressDisplay::DrawRetailDisplay, which expands CProgressDisplay::GetPTextBank):
    // FableWin.pdb ?IsTextBankInitialised@CMainGameComponent@@QBE_NXZ (0x018B4730), inline in retail (0x00499364 tests the PTextBank
    // object word +0x14 in place). PTextBank stays opaque (CCountedPointer: object word first).
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
    bool IsTextBankInitialised() const { return !PTextBank.IsNull(); }
#else
    bool IsTextBankInitialised() const { return *reinterpret_cast<NGameText::CDataBank* const*>(PTextBank) != 0; }
#endif
#endif
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
    // Retail opt-in (chunk 795, row 0x005E78F0 CTCQuestCompletionUI::GlobalUpdate): FableWin.pdb
    // ?GetDisplayEngine@CMainGameComponent@@QAEAAVCDisplayEngine@@XZ, inline in retail (the caller reads the scoped_ptr word +0x28 in
    // place, 0x005E790B). PDisplayEngine stays opaque (boost::scoped_ptr<CDisplayEngine>, one pointer word), read as that word.
    CDisplayEngine& GetDisplayEngine() { return **reinterpret_cast<CDisplayEngine* const*>(PDisplayEngine); }
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_PEEKDISPLAYENGINE
    // Nested opt-in (agentNF14, row 0x007E2790 CTCFineDialogue::IsAllowed): FableWin.pdb
    // ?PeekDisplayEngine@CMainGameComponent@@QBEABVCDisplayEngine@@XZ (0x01A700DC), inline in retail (the caller reads the scoped_ptr
    // word +0x28 of CTCBase::PeekComponent()'s result in place, 0x007E279F). The const twin of GetDisplayEngine; no layout change.
    const CDisplayEngine& PeekDisplayEngine() const { return **reinterpret_cast<CDisplayEngine* const*>(PDisplayEngine); }
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_WORLDFRAME
    // Nested opt-in (chunk 755, row 0x008AF500 CombatDialogueManager::AttemptToSpeak): Ego_r.pdb
    // ?GetCurrentWorldFrame@CMainGameComponent@@QBEJXZ, out of line in retail at 0x004167C8 (landed rows 0x008AF5F0 / 0x00751AD0).
    long GetCurrentWorldFrame() const;                             // 0x004167C8
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_GAMETIME
    // Nested opt-in (chunk 775, row 0x004167A7 GetFrameDifferenceFromCurrent): Ego_r.pdb / FableWin.pdb protected
    // ?GetCurrentGameTime@CMainGameComponent@@IBENXZ (out of line, 0x00416231: GFGetTime() - GameStartTime),
    // ?ConvertGTToWF@CMainGameComponent@@IBENN@Z (retail inlines it into every caller; its unreferenced out-of-line copy is
    // 0x0041623E: gameTime / (1.0f / ConstantFPS)) and ?GetFrameDifferenceFromCurrent@CMainGameComponent@@IBEJJ@Z.
protected:
    double GetCurrentGameTime() const;                             // 0x00416231
    double ConvertGTToWF(double gameTime) const { return gameTime / (1.0f / GetConstantFPS()); }
    long GetFrameDifferenceFromCurrent(long frame) const;          // 0x004167A7
public:
#endif
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_PROCESSEVENT
    // NF280 opt-in (row 0x00416E78 GetInputs): Ego_r.pdb 0x00415194 / FableWin.pdb 0x018A872E
    // ?ProcessEvent@CMainGameComponent@@IAEXPBVCGameEvent@@@Z (protected), out of line in retail at 0x00415FE0 (called from GetInputs
    // 0x00416FED and ProcessEventPackage 0x00416691). Declaration only.
protected:
    void ProcessEvent(const CGameEvent* event);                    // 0x00415FE0
public:
#endif
    CMainGameComponent(CGame&,const CMainGameComponentInit&);
    virtual ~CMainGameComponent();
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_SETQUIT
    // NF275 opt-in (row 0x00418DCA, which emits the class's vtables): the two CGameComponent virtuals the class overrides. Retail vtable
    // 0x0122F180 slot 1 = 0x004184BD (Ego_r.pdb / FableWin.pdb ?Init@CMainGameComponent@@UAEXXZ) and slot 4 = 0x004197A0 (FableWin.pdb
    // ?SetQuit@CMainGameComponent@@UAEXXZ, public; body `mov byte ptr [ecx+8],1 ; ret`, Quit = true), where the base table 0x0122ECB0
    // has 0x00415920 Init / 0x00415930 SetQuit (CGameComponent's own). Declarations only: same layout, same slot count.
    virtual void Init();                                // slot 1 0x004184BD
    virtual void SetQuit();                             // slot 4 0x004197A0
#endif
    virtual bool Run(CGameComponent**);
    virtual void ChangeTextureColourDepth(long);
    virtual void OnPreDeviceReset();
    virtual bool OnPostDeviceReset();
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
    // Nested opt-in (chunk 779, row 0x00837E40): the class's own virtuals after CGameComponent's five (vtable 0x0122F180: 0 dtor,
    // 1 Init 0x004184BD, 2 Run 0x004189C2, 3 ChangeTextureColourDepth 0x0041799B, 4 SetQuit 0x004197A0 `mov byte ptr [ecx+8],1`), in
    // slot order: 5 Update 0x00418289, 6 GetInputs 0x00416E78, 7 Render 0x00417001, 8 PostInit 0x00416953 (Ego_r.pdb protected
    // ?Update@ / ?GetInputs@ / ?Render@ / ?PostInit@CMainGameComponent@@MAEXXZ; ghidra_out/labels_rtti_port.tsv names 6-8) and
    // 9 IsEditorActive 0x004197B0 (`xor al,al ; ret`, Ego_r.pdb ?IsEditorActive@CMainGameComponent@@UBE_NXZ, the only bool const
    // virtual; CThingTrackNode::ConstructFromLevelScript 0x00837EED calls [eax+24h]). OnPre/OnPostDeviceReset above override the
    // CDeviceResetCallback vtable (second vptr). Declarations only: no layout change.
protected:
    virtual void Update();                              // slot 5 0x00418289
    virtual void GetInputs();                           // slot 6 0x00416E78
    virtual void Render();                              // slot 7 0x00417001
    virtual void PostInit();                            // slot 8 0x00416953
public:
    virtual bool IsEditorActive() const;                // slot 9 0x004197B0
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTSECONDSTOWF_DECL
public:
    static long __fastcall ConvertSecondsToWF(float);
#endif
};
FABLE_STATIC_ASSERT_AT(343, sizeof(CMainGameComponent)==0x161E8);
#endif
