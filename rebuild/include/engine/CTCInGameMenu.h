#ifdef FABLE_RETAIL_CTCINGAMEMENU
#ifndef FABLE_ENGINE_CTCINGAMEMENU_H
#define FABLE_ENGINE_CTCINGAMEMENU_H
// Retail opt-in (chunk 733, CUserProfileManager::ApplyVideoValues 0x0040A7F0; the CTCBulletTime pattern): the thing component on
// the polymorphic CTCBase (define FABLE_RETAIL_CTCBASE), InGameMenuOpen +0x0C (the generated header's offset), the rest opaque
// to 0xF8. ?StatGetInterfaceType@CTCInGameMenu@@SI?AW4ETCInterfaceType@@XZ (TCI_IN_GAME_MENU = 198, the `0xC6` key) and
// ?IsOpen@CTCInGameMenu@@QBE_NXZ (FableWin 0x01896870 / 0x01884740) are inline in retail.
// Chunk 735 (row 0x0047F58B AddRegionAndTimeInfo): the per-save-slot region / minimap / play-time vectors at their retail offsets
// (STLport 12-byte vectors; the Ego_r layout's +0x98 .. +0xB0 sits 0x20 higher), ?VerifySignatureCached@CTCInGameMenu@@QAE_NABVCWideString@@@Z
// (0x0047ED0A, landed) and the private ?AddRegionAndTimeInfo@CTCInGameMenu@@AAEXABVCWideString@@@Z (Ego_r + FableWin).
#include "engine/CTCBase.h"
#ifdef FABLE_RETAIL_CTCINGAMEMENU_SAVEGAME
#include "engine/CDateAndTime.h"
#endif
#include "fable_string.h"
#include "stlport/fable_containers.h"
#ifdef FABLE_RETAIL_CTCINGAMEMENU_OPENMENU
#include "stlport/fable_map.h"
#endif
#if defined(FABLE_RETAIL_CTCINGAMEMENU_OPENPC) || defined(FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD)
namespace NUISystem { class CComponent; class CYesNo; }
#endif
#ifdef FABLE_RETAIL_CTCINGAMEMENU_VIDEODIALOGS
#ifndef FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD
#error "CTCInGameMenu.h: FABLE_RETAIL_CTCINGAMEMENU_VIDEODIALOGS needs FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD (the native member layout)"
#endif
#endif
#if defined(FABLE_RETAIL_CTCINGAMEMENU_SAVEGAME) && (!defined(FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD) || !defined(FABLE_RETAIL_CTCINGAMEMENU_VIDEODIALOGS))
#error "CTCInGameMenu SaveGame needs the SAVELOAD and VIDEODIALOGS layouts"
#endif
#ifdef FABLE_RETAIL_MENU_CLEANUP_PASS33
#include "engine/CInventoryDef.h"
#include "engine/CDefPointer.h"
#include "engine/CEnginePrimitiveHandle.h"
namespace std {
template<> vector<CEnginePrimitiveHandle>::~vector();
template<> vector<CCharString>::~vector();
template<> vector<CWideString>::~vector();
}
#endif
#ifdef FABLE_RETAIL_CTCINGAMEMENU_LIFETIME
// Opt-in (rows 0x0047DF8A 0x0047E07F 0x004861C3 0x004D559D 0x0048616C 0x00486172): the whole class by the class records of Ego_r.pdb and FableWin.pdb, with every member under its type.
// Offsets: 12-byte STLport vectors, as the constructor 0x0047DF8A writes them. Class table 0x01236804. The copy constructor and the assignment are the compiler's own, so they are not
// declared. Needs FABLE_RETAIL_CWIDESTRING, FABLE_RETAIL_DEF_CLASS_BASE, FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE and FABLE_RETAIL_STLP_MAP.
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"
#include "engine/CDefPointer.h"
#include "engine/CEnginePrimitiveHandle.h"
class CInventoryDef;
class CPlayerGuiDef;
class C2DVector;
namespace NUISystem { class CComponent; class CYesNo; }
class CTCInGameMenu : public CTCBase {
public:
    enum EScreenType { SCREEN_IN_GAME_MENU = 0, SCREEN_RETURN_TO_GAME = 1, SCREEN_SAVE_GAME = 2, SCREEN_LOAD_GAME = 3, SCREEN_OPTIONS = 4 };
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_IN_GAME_MENU; }
    virtual ETCInterfaceType GetInterfaceType() const;               // slot 21 0x0048616C
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);             // 0x004D559D
#ifdef FABLE_RETAIL_CTCINGAMEMENU_RECEIVINGINPUT
    // Opt-in (rows 0x0047D6F2, 0x00690480): all three PDBs, public. Declarations only: no layout change.
    bool IsAnySliderReceivingInput() const;                          // 0x0047D483
    bool IsQuitMenuReceivingInput() const;                           // 0x0047D537
    bool IsLoadMenuReceivingInput() const;                           // 0x0047D648
    bool IsSaveMenuReceivingInput() const;                           // 0x0047D6F2
    void CloseInGameMenuViaGameEvent();                              // 0x0047D21C
    friend class CInputProcessInGameMenu;                            // 0x00690480 reads the private SaveGameIndex; no PDB has an accessor (friends stand in no PDB: inferred)
#endif
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCInGameMenu", -1); }
    virtual CCharString GetClassTypeName() const;                    // slot 22 0x00486172
    CTCInGameMenu(CThing& thing);                                    // 0x0047DF8A
    virtual ~CTCInGameMenu();                                        // 0x0047E07F
    virtual void OnCreate();                                         // 0x0047D60D
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);   // 0x0047D1AC
    virtual void GlobalUpdate(bool);                                 // slot 26 0x0047E9AE
private:
    bool InGameMenuOpen;                                             // +0x0c
    CDefPointer<const CInventoryDef> PDef;                           // +0x10
    long GlobalDefIndex;                                             // +0x14
    EScreenType ActiveScreen;                                        // +0x18
    long ItemCount;                                                  // +0x1c
    long ItemHighlightIndex;                                         // +0x20
    long ItemTopIndex;                                               // +0x24
    std::vector<CWideString> FileNames;                              // +0x28
    std::vector<CDateAndTime> FileTimes;                             // +0x34
    std::vector<CEnginePrimitiveHandle> PrimitiveHandles;            // +0x40
    std::vector<CEnginePrimitiveHandle> MenuPrimitiveHandles;        // +0x4c
    std::vector<NUISystem::CComponent*> Components;                  // +0x58
    long LoadGameIndex;                                              // +0x64
    double CurStartPauseTime;                                        // +0x68
    double AccumulativePausedTime;                                   // +0x70
    std::vector<CCharString> FileRegionNames;                        // +0x78
    std::vector<CCharString> FileRegionMiniMapNames;                 // +0x84
    std::vector<long> FilePlayTimes;                                 // +0x90
    double LastRenderTime;                                           // +0xa0
    bool OpenInventory;                                              // +0xa8
    NUISystem::CYesNo* m_pOKDialog;                                  // +0xac
    NUISystem::CYesNo* PVideoOptionsNotAcceptedDialog;               // +0xb0
    NUISystem::CYesNo* PVideoOptionsChangedDialog;                   // +0xb4
    long SaveGameToLoad;                                             // +0xb8
    double VideoChangesTimer;                                        // +0xc0
    long SaveGameIndex;                                              // +0xc8
    long FramesToWaitToSave;                                         // +0xcc
    NUISystem::CComponent* PSaveInProgress;                          // +0xd0
    double SaveInProgressTime;                                       // +0xd8
    std::map<CWideString, bool> Signatures;                          // +0xe0
    NUISystem::CComponent* PMousePointer;                            // +0xec
    NUISystem::CYesNo* PYesNo;                                       // +0xf0
};
#else
class CTCInGameMenu : public CTCBase {
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_IN_GAME_MENU; }
#ifdef FABLE_RETAIL_MENU_CLEANUP_PASS33
    virtual ~CTCInGameMenu();
    virtual void OnCreate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);
    virtual CCharString GetClassTypeName() const;
#endif
    bool IsOpen() const { return InGameMenuOpen; }
#ifdef FABLE_RETAIL_MENU_CLEANUP_PASS33
    void SetPDef(long globalDefIndex);
#endif
    bool VerifySignatureCached(const CWideString&);                  // 0x0047ED0A
#ifdef FABLE_RETAIL_CTCINGAMEMENU_CLOSEINGAMEMENU
    // Opt-in (agent DEF, 2026-12-06, row 0x006362D0 CPlayer::UninitModeNavigateInGameMenu): Ego_r.pdb + FableWin.pdb
    // ?CloseInGameMenu@CTCInGameMenu@@QAEXXZ (public), out of line at 0x0047D78B (landed, this spelling). Declaration only.
    void CloseInGameMenu();                                          // 0x0047D78B
#endif
#ifdef FABLE_RETAIL_CTCINGAMEMENU_CLOSEPC
    // NF62 opt-in (2026-11-17, row 0x00587847 CTCInventory::ClosePCInventory): Ego_r.pdb ?CloseInGameMenuPC@CTCInGameMenu@@QAEX_N@Z (public),
    // out of line at 0x0047DBB8 (the landed row). Declaration only.
    void CloseInGameMenuPC(bool closeAll);                           // 0x0047DBB8
#endif
#ifdef FABLE_RETAIL_CTCINGAMEMENU_OPENPC
    // Nested opt-in (chunk 880, row 0x0058AF10 CTCInventory::OpenPCOptionsMenu): ?OpenInGameMenuPC@CTCInGameMenu@@QAEXPAVCComponent@NUISystem@@0@Z
    // (Ego_r.pdb / FableWin.pdb), out of line at 0x004804DE; the options screen passes the inventory's mouse pointer and its list.
    void OpenInGameMenuPC(NUISystem::CComponent* mousePointer, NUISystem::CComponent* list);   // 0x004804DE
#endif
#ifdef FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD
    // Retail opt-in (Codex pass19): both original PDB signatures and native offsets.
    void SetToSave(long);
    void PCSetToLoad(long);
#endif
#ifdef FABLE_RETAIL_CTCINGAMEMENU_PCSETQUIT
    // Opt-in (hand4a, row 0x0047D296): Ego_r.pdb / FableWin.pdb ?PCSetQuitToFrontEnd@CTCInGameMenu@@QAEXXZ (FableWin 0x01AB8D21),
    // out of line at 0x0047D296; the PC "quit to the front end?" yes/no set-up, twin of PCSetToLoad. Declaration only.
    void PCSetQuitToFrontEnd();                                      // 0x0047D296
#endif
#ifdef FABLE_RETAIL_CTCINGAMEMENU_OPENMENU
    // Retail opt-in (bwf2 row 0x004830A1): Ego_r.pdb ?OpenInGameMenu@CTCInGameMenu@@QAEXXZ (0x0048FB01) / FableWin.pdb (0x01AA64D9) and
    // the private ?GetFileNameList@CTCInGameMenu@@AAEXXZ (Ego_r 0x0048C6D5; retail 0x0047FE83, same TU, out of line); FileNames +0x28
    // and Signatures +0xE0 typed (needs FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD).
    void OpenInGameMenu();                                           // 0x004830A1
private:
    void GetFileNameList();                                          // 0x0047FE83
public:
#endif
#ifdef FABLE_RETAIL_CTCINGAMEMENU_VIDEODIALOGS
    // agentQ7 (2026-11-11, rows 0x0047E651 / 0x0047F30F / 0x0047E9AE): Ego_r.pdb / FableWin.pdb ?VideoOptionsChanged@CTCInGameMenu@@QAEXXZ,
    // ?VideoOptionsNotAccepted@CTCInGameMenu@@QAEXXZ, ?SaveGame@CTCInGameMenu@@QAEXJ@Z (0x0047E196) and the CTCBase slot-26 override
    // ?GlobalUpdate@CTCInGameMenu@@UAEX_N@Z, plus the two video dialogs and the revert timer at their retail offsets (Ego_r +0xD0 /
    // +0xD4 / +0xE0, 0x20 lower with the 12-byte STLport vectors: the rows read +0xB0 / +0xB4 / +0xC0).
    void VideoOptionsChanged();                                      // 0x0047E651
    void VideoOptionsNotAccepted();                                  // 0x0047F30F
    void SaveGame(long);                                             // 0x0047E196
    virtual void GlobalUpdate(bool);                                 // 0x0047E9AE (slot 26)
#endif
#ifdef FABLE_RETAIL_CTCINGAMEMENU_PAUSEDTIME
    // Opt-in (chunk 2052, rows 0x0049F4C0 / 0x004A21F0): FableWin.pdb ?GetAccumulativePausedTime@CTCInGameMenu@@QBENXZ /
    // ?SetAccumulativePausedTime@CTCInGameMenu@@QAEXN@Z, inline in retail (SaveGameStateInternal reads +0x70 in place, 0x0049F9BC).
    // Needs the _SAVELOAD layout.
    double GetAccumulativePausedTime() const { return AccumulativePausedTime; }
    void SetAccumulativePausedTime(double time) { AccumulativePausedTime = time; }
#endif
private:
    void AddRegionAndTimeInfo(const CWideString&);                   // 0x0047F58B
#ifdef FABLE_RETAIL_CTCINGAMEMENU_PEEKGUIDEF
    // Opt-in (row 0x0047D5A3): Ego_r.pdb / FableWin.pdb ?PeekGuiDef@CTCInGameMenu@@ABEABVCPlayerGuiDef@@XZ (private). Declaration only.
    const class CPlayerGuiDef& PeekGuiDef() const;                   // 0x0047D5A3
#endif
    bool          InGameMenuOpen;                                    // +0x0c
#ifdef FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD
#if defined(FABLE_RETAIL_CTCINGAMEMENU_OPENMENU) || defined(FABLE_RETAIL_CTCINGAMEMENU_SAVEGAME)
#ifdef FABLE_RETAIL_CTCINGAMEMENU_ACTIVESCREEN
    // p25A opt-in (row 0x0047FE83 GetFileNameList): the nested enum CTCInGameMenu::EScreenType (Ego_r layout types ActiveScreen EScreenType; field list 0x3309B in
    // Ego_d.pdb: SCREEN_IN_GAME_MENU 0 .. SCREEN_OPTIONS 4) and ActiveScreen +0x18 (the generated header's offset; the landed ctors
    // 0x0047DF8A / 0x0047E07F zero it there); the row reads `cmp [esi+18h],3` / `cmp [esi+18h],0`. Needs the SAVELOAD layout.
public:
    enum EScreenType { SCREEN_IN_GAME_MENU = 0, SCREEN_RETURN_TO_GAME = 1, SCREEN_SAVE_GAME = 2, SCREEN_LOAD_GAME = 3, SCREEN_OPTIONS = 4 };
private:
    unsigned char _pad_0x0d[0x18 - 0x0d];
    EScreenType   ActiveScreen;                                      // +0x18
    unsigned char _pad_0x1c[0x28 - 0x1c];
#else
#ifdef FABLE_RETAIL_MENU_CLEANUP_PASS33
    CDefPointer<const CInventoryDef> PDef;
    long GlobalDefIndex;
    unsigned char _pad_0x18[0x28 - 0x18];
#else
    unsigned char _pad_0x0d[0x28 - 0x0d];
#endif
#endif
    std::vector<CWideString> FileNames;                              // +0x28
#ifdef FABLE_RETAIL_CTCINGAMEMENU_SAVEGAME
    // Ego_r / FableWin original member; STLport vector is twelve bytes in retail.
    std::vector<CDateAndTime> FileTimes;                              // +0x34
#ifdef FABLE_RETAIL_MENU_CLEANUP_PASS33
    std::vector<CEnginePrimitiveHandle> PrimitiveHandles;
    std::vector<CEnginePrimitiveHandle> MenuPrimitiveHandles;
#else
    unsigned char _pad_0x40[0x58 - 0x40];
#endif
#else
    unsigned char _pad_0x34[0x58 - 0x34];                            // +0x34 FileTimes, PrimitiveHandles, MenuPrimitiveHandles
#endif
#else
    unsigned char _pad_0x0d[0x58 - 0x0d];
#endif
    std::vector<NUISystem::CComponent*> Components;
    long LoadGameIndex;
    double CurStartPauseTime;
    double AccumulativePausedTime;
#else
    unsigned char _pad_0x0d[0x78 - 0x0d];                            // +0x0d PDef .. AccumulativePausedTime (generated header below)
#endif
    std::vector<CCharString> FileRegionNames;                        // +0x78
    std::vector<CCharString> FileRegionMiniMapNames;                 // +0x84
    std::vector<long>        FilePlayTimes;                          // +0x90
#ifdef FABLE_RETAIL_CTCINGAMEMENU_SAVELOAD
#ifdef FABLE_RETAIL_CTCINGAMEMENU_VIDEODIALOGS
#ifdef FABLE_RETAIL_CTCINGAMEMENU_SAVEGAME
#ifdef FABLE_RETAIL_MENU_CLEANUP_PASS33
    double LastRenderTime;
    bool OpenInventory;
#else
    unsigned char _pad_0x9c[0xac - 0x9c];
#endif
    NUISystem::CYesNo* m_pOKDialog;                                  // +0xac
#else
    unsigned char _pad_0x9c[0xb0 - 0x9c];
#endif
    NUISystem::CYesNo* PVideoOptionsNotAcceptedDialog;                // +0xb0
    NUISystem::CYesNo* PVideoOptionsChangedDialog;                    // +0xb4
#else
    unsigned char _pad_0x9c[0xb8 - 0x9c];
#endif
    long SaveGameToLoad;
#ifdef FABLE_RETAIL_CTCINGAMEMENU_VIDEODIALOGS
    unsigned char _pad_0xbc[0xc0 - 0xbc];
    double VideoChangesTimer;                                        // +0xc0
#else
    unsigned char _pad_0xbc[0xc8 - 0xbc];
#endif
    long SaveGameIndex;
    long FramesToWaitToSave;
    NUISystem::CComponent* PSaveInProgress;
    unsigned char _pad_0xd4[4];
    double SaveInProgressTime;
#ifdef FABLE_RETAIL_CTCINGAMEMENU_OPENMENU
    std::map<CWideString, bool> Signatures;                          // +0xe0
#else
    unsigned char Signatures[12];
#endif
    NUISystem::CComponent* PMousePointer;
    NUISystem::CYesNo* PYesNo;
    unsigned char _pad_0xf4[4];
#else
    unsigned char _pad_0x9c[0xf8 - 0x9c];                            // +0x9c .. PYesNo (generated header below)
#endif
#ifdef FABLE_RETAIL_CTCINGAMEMENU_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals the declarations above lack, declaration only (no layout change; the
    // vtable already exists). Slots from the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots;
    // spellings from the Ego_r / FableWin name sets.
public:
    virtual ETCInterfaceType GetInterfaceType() const;  // slot 21, 0x0048616C
public:
#endif
};
#endif
FABLE_STATIC_ASSERT_AT(127, sizeof(CTCInGameMenu) == 0xf8);
#endif
#else
#ifndef FABLE_ENGINE_CTCINGAMEMENU_H
#define FABLE_ENGINE_CTCINGAMEMENU_H
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CTCInGameMenu = 0x118.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CTCInGameMenu = 0xf8.
// Retail evidence: 2 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

struct CComponent;
class CDefPointeeBase;
struct CYesNo;

#pragma pack(push, 1)
class CTCInGameMenu {
public:
#ifdef FABLE_RETAIL_CTCINGAMEMENU_GETFILENAMELIST_ONE
    // Opt-in (row 0x0047E186 and its caller 0x0062CE60): ?GetFileNameList@CTCInGameMenu@@QAEXAAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
    // (all three PDBs; public). The includer has std::vector and CWideString. Declaration only: no layout change.
    void GetFileNameList(std::vector<CWideString>& names);   // 0x0047E186
#endif
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    long             field4;                                 // +0x04 retail-only long (previous header)
    unsigned char    _pad_0x08[0x4];                         // +0x08
    bool             InGameMenuOpen;                         // +0x0c
    unsigned char    _pad_0x0d[0x3];                         // +0x0d
    CDefPointeeBase* PDef_Object;                            // +0x10 CDefPointer<CInventoryDef_const_>::Object
    long             GlobalDefIndex;                         // +0x14
    unsigned char    ActiveScreen[0x4];                      // +0x18 EScreenType
    long             ItemCount;                              // +0x1c
    long             ItemHighlightIndex;                     // +0x20
    long             ItemTopIndex;                           // +0x24
    unsigned char    FileNames[0xc];                         // +0x28 vector<CWideString,std::allocator<CWideString>_>
    unsigned char    FileTimes[0xc];                         // +0x34 vector<CDateAndTime,std::allocator<CDateAndTime>_>
    unsigned char    PrimitiveHandles[0xc];                  // +0x40 vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char    MenuPrimitiveHandles[0xc];              // +0x4c vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char    Components[0xc];                        // +0x58 vector<NUISystem::CComponent_*,std::allocator<NUISystem::CComponent_*>_>
    long             LoadGameIndex;                          // +0x64
    double           CurStartPauseTime;                      // +0x68
    double           AccumulativePausedTime;                 // +0x70
    unsigned char    FileRegionNames[0xc];                   // +0x78 vector<CCharString,std::allocator<CCharString>_>
    unsigned char    FileRegionMiniMapNames[0xc];            // +0x84 vector<CCharString,std::allocator<CCharString>_>
    unsigned char    FilePlayTimes[0xc];                     // +0x90 vector<long,std::allocator<long>_>
    unsigned char    _pad_0x9c[0x4];                         // +0x9c
    double           LastRenderTime;                         // +0xa0
    bool             OpenInventory;                          // +0xa8
    unsigned char    _pad_0xa9[0x3];                         // +0xa9
    CYesNo*          m_pOKDialog;                            // +0xac
    CYesNo*          PVideoOptionsNotAcceptedDialog;         // +0xb0
    CYesNo*          PVideoOptionsChangedDialog;             // +0xb4
    long             SaveGameToLoad;                         // +0xb8
    unsigned char    _pad_0xbc[0x4];                         // +0xbc
    double           VideoChangesTimer;                      // +0xc0
    long             SaveGameIndex;                          // +0xc8
    long             FramesToWaitToSave;                     // +0xcc
    CComponent*      PSaveInProgress;                        // +0xd0
    unsigned char    _pad_0xd4[0x4];                         // +0xd4
    double           SaveInProgressTime;                     // +0xd8
    unsigned char    Signatures[0xc];                        // +0xe0 map<CWideString,bool,std::less<CWideString>,std::allocator<std::pair<CWideString_const_,bool>_>_>
    CComponent*      PMousePointer;                          // +0xec
    CYesNo*          PYesNo;                                 // +0xf0
    unsigned char    _pad_0xf4[0x4];                         // +0xf4
#ifdef FABLE_RETAIL_CTCINGAMEMENU_LOADGAME
    // NF348 opt-in (row 0x0047D008, generated flat branch only): Ego_r.pdb / FableWin.pdb ?LoadGame@CTCInGameMenu@@QAEXJ@Z (public),
    // out of line at 0x0047D008 (10 bytes: LoadGameIndex +0x64 = the argument; called from NUISystem::CManager::Action 0x0041F831).
    // Declaration only: no layout change.
    void LoadGame(long);                                             // 0x0047D008
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(192, sizeof(CTCInGameMenu) == 0xf8);
FABLE_STATIC_ASSERT_AT(193, offsetof(CTCInGameMenu, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(194, offsetof(CTCInGameMenu, field4) == 0x4);
FABLE_STATIC_ASSERT_AT(195, offsetof(CTCInGameMenu, InGameMenuOpen) == 0xc);
FABLE_STATIC_ASSERT_AT(196, offsetof(CTCInGameMenu, PDef_Object) == 0x10);
FABLE_STATIC_ASSERT_AT(197, offsetof(CTCInGameMenu, GlobalDefIndex) == 0x14);
FABLE_STATIC_ASSERT_AT(198, offsetof(CTCInGameMenu, ActiveScreen) == 0x18);
FABLE_STATIC_ASSERT_AT(199, offsetof(CTCInGameMenu, ItemCount) == 0x1c);
FABLE_STATIC_ASSERT_AT(200, offsetof(CTCInGameMenu, ItemHighlightIndex) == 0x20);
FABLE_STATIC_ASSERT_AT(201, offsetof(CTCInGameMenu, ItemTopIndex) == 0x24);
FABLE_STATIC_ASSERT_AT(202, offsetof(CTCInGameMenu, FileNames) == 0x28);
FABLE_STATIC_ASSERT_AT(203, offsetof(CTCInGameMenu, FileTimes) == 0x34);
FABLE_STATIC_ASSERT_AT(204, offsetof(CTCInGameMenu, PrimitiveHandles) == 0x40);
FABLE_STATIC_ASSERT_AT(205, offsetof(CTCInGameMenu, MenuPrimitiveHandles) == 0x4c);
FABLE_STATIC_ASSERT_AT(206, offsetof(CTCInGameMenu, Components) == 0x58);
FABLE_STATIC_ASSERT_AT(207, offsetof(CTCInGameMenu, LoadGameIndex) == 0x64);
FABLE_STATIC_ASSERT_AT(208, offsetof(CTCInGameMenu, CurStartPauseTime) == 0x68);
FABLE_STATIC_ASSERT_AT(209, offsetof(CTCInGameMenu, AccumulativePausedTime) == 0x70);
FABLE_STATIC_ASSERT_AT(210, offsetof(CTCInGameMenu, FileRegionNames) == 0x78);
FABLE_STATIC_ASSERT_AT(211, offsetof(CTCInGameMenu, FileRegionMiniMapNames) == 0x84);
FABLE_STATIC_ASSERT_AT(212, offsetof(CTCInGameMenu, FilePlayTimes) == 0x90);
FABLE_STATIC_ASSERT_AT(213, offsetof(CTCInGameMenu, LastRenderTime) == 0xa0);
FABLE_STATIC_ASSERT_AT(214, offsetof(CTCInGameMenu, OpenInventory) == 0xa8);
FABLE_STATIC_ASSERT_AT(215, offsetof(CTCInGameMenu, m_pOKDialog) == 0xac);
FABLE_STATIC_ASSERT_AT(216, offsetof(CTCInGameMenu, PVideoOptionsNotAcceptedDialog) == 0xb0);
FABLE_STATIC_ASSERT_AT(217, offsetof(CTCInGameMenu, PVideoOptionsChangedDialog) == 0xb4);
FABLE_STATIC_ASSERT_AT(218, offsetof(CTCInGameMenu, SaveGameToLoad) == 0xb8);
FABLE_STATIC_ASSERT_AT(219, offsetof(CTCInGameMenu, VideoChangesTimer) == 0xc0);
FABLE_STATIC_ASSERT_AT(220, offsetof(CTCInGameMenu, SaveGameIndex) == 0xc8);
FABLE_STATIC_ASSERT_AT(221, offsetof(CTCInGameMenu, FramesToWaitToSave) == 0xcc);
FABLE_STATIC_ASSERT_AT(222, offsetof(CTCInGameMenu, PSaveInProgress) == 0xd0);
FABLE_STATIC_ASSERT_AT(223, offsetof(CTCInGameMenu, SaveInProgressTime) == 0xd8);
FABLE_STATIC_ASSERT_AT(224, offsetof(CTCInGameMenu, Signatures) == 0xe0);
FABLE_STATIC_ASSERT_AT(225, offsetof(CTCInGameMenu, PMousePointer) == 0xec);
FABLE_STATIC_ASSERT_AT(226, offsetof(CTCInGameMenu, PYesNo) == 0xf0);

#endif // FABLE_ENGINE_CTCINGAMEMENU_H
#endif
