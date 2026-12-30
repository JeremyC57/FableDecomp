#ifndef FABLE_ENGINE_CINPUTMANAGER_H
#define FABLE_ENGINE_CINPUTMANAGER_H
// Retail CInputManager (movie row 0x006286F0). RTTI (vtable 0x0129C79C) CInputManager : CBaseClass; slots 0 ??_E
// 0x009F6FC0, 1 0x009F4E70, 2 0x009F57A0. Virtual set (Ego_r.pdb, the only UAE members): ~CInputManager,
// SetExclusiveMode(bool) 0x00B48A60, Update() 0x00B49340, declared in that order (the landed CVideoSys::Init row 0x00A3B9D0
// calls slot 2 as Update). Size 0x80: the derived constructor at 0x00A60050 calls ??0CInputManager (0x009F5BD0) and
// constructs its own first member at +0x80; = Ego_r's 0x90 with its four Dinkumware vectors (0x10) at STLport size (0xC).
// The data members (Ego_r.pdb ProcessedEvents +0x04, EventStore +0x10, NoStoredEvents +0x1C, NoEventScansRunning +0x20,
// PMouse +0x24, PKeyboard +0x28, PJoysticks +0x2C, Loading +0x38, Saving +0x39, Checksum +0x3C, LoadedEventPackages +0x4C,
// CurrentFilePackageIndex +0x58, TimeStamp +0x5C, PackageFile +0x60, NoUpdates +0x7C at STLport sizes; only the total is
// read back by retail code here) are kept opaque.
#include "engine/CBaseClass.h"
#if defined(FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT) || defined(FABLE_RETAIL_CINPUTMANAGER_JOYSTICKS)
#include "engine/CCountedPointer.h"
#include "engine/CJoystick.h"
#include "stlport/fable_containers.h"
#endif
#ifdef FABLE_RETAIL_CINPUTMANAGER_DEVICES
// Opt-in (row 0x00A60050 CInputManagerDX::CInputManagerDX, kit LF2_INPUTDX_1): the device members typed (see the branch below).
// Requires (includer): FABLE_RETAIL_SCOPED_PTR and FABLE_RETAIL_SCOPED_PTR_RESET before this header (Boost 1.30 reset, expanded).
#include "boost/scoped_ptr.h"
#include "engine/CCountedPointer.h"
#include "engine/CJoystick.h"
#include "engine/CInputManagerInit.h"
#include "stlport/fable_containers.h"
class CMouse; class CKeyboard;
#endif
class CInputEvent; class CInputEventScanInfo;
#ifdef FABLE_RETAIL_CINPUTMANAGER_UPDATECHECKSUM
class CChecksum;                                                         // NF280 opt-in below
#endif
#ifdef FABLE_RETAIL_CINPUTMANAGER_ISJOYSTICKEVENTINQUEUE_ONE
#include "engine/CInputEvent.h"
#endif
#ifdef FABLE_RETAIL_CINPUTMANAGER_JOYSTICKQUEUE
#include "engine/CInputEvent.h"
#endif
class CInputManager : public CBaseClass {
#if defined(FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT) || defined(FABLE_RETAIL_CINPUTMANAGER_JOYSTICKS)
public:
CJoystick& GetJoystick(long n){return *PJoysticks[n];}
#endif
public:
    virtual ~CInputManager();                                            // slot 0
    virtual bool SetExclusiveMode(bool);                                 // slot 1 (+0x04) ?SetExclusiveMode@CInputManager@@UAE_N_N@Z
    virtual void Update();                                               // slot 2 (+0x08) ?Update@CInputManager@@UAEXXZ
    bool EventScanStart(CInputEventScanInfo&,CInputEvent&) const;        // 0x009F4ED0 ?EventScanStart@CInputManager@@QBE_NAAVCInputEventScanInfo@@AAVCInputEvent@@@Z
    bool EventScanNext(CInputEventScanInfo&,CInputEvent&) const;         // 0x009F4F10 ?EventScanNext@CInputManager@@QBE_NAAVCInputEventScanInfo@@AAVCInputEvent@@@Z
#ifdef FABLE_RETAIL_CINPUTMANAGER_CLEAREVENTS
    // Opt-in (chunk 2051, row 0x0042EC7C CNewFrontendGameComponent::Run): Ego_r.pdb / FableWin.pdb ?ClearEvents@CInputManager@@QAEXXZ, out of line in retail (0x009F5540). Declaration only.
    void ClearEvents();                                                  // 0x009F5540
#endif
#ifdef FABLE_RETAIL_CINPUTMANAGER_JOYSTICKQUEUE
    // Retail opt-in (bwf1 / agentC2, row 0x00651B04): Ego_r.pdb ?IsJoystickEventInQueue@CInputManager@@QAE_NW4EInputEventType@@JPAVCInputEvent@@J@Z (0x009F4C60).
    bool IsJoystickEventInQueue(EInputEventType type, long button, CInputEvent* event, long device);   // 0x009F4C60
#endif
#ifdef FABLE_RETAIL_CINPUTMANAGER_ISJOYSTICKEVENTINQUEUE_ONE
    bool IsJoystickEventInQueue(EInputEventType type, long button, CInputEvent& event, long device) const;   // 0x009F4C60
#endif
#ifdef FABLE_RETAIL_CINPUTMANAGER_EVENTSCANEND
    // Retail opt-in (chunk 791, row 0x004963A0 CFrontendGameComponent::Input): Ego_r.pdb / FableWin.pdb
    // ?EventScanEnd@CInputManager@@QBEXAAVCInputEventScanInfo@@@Z (0x009F4AC0), called after every EventScanStart / Next loop.
    void EventScanEnd(CInputEventScanInfo&) const;                       // 0x009F4AC0
#endif
#ifdef FABLE_RETAIL_CINPUTMANAGER_UPDATECHECKSUM
    // NF280 opt-in (row 0x00416E78 CMainGameComponent::GetInputs): Ego_r.pdb / FableWin.pdb
    // ?UpdateChecksum@CInputManager@@QAEXJABVCChecksum@@@Z, out of line in retail at 0x009F4A90 (the self row's spelling; GetInputs
    // pushes the record's address, 0x00416F79 `lea eax,[ebp-40h] ; push eax`). Declaration only.
    void UpdateChecksum(long time_stamp, const CChecksum& checksum);    // 0x009F4A90
#endif
#ifdef FABLE_RETAIL_CINPUTMANAGER_KEYBOARDQUEUE
    // Opt-in (row 0x009F50A0): ?IsKeyboardEventInQueue@CInputManager@@QBE_NW4EInputEventType@@W4EInputKey@@AAVCInputEvent@@@Z in all three PDBs.
    // Declaration only; the includer includes engine/CInputEvent.h first.
    bool IsKeyboardEventInQueue(EInputEventType type, EInputKey key, CInputEvent& event) const;             // 0x009F50A0
#endif
#ifdef FABLE_RETAIL_CINPUTMANAGER_EVENTQUEUE
    // Opt-in (rows 0x009F4D40, 0x009F5D70): declarations with the names and the access of Ego_r.pdb / FableWin.pdb, no layout change.
protected:
    bool IsEventInQueue(const CInputEvent& event) const;                 // 0x009F4D40
    void LoadAllEventPackages(const class CVersion& version, class CAFile& file);   // 0x009F5D70
public:
#endif
#if defined(FABLE_RETAIL_CINPUTMANAGER_UPDATE_PASS29)
protected:
    bool AddEventToStore(const CInputEvent&);
    void EmptyEventStore();
    void LoadEventPackage();
    void SaveEventPackage();
    void SetEventsFromEventPackage(const CInputEventPackage&);
public:
    unsigned long CalculateInternalChecksum() const;
protected:
    std::vector<CInputEvent> ProcessedEvents, EventStore;
    long NoStoredEvents, NoEventScansRunning;
    boost::scoped_ptr<CMouse> PMouse;
    boost::scoped_ptr<CKeyboard> PKeyboard;
    std::vector<CCountedPointer<CJoystick> > PJoysticks;
    bool Loading, Saving;
    CChecksum Checksum;
    std::vector<CInputEventPackage> LoadedEventPackages;
    long CurrentFilePackageIndex, TimeStamp;
    CDiskFileWin32 PackageFile;
    unsigned long NoUpdates;
#elif defined(FABLE_RETAIL_CINPUTMANAGER_DEVICES)
public:
    // Ego_r.pdb / FableWin.pdb ??0CInputManager@@QAE@ABVCInputManagerInit@@_N@Z, out of line in retail (0x009F5BD0, called by the
    // CInputManagerDX constructor 0x00A60050). Declaration only.
    CInputManager(const CInputManagerInit& init, bool exclusive);       // 0x009F5BD0
protected:
    // Ego_r.pdb PMouse / PKeyboard / PJoysticks at the retail offsets (STLport vectors 0xC): the derived constructor resets the two
    // scoped pointers (+0x24, +0x28) and pushes the DirectX joystick on the vector (+0x2C). The rest stays opaque.
    unsigned char _pad_0x04[0x24 - 0x04];                                // +0x04 ProcessedEvents .. NoEventScansRunning (opaque)
    boost::scoped_ptr<CMouse> PMouse;                                    // +0x24
    boost::scoped_ptr<CKeyboard> PKeyboard;                              // +0x28
    std::vector<CCountedPointer<CJoystick> > PJoysticks;                 // +0x2c
    unsigned char _pad_0x38[0x80 - 0x38];                                // +0x38 Loading .. NoUpdates (opaque)
#elif defined(FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT) || defined(FABLE_RETAIL_CINPUTMANAGER_JOYSTICKS)
protected:
    unsigned char _pad_0x04[0x2c-4];
    std::vector<CCountedPointer<CJoystick> > PJoysticks;
    unsigned char _pad_0x38[0x80-0x38];
#elif defined(FABLE_RETAIL_ACTION_NAME_PASS33)
// ?GetKeyboard@CInputManager@@QAEAAVCKeyboard@@XZ in FableWin.
// GetActionName expands the accessor and calls GetKeyName in slot 4.
public:
    CKeyboard& GetKeyboard() { return *PKeyboard; }
protected:
    unsigned char _pad_0x04[0x28-4];
    boost::scoped_ptr<CKeyboard> PKeyboard;
    unsigned char _pad_0x2c[0x80-0x2c];
#elif defined(FABLE_RETAIL_EVENT_SCAN_END_PASS33)
protected:
    // NoEventScansRunning at +0x20, mutated by the const scan operations.
    unsigned char _pad_0x04[0x20-4];
    mutable long NoEventScansRunning;
    unsigned char _pad_0x24[0x80-0x24];
#elif defined(FABLE_RETAIL_CINPUTMANAGER_EVENTFLAGS)
    // Retail opt-in (chunk 1022, row 0x00418289 CMainGameComponent::Update): FableWin.pdb ?IsLoadingEvents@CInputManager@@QBE_NXZ
    // (0x018A6700) / ?IsSavingEvents@CInputManager@@QBE_NXZ (0x018A6720), inline in retail (Update tests PInputManager's bytes +0x38
    // and +0x39 in place, 0x0041842D / 0x00418432): the Ego_r.pdb members Loading +0x38 / Saving +0x39. Same layout as the pad.
    bool IsLoadingEvents() const { return Loading; }
    bool IsSavingEvents() const { return Saving; }
private:
    unsigned char _pad_0x04[0x38 - 0x04];                                // +0x04 ProcessedEvents .. PJoysticks, +0x30 (opaque)
    bool          Loading;                                               // +0x38
    bool          Saving;                                                // +0x39
    unsigned char _pad_0x3a[0x80 - 0x3a];                                // +0x3a Checksum .. NoUpdates (opaque)
#else
private:
    unsigned char _pad_0x04[0x80 - 0x04];                                // +0x04 data members (opaque, see above)
#endif
#ifdef FABLE_RETAIL_CINPUTMANAGER_SETHASINPUTFOCUS
public:
 // Opt-in (row 0x009A5A30 CSystemManager::SetHasInputFocus, kit LF2_SYSMGR_1): Ego_r.pdb / FableWin.pdb
 // ?SetHasInputFocus@CInputManager@@QAEX_N@Z, out of line at 0x009F4E20 (landed). Declaration only; no layout change.
 void SetHasInputFocus(bool hasFocus);                                                                 // 0x009F4E20
#endif
#ifdef FABLE_RETAIL_CINPUTMANAGER_STREAMINPUTS
public:
 // Opt-in (rows 0x00416268, 0x0041627F): Ego_r.pdb / FableWin.pdb ?StreamInputsToFile@ / ?StreamInputsFromFile@CInputManager@@QAEXABVCVersion@@ABVCWideString@@@Z.
 // Declarations only; no layout change.
 void StreamInputsToFile(const class CVersion& version, const class CWideString& file_name);           // 0x009F4CF0
 void StreamInputsFromFile(const class CVersion& version, const class CWideString& file_name);         // 0x009F5E10
#endif
};
FABLE_STATIC_ASSERT_AT(60, sizeof(CInputManager) == 0x80);
#ifdef FABLE_RETAIL_CINPUTMANAGER_ISJOYSTICKEVENTINQUEUE_ONE
extern CInputManager* GPInputManager;                                   // 0x013B8388
#endif
#ifdef FABLE_RETAIL_CINPUTMANAGER_JOYSTICKQUEUE
extern CInputManager* PInputManager;                                    // 0x013B8388 ?PInputManager@@3PAVCInputManager@@A
#endif
#endif // FABLE_ENGINE_CINPUTMANAGER_H

#if defined(FABLE_RETAIL_PASS31_CINPUTMANAGER_UPDATE_HELPERS) && !defined(FABLE_RETAIL_PASS31_CINPUTMANAGER_UPDATE_HELPERS_DEFINED)
#define FABLE_RETAIL_PASS31_CINPUTMANAGER_UPDATE_HELPERS_DEFINED
inline void CInputManager::LoadEventPackage() {
    const CInputEventPackage& package=LoadedEventPackages[CurrentFilePackageIndex];
    if(package.TimeStamp==TimeStamp) {
        SetEventsFromEventPackage(package);
        Checksum.Checksum4=CalculateInternalChecksum();
        ++CurrentFilePackageIndex;
    }
}
inline void CInputManager::EmptyEventStore() {
    ProcessedEvents.clear();
    EventStore.clear();
    NoStoredEvents=0;
}
inline bool CInputManager::AddEventToStore(const CInputEvent& event) {
    EventStore.push_back(event);
    ++NoStoredEvents;
    return true;
}
#endif
