// CTCActionUseScriptedHook::CTCActionUseScriptedHook(CThing& owner) -- CTCBase(owner), own vtable, usable and every flag cleared, the two UIDs zeroed, the two intelligent pointers and the two strings default-built, then registered for global updates
// Leaf: ??0CTCActionUseScriptedHook@@QAE@AAVCThing@@@Z
// Naming (NF456, r454b): the constructor takes `CThing&`, ??0CTCActionUseScriptedHook@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCActionUseScriptedHook@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00729A90, length 142 bytes (+2 int3 padding). `ret 4`. Vtable 0x0126664C.
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 and
// CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (x2: the inline CIntelligentPointer(T*) ctor with a null item, vtable
// 0x01238C6C), CCharString::CCharString() @ 0x0099E4B0 (x2), CTCBase::AddToGlobalTCs @ 0x00686ED0 (body).
// Shape: one shared zero register (ebx) for every false/zero initialiser; members in declaration order, each 64-bit UID as two
// dword stores; the intelligent pointer's vtable store sits between its base ctor and SetPItem(0).
// Layout: PDB CTCActionUseScriptedHook (0x50; derives from CTCBase directly, OnActionUse is non-virtual): Usable +0xC,
// ForceConfirmation +0xD, WaitingForConfirmation +0xE, PerformAction +0xF, TeleportToRegionEntrance +0x10,
// EntranceConnectedToUID +0x18, PEntranceConnectedTo +0x20, EntranceLocked +0x28, CameraTrackUID +0x30, PCameraTrack +0x38,
// SoundName +0x40, AnimationName +0x44, ReplacementObject +0x48, ReversedOnMiniMap +0x4C, HiddenOnMiniMap +0x4D.
// TU: the destructor 0x00729A50 stands in front of this constructor in Fable.exe. With both in one file the deleting destructor 0x0072A450 beside the class table takes
//   the destructor in line (75 bytes), as Fable.exe has it.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_VT_CTCACTIONUSESCRIPTEDHOOK
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CTCActionUseScriptedHook.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
class CThing;
class CBaseObject;

class CBaseObjectPointer;

CTCActionUseScriptedHook::~CTCActionUseScriptedHook()
{
    RemoveFromGlobalTCs();
}

CTCActionUseScriptedHook::CTCActionUseScriptedHook(CThing& owner)
    : CTCBase(owner)
    , Usable(true)
    , ForceConfirmation(false)
    , WaitingForConfirmation(false)
    , PerformAction(false)
    , TeleportToRegionEntrance(false)
    , EntranceConnectedToUID(0)
    , PEntranceConnectedTo(0)
    , EntranceLocked(false)
    , CameraTrackUID(0)
    , PCameraTrack(0)
    , ReplacementObject(0)
    , ReversedOnMiniMap(false)
    , HiddenOnMiniMap(false)
{
    AddToGlobalTCs();
}
