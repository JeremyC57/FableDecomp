// CGameJoystickManager::Get() -- lazily created singleton: when the static counted pointer PClass is empty, new a CGameJoystickManager (CBase root, device number 0, "set" flag false) and Reset PClass to it; return the managed object
// Leaf: ?Get@CGameJoystickManager@@SIAAV1@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049BB90, 88 bytes, plain `ret` (static __fastcall with no arguments:
//   FableWin.pdb `?Get@CGameJoystickManager@@SIAAV1@XZ`, `static CGameJoystickManager& Get()`).
// Callees: 0x00BFEA1A operator new (0x0C bytes, null-tested), 0x0099A2F0 CBaseClassNonCopyable::CBaseClassNonCopyable, 0x0049BCE0
//   CCountedPointer<CGameJoystickManager>::Reset (landed, __fastcall on &PClass = 0x013B89A0, `mov ecx,offset`).
// Globals: 0x013B89A0 CGameJoystickManager::PClass (CCountedPointer {object +0, count block +4}; its dynamic
//   initializer/atexit destructor are named in the PDB). Vtable 0x01238B54 (CGameJoystickManager, rtti-vtables.tsv).
// Shape: `if (!PClass.Get()) PClass.Reset(new CGameJoystickManager); return *PClass;` -- the inline constructor
//   (`: MainPlayerJoystickDeviceNumber(0), MainPlayerJoystickDeviceNumberSet(false)`, as the landed out-of-line
//   constructor 0x0049BB60) is expanded into both new-arms (the null arm pushes `xor esi,esi`), and the object is
//   re-read from PClass after the Reset. The class is the polymorphic form of engine/CGameJoystickManager.h.
// Label correction: catalogued as `_global::Get`; the PDB name is CGameJoystickManager::Get.
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_BASE
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_VIRTUAL_DTOR
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_MAINPLAYERJOYSTICK
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_PCLASS
#include "engine/CCountedPointer.h"
#include "engine/CGameJoystickManager.h"

inline CGameJoystickManager::CGameJoystickManager()
    : MainPlayerJoystickDeviceNumber(0), MainPlayerJoystickDeviceNumberSet(false)
{
}

CGameJoystickManager& __fastcall CGameJoystickManager::Get()
{
    if (!PClass.Get())
        PClass.Reset(new CGameJoystickManager);
    return *PClass;
}