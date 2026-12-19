// CInputManagerDX::CInputManagerDX(const CInputManagerInit& init, bool exclusive) -- build the generic input manager, create the DirectInput8 interface on the application's instance handle, then create the DirectX joystick (kept in the joystick list), keyboard and mouse devices the init record asks for
// Leaf: ??0CInputManagerDX@@QAE@ABVCInputManagerInit@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A60050, 333 bytes, `ret 8`. Vtable 0x0129D620.
// Identity: Ego_r.pdb / FableWin.pdb ??0CInputManagerDX@@QAE@ABVCInputManagerInit@@_N@Z (bound in reloc_bindings.tsv for this
//   address); the devices' ctors are ??0CJoystickDX@@QAE@AAVCInputManagerDX@@_N@Z / ??0CKeyboardDX@@... / ??0CMouseDX@@...
//   (both PDBs: a manager REFERENCE and the same bool, here forwarded as `push ebx ; push esi`).
// Callees: CInputManager::CInputManager(const CInputManagerInit&, bool) @ 0x009F5BD0, GFGetSystemManager @ 0x009A4EC0
//   (?GFGetSystemManager@@YIPAVCSystemManager@@XZ, both PDBs), DirectInput8Create @ 0x00BFEFF8 (import thunk;
//   IID_IDirectInput8W @ 0x012ACBF4), operator new @ 0x00BFEA1A, CJoystickDX @ 0x00AB7850 (0xD44 bytes), CKeyboardDX @
//   0x00AB64E0 (0x3614 bytes), CMouseDX @ 0x00AB5D00 (0x4860 bytes), CCountedPointer<CJoystick>(CJoystick*) @ 0x00A5FC30
//   (retail keeps this instantiation out of line), the joystick vector's _M_insert_overflow @ 0x00A5FEF0, operator delete @
//   0x00BFE9BC (count block), the devices' deleting destructors (slot 0).
// Layout: Ego_r.pdb CInputManager with retail 12-byte STLport vectors (ProcessedEvents +0x04, EventStore +0x10,
//   NoStoredEvents +0x1C, NoEventScansRunning +0x20, PMouse +0x24, PKeyboard +0x28, PJoysticks +0x2C; PDB +0x2C..+0x34);
//   CInputManagerDX::DInput +0x80 (PDB +0x90); CSystemManager::WinInstanceHandle +0x90 (PDB +0x88). CInputManagerInit is the
//   PDB's three bools (UseMouse +0, UseJoystick +1, UseKeyboard +2). RTTI bases (ghidra_out/rtti_bases.tsv): CInputManager :
//   CBaseClass, CJoystickDX : CJoystick (no base), CKeyboardDX : CKeyboard : CBaseClassNonCopyable, CMouseDX : CMouse :
//   CBaseClassNonCopyable. Retyped onto the shared headers (kit LF2_INPUTDX_1): engine/CJoystick.h's polymorphic class with its whole
//   retail vtable (FABLE_RETAIL_CJOYSTICK_VIRTUALS, so the DeleteData COMDAT this TU emits calls the destructor in slot 9, as
//   0x00A5FB70), engine/CJoystickDX.h (constructor and overrides, FABLE_RETAIL_CJOYSTICKDX_CTOR), engine/CKeyboard.h / CMouse.h /
//   CMouseDX.h (retail opt-ins), engine/CInputManager.h (FABLE_RETAIL_CINPUTMANAGER_DEVICES: constructor and the typed device members),
//   engine/CInputManagerInit.h and engine/CSystemManager.h (FABLE_RETAIL_CSYSTEMMANAGER_WININSTANCEHANDLE). CKeyboardDX and
//   CInputManagerDX have no shared header and stay local. The vector's _M_insert_overflow is the declaration only
//   (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY): retail calls 0x00A5FEF0 and this TU emits no copy of it.
// Shape: the joystick goes through a counted-pointer temporary (out-of-line constructor, inline STLport push_back copy and
//   the inline release); keyboard and mouse are boost::scoped_ptr::reset (Boost 1.30 swap: old pointer read, new one stored, old one deleted).
//   The instance handle is read through the PDB accessor CSystemManager::GetWinInstanceHandle() (QAEPAUHINSTANCE__@@XZ):
//   with a direct member read VC7.1 reloads the joystick count block for operator delete into eax; through the inline
//   accessor it uses ecx, as retail.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CJOYSTICKDX
#define FABLE_RETAIL_CJOYSTICKDX_RTTI_DECLS
#define FABLE_RETAIL_CJOYSTICKDX_RUMBLE_DECLS
#define FABLE_RETAIL_CJOYSTICKDX_SELFROWS_HP_DEV2P1_2
#define FABLE_RETAIL_CJOYSTICKDX_CTOR
#define FABLE_RETAIL_CMOUSE
#define FABLE_RETAIL_CKEYBOARD
#define FABLE_RETAIL_CINPUTMANAGER_DEVICES
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_WININSTANCEHANDLE
#include "engine/CInputEvent.h"
#include "engine/CMouseDX.h"
#include "engine/CJoystickDX.h"
#include "engine/CKeyboard.h"
#include "engine/CInputManager.h"
#include "engine/CSystemManager.h"
extern "C" const _GUID IID_IDirectInput8W;          // 0x012ACBF4
struct IDirectInput8W;
struct IUnknown;
extern "C" long __stdcall DirectInput8Create(HINSTANCE__* instance, unsigned long version, const _GUID& iid, void** out, IUnknown* outer);   // 0x00BFEFF8
class CKeyboardDX : public CKeyboard {              // no shared header; vtable 0x0129EA60
public:
    CKeyboardDX(CInputManagerDX& manager, bool exclusive);   // 0x00AB64E0
    virtual bool Update();                          // slot 1 0x00AB69F0
    virtual bool SetExclusiveMode(bool exclusive);  // slot 2 0x00AB6450
    unsigned char _body[0x3614 - 0x3414];           // InputManagerDX +0x3414 .. Acquired +0x3610
};
class CInputManagerDX : public CInputManager {   // vtable 0x0129D620
public:
    IDirectInput8W* DInput;                        // +0x80
    CInputManagerDX(const CInputManagerInit& init, bool exclusive);
    virtual ~CInputManagerDX();
};

CInputManagerDX::CInputManagerDX(const CInputManagerInit& init, bool exclusive)
    : CInputManager(init, exclusive), DInput(0)
{
    HINSTANCE__* instance = GFGetSystemManager()->GetWinInstanceHandle();
    DirectInput8Create(instance, 0x800, IID_IDirectInput8W, (void**)&DInput, 0);
    if (init.UseJoystick)
        PJoysticks.push_back(CCountedPointer<CJoystick>(new CJoystickDX(*this, exclusive)));
    if (init.UseKeyboard)
        PKeyboard.reset(new CKeyboardDX(*this, exclusive));
    if (init.UseMouse)
        PMouse.reset(new CMouseDX(*this, exclusive));
}