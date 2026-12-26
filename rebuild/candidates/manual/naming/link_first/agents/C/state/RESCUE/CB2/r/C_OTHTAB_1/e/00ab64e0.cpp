// CKeyboardDX::CKeyboardDX(CInputManagerDX& manager, bool exclusive) -- build the DirectInput keyboard: CKeyboard base, remember the input manager, clear the key states, create the system-keyboard device, set its cooperative level, data format and a 256-entry buffer and acquire it, then fill the engine-key -> DIK scan-code table
// Leaf: ??0CKeyboardDX@@QAE@AAVCInputManagerDX@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB64E0, length 1293 bytes, `ret 8`.
// Callees: CKeyboard::CKeyboard(CInputManager*, bool) @ 0x00A66930 (manifest label "NHeroInformationScreens_Keyboard_Constructor"
//   is propagated), CKeyboardDX::SetExclusiveMode(bool) @ 0x00AB6450 (landed; bound statically inside the ctor), the
//   IDirectInput8 COM slot 3 (+0x0c CreateDevice) on the manager's DirectInput (+0x80), and the IDirectInputDevice8 COM
//   slots 6 (+0x18 SetProperty), 7 (+0x1c Acquire) and 11 (+0x2c SetDataFormat). Vtable 0x0129EA60.
//   Data: GUID_SysKeyboard @ 0x012ACA94, c_dfDIKeyboard @ 0x012AE004; DIPROP_BUFFERSIZE = (GUID*)1.
// Layout: retail CKeyboardDX (as the landed CKeyboardDX::SetExclusiveMode 0x00AB6450 / GetKeyName 0x00AB6180): InputManagerDX
//   +0x3414, DKeyboard +0x3418, KeyStates[256] +0x341c, InputKeyToDXKey[122] +0x351c, Acquired +0x3610. The PDB view
// Shape: the key-state clear is an inlined memset (`rep stosd`, 0x40 dwords); HRESULTs are compared with DI_OK (`test ; jne`);
//   the zero and 0x10 key-table entries reuse the DIPROPDWORD constants VC7.1 keeps in ebp/ebx.
// Thin row: the function stands in the unit of 0x00AB5FC0, which writes the class table; no code of its own here.
#include "../src/compiled/00/ab/CKeyboardDX_CKeyboardDX_00ab5fc0.cpp"
