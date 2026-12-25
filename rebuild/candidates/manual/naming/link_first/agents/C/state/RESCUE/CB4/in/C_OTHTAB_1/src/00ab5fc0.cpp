// CKeyboardDX::~CKeyboardDX() -- DirectInput keyboard dtor: unacquire and release the DirectInput keyboard device, then ~CKeyboard
// Leaf: ??1CKeyboardDX@@UAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AB5FC0.
// Identity: Ego_r.pdb ??1CKeyboardDX@@UAE@XZ; members from +0x3414, sizeof 0x3614 (retail).
// Callees: IDirectInputDevice8W::Unacquire (slot 8) and Release (slot 2), ~CKeyboard (FABLE_RETAIL_CKEYBOARD).
// Shape: `DKeyboard->Unacquire(); DKeyboard->Release();`.
// Unit: the constructor 0x00AB64E0 stands here too, because Fable.exe has this destructor expanded in the deleting destructor 0x00AB6A50 of the class table 0x0129EA60.
#include <string.h>
#include "engine/CKeyboardDX.h"
class CInputManager {};
class CInputManagerDX : public CInputManager {
public:
    unsigned char   _pad00[0x80];
    IDirectInput8W* DInput;                                  // +0x80
};
extern "C" const _GUID GUID_SysKeyboard;                     // 0x012ACA94
extern "C" const DIDATAFORMAT c_dfDIKeyboard;                // 0x012AE004

CKeyboardDX::CKeyboardDX(CInputManagerDX& manager, bool exclusive)
    : CKeyboard(manager, exclusive), InputManagerDX(manager)
{
    memset(KeyStates, 0, sizeof(KeyStates));
    if (manager.DInput->CreateDevice(GUID_SysKeyboard, &DKeyboard, 0) == 0
        && SetExclusiveMode(exclusive)
        && DKeyboard->SetDataFormat(&c_dfDIKeyboard) == 0) {
        DIPROPDWORD prop;
        prop.diph.dwSize = sizeof(DIPROPDWORD);
        prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
        prop.diph.dwObj = 0;
        prop.diph.dwHow = 0;
        prop.dwData = 0x100;
        if (DKeyboard->SetProperty(*(const _GUID*)1, &prop.diph) == 0 && DKeyboard->Acquire() == 0)
            Acquired = true;
    }
    InputKeyToDXKey[0] = 0x00;  InputKeyToDXKey[1] = 0x01;  InputKeyToDXKey[2] = 0x02;  InputKeyToDXKey[3] = 0x03;
    InputKeyToDXKey[4] = 0x04;  InputKeyToDXKey[5] = 0x05;  InputKeyToDXKey[6] = 0x06;  InputKeyToDXKey[7] = 0x07;
    InputKeyToDXKey[8] = 0x08;  InputKeyToDXKey[9] = 0x09;  InputKeyToDXKey[10] = 0x0a; InputKeyToDXKey[11] = 0x0b;
    InputKeyToDXKey[12] = 0x0c; InputKeyToDXKey[13] = 0x0d; InputKeyToDXKey[14] = 0x0e; InputKeyToDXKey[15] = 0x0f;
    InputKeyToDXKey[16] = 0x10; InputKeyToDXKey[17] = 0x11; InputKeyToDXKey[18] = 0x12; InputKeyToDXKey[19] = 0x13;
    InputKeyToDXKey[20] = 0x14; InputKeyToDXKey[21] = 0x15; InputKeyToDXKey[22] = 0x16; InputKeyToDXKey[23] = 0x17;
    InputKeyToDXKey[24] = 0x18; InputKeyToDXKey[25] = 0x19; InputKeyToDXKey[26] = 0x1a; InputKeyToDXKey[27] = 0x1b;
    InputKeyToDXKey[28] = 0x1c; InputKeyToDXKey[29] = 0x1d; InputKeyToDXKey[30] = 0x1e; InputKeyToDXKey[31] = 0x1f;
    InputKeyToDXKey[32] = 0x20; InputKeyToDXKey[33] = 0x21; InputKeyToDXKey[34] = 0x22; InputKeyToDXKey[35] = 0x23;
    InputKeyToDXKey[36] = 0x24; InputKeyToDXKey[37] = 0x25; InputKeyToDXKey[38] = 0x26; InputKeyToDXKey[39] = 0x27;
    InputKeyToDXKey[40] = 0x28; InputKeyToDXKey[41] = 0x29; InputKeyToDXKey[42] = 0x2a; InputKeyToDXKey[43] = 0x2b;
    InputKeyToDXKey[44] = 0x2c; InputKeyToDXKey[45] = 0x2d; InputKeyToDXKey[46] = 0x2e; InputKeyToDXKey[47] = 0x2f;
    InputKeyToDXKey[48] = 0x30; InputKeyToDXKey[49] = 0x31; InputKeyToDXKey[50] = 0x32; InputKeyToDXKey[51] = 0x33;
    InputKeyToDXKey[52] = 0x34; InputKeyToDXKey[53] = 0x35; InputKeyToDXKey[54] = 0x36; InputKeyToDXKey[55] = 0x37;
    InputKeyToDXKey[56] = 0x38; InputKeyToDXKey[57] = 0x39; InputKeyToDXKey[58] = 0x3a; InputKeyToDXKey[59] = 0x3b;
    InputKeyToDXKey[60] = 0x3c; InputKeyToDXKey[61] = 0x3d; InputKeyToDXKey[62] = 0x3e; InputKeyToDXKey[63] = 0x3f;
    InputKeyToDXKey[64] = 0x40; InputKeyToDXKey[65] = 0x41; InputKeyToDXKey[66] = 0x42; InputKeyToDXKey[67] = 0x43;
    InputKeyToDXKey[68] = 0x44; InputKeyToDXKey[69] = 0x45; InputKeyToDXKey[70] = 0x46; InputKeyToDXKey[71] = 0x47;
    InputKeyToDXKey[72] = 0x48; InputKeyToDXKey[73] = 0x49; InputKeyToDXKey[74] = 0x4a; InputKeyToDXKey[75] = 0x4b;
    InputKeyToDXKey[76] = 0x4c; InputKeyToDXKey[77] = 0x4d; InputKeyToDXKey[78] = 0x4e; InputKeyToDXKey[79] = 0x4f;
    InputKeyToDXKey[80] = 0x50; InputKeyToDXKey[81] = 0x51; InputKeyToDXKey[82] = 0x52; InputKeyToDXKey[83] = 0x53;
    InputKeyToDXKey[84] = 0x57; InputKeyToDXKey[85] = 0x58; InputKeyToDXKey[86] = 0x64; InputKeyToDXKey[87] = 0x65;
    InputKeyToDXKey[88] = 0x66; InputKeyToDXKey[89] = 0x70; InputKeyToDXKey[90] = 0x79; InputKeyToDXKey[91] = 0x7b;
    InputKeyToDXKey[92] = 0x7d; InputKeyToDXKey[93] = 0x8d; InputKeyToDXKey[94] = 0x90; InputKeyToDXKey[95] = 0x91;
    InputKeyToDXKey[96] = 0x92; InputKeyToDXKey[97] = 0x93; InputKeyToDXKey[98] = 0x94; InputKeyToDXKey[99] = 0x95;
    InputKeyToDXKey[100] = 0x96; InputKeyToDXKey[101] = 0x97; InputKeyToDXKey[102] = 0x9c; InputKeyToDXKey[103] = 0x9d;
    InputKeyToDXKey[104] = 0xb3; InputKeyToDXKey[105] = 0xb5; InputKeyToDXKey[106] = 0xb7; InputKeyToDXKey[107] = 0xb8;
    InputKeyToDXKey[108] = 0xc7; InputKeyToDXKey[109] = 0xc8; InputKeyToDXKey[110] = 0xc9; InputKeyToDXKey[111] = 0xcb;
    InputKeyToDXKey[112] = 0xcd; InputKeyToDXKey[113] = 0xcf; InputKeyToDXKey[114] = 0xd0; InputKeyToDXKey[115] = 0xd1;
    InputKeyToDXKey[116] = 0xd2; InputKeyToDXKey[117] = 0xd3; InputKeyToDXKey[118] = 0xdb; InputKeyToDXKey[119] = 0xdc;
    InputKeyToDXKey[120] = 0xdd; InputKeyToDXKey[121] = 0xc5;
}

CKeyboardDX::~CKeyboardDX()
{
    DKeyboard->Unacquire();
    DKeyboard->Release();
}
