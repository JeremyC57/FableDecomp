// CInputEvent::SetAsMouseWheelMovement(float delta, double time) -- a mouse (device 3) wheel event (kind 14): both times from one double, the delta at +0x14
// Leaf: ?SetAsMouseWheelMovement@CInputEvent@@QAEXMN@Z
// NF537 (2026-11-30; F535 P6 candidate): Ego_r.pdb / FableWin.pdb ?SetAsMouseWheelMovement@CInputEvent@@QAEXMN@Z, the spelling the table
//   binds here (witness 0x00AB5420). The PDB makes the first argument a float (the wheel movement, stored whole into the movement Z at +0x14:
//   `mov eax,[esp+4] ; mov [ecx+14h],eax`), as the NF133 SetAsJoystickButtonPressed respell read its pressure word.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A04000, length 48 bytes.
// Shape: the doubles narrowed with `fst`/`fstp`, no frame.
class C2DVector { public: float X, Y; };
#include "engine/C3DVector.h"
class CInputEvent { public:                               // 0x34 bytes: a payload union, the device (+0x20), the kind (+0x28), two times
    long      m_key;                               // +0x00 (also a C2DVector at +0)
    long      m_4;                                 // +0x04
    bool      m_8;                                 // +0x08
    unsigned char _pad09[3];
    C3DVector m_movement;                          // +0x0c
    C2DVector m_position;                          // +0x18
    long      m_device;                            // +0x20 (1 joystick, 2 keyboard, 3 mouse)
    long      m_24;
    long      m_kind;                              // +0x28
    float     m_time;                              // +0x2c
    float     m_time2;                             // +0x30
    void SetAsMouseWheelMovement(float delta, double time);
};

void CInputEvent::SetAsMouseWheelMovement(float delta, double time)
{
    m_time2 = (float)time;
    m_device = 3;
    m_time = (float)time;
    m_kind = 14;
    m_movement.Z = delta;

}