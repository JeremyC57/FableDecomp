// CInputEvent::SetAsJoystickButtonHeld(long button, float pressure, const C2DVector& position, double time) -- a joystick (device 1) event of kind 20: the button (stored as a byte) at +8, the pressure at +0xc, the stick position copied into +0, both times from one double
// Leaf: ?SetAsJoystickButtonHeld@CInputEvent@@QAEXJMABVC2DVector@@N@Z
// NF537 (2026-11-30; F535 P6 candidate): Ego_r.pdb / FableWin.pdb ?SetAsJoystickButtonHeld@CInputEvent@@QAEXJMABVC2DVector@@N@Z, the spelling
//   the table binds here (witness 0x009E42E0); engine/CInputEvent.h declares it at 0x00A040D0 (FABLE_RETAIL_CINPUTEVENT_JOYSTICK_SETTERS).
//   The landed twin 0x00A04090's NF133 reading: the first dword is the button (its low byte stored at +8), the second the float pressure
//   (copied whole to +0xc); the old (bool pressed, long button) reading named the same bytes the other way round. In-place respelling of the
//   row's local model (m_8 now a byte).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A040D0, length 64 bytes.
// Shape: the doubles narrowed with `fst`/`fstp`, no frame.
class C2DVector { public: float X, Y; };
#include "engine/C3DVector.h"
class CInputEvent { public:                               // 0x34 bytes: a payload union, the device (+0x20), the kind (+0x28), two times
    long      m_key;                               // +0x00 (also a C2DVector at +0)
    long      m_4;                                 // +0x04
    unsigned char m_8;                             // +0x08 (the button, a byte)
    unsigned char _pad09[3];
    C3DVector m_movement;                          // +0x0c
    C2DVector m_position;                          // +0x18
    long      m_device;                            // +0x20 (1 joystick, 2 keyboard, 3 mouse)
    long      m_24;
    long      m_kind;                              // +0x28
    float     m_time;                              // +0x2c
    float     m_time2;                             // +0x30
    void SetAsJoystickButtonHeld(long button, float pressure, const C2DVector& position, double time);
};

void CInputEvent::SetAsJoystickButtonHeld(long button, float pressure, const C2DVector& position, double time)
{
    m_8 = (unsigned char)button;
    m_kind = 20;
    m_device = 1;
    *(C2DVector*)&m_key = position;
    m_time2 = (float)time;
    m_time = (float)time;
    m_movement.X = pressure;

}