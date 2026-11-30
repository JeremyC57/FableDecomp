// CInputEvent::SetAsKeyboardKeyHeld(EInputKey key, double time2, double time) -- a keyboard (device 2) key-held event of kind 2 with two separate times (+0x30 from the first double, +0x2c from the second) and the key at +0
// Leaf: ?SetAsKeyboardKeyHeld@CInputEvent@@QAEXW4EInputKey@@NN@Z
// NF537 (2026-11-30; F535 P6 candidate, swapped pair with 0x00A03BF0): Ego_r.pdb / FableWin.pdb ?SetAsKeyboardKeyHeld@CInputEvent@@QAEXW4EInputKey@@NN@Z,
//   the spelling the table binds here (witness 0x009F50A0; the landed 0x009F5BD0 / 0x009F5170 declare Held(EInputKey,double,double) at
//   00A03C20). The old self ?SetAsKeyboardKeyPressed@CInputEvent@@QAEXJNN@Z had the twin's name (Pressed takes two arguments).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A03C20, length 48 bytes.
// Shape: the doubles narrowed with `fst`/`fstp`, no frame.
class C2DVector { public: float X, Y; };
enum EInputKey { };   // Ego_r.pdb enum (values unused here)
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
    void SetAsKeyboardKeyHeld(EInputKey key, double time2, double time);
};

void CInputEvent::SetAsKeyboardKeyHeld(EInputKey key, double time2, double time)

{
    m_time2 = (float)time2;
    m_device = 2;
    m_kind = 2;
    m_time = (float)time;
    m_key = key;
}