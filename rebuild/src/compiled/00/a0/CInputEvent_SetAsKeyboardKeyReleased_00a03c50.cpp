// CInputEvent::SetAsKeyboardKeyReleased(EInputKey key, double time2, double time) -- a keyboard (device 2) event of kind 3 with two separate times (+0x30 from the first double, +0x2c from the second) and the key at +0
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A03C50, length 48 bytes.
// Shape: the doubles narrowed with `fst`/`fstp`, no frame.
// Leaf: ?SetAsKeyboardKeyReleased@CInputEvent@@QAEXW4EInputKey@@NN@Z
// NF537 (2026-11-30; item 4, NF533-1 screen): the key parameter takes its Ego_r.pdb / FableWin.pdb type EInputKey (was long), the
//   spelling the table binds here; engine/CInputEvent.h does not declare SetAsKeyboardKeyReleased (row-local respell). Same argument word.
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
    void SetAsKeyboardKeyReleased(EInputKey key, double time2, double time);
};

void CInputEvent::SetAsKeyboardKeyReleased(EInputKey key, double time2, double time)

{
    m_time2 = (float)time2;
    m_device = 2;
    m_time = (float)time;
    m_kind = 3;
    m_key = key;
}