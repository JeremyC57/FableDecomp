// CInputEvent::SetAsCharPressed(unsigned short character, double time) -- a keyboard (device 2) event of kind 15: both times from one double, the 16-bit character at +0
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Leaf: ?SetAsCharPressed@CInputEvent@@QAEXGN@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A03CB0, length 48 bytes.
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
    void SetAsCharPressed(unsigned short character, double time);
};

void CInputEvent::SetAsCharPressed(unsigned short character, double time)
{
    m_time2 = (float)time;
    m_device = 2;
    m_time = (float)time;
    m_kind = 15;
    *(unsigned short*)&m_key = character;
}
// Naming (NF495, 2026-11-29): self ?SetAsKeyboardCharacter@CInputEvent@@QAEXGN@Z (registered descriptive) -> ?SetAsCharPressed@CInputEvent@@QAEXGN@Z: both PDB name sets (Ego_r / FableWin spell the wchar_t parameter _W; VC7.1 retail wchar_t is unsigned short, G); Ego_r lib_input_event.obj defines SetAsCharPressed then SetAsCharReleased between SetAsLeftMouseButtonPressed and SetAsLeftMouseButtonHeld (extent + bracket IN), the retail order 0x00A03CB0 < 0x00A03CE0; the only retail caller CInputManager::Update 0x009F57A0 (Codex pass 31) calls it on the pressed branch.
