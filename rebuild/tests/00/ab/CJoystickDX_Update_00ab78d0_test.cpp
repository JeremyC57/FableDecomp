// Behaviour test for 0x00AB78D0 CJoystickDX::Update: the base class's Update first, then the buffered events, both on the same object; linked with the row object.
#include <cstdio>
static int g_seq = 0; static void* g_base = 0; static void* g_events = 0;
class CJoystick { public: virtual void Update(); };
class CJoystickDX : public CJoystick { public: virtual void Update();                  // the row
protected: bool UpdateEvents(); };
void CJoystick::Update() { g_seq = g_seq * 10 + 1; g_base = this; }                    // stub: 0x009E41B0
bool CJoystickDX::UpdateEvents() { g_seq = g_seq * 10 + 2; g_events = this; return false; }   // stub: 0x00AB6E40

int main()
{
    void* place[4] = { 0, 0, 0, 0 }; CJoystickDX* p = (CJoystickDX*)place;
    p->CJoystickDX::Update();
    bool ok = g_seq == 12 && g_base == place && g_events == place && !place[0] && !place[1] && !place[2] && !place[3];
    std::printf(ok ? "00ab78d0_TEST PASS\n" : "00ab78d0_TEST FAIL\n");
    return ok ? 0 : 1;
}
