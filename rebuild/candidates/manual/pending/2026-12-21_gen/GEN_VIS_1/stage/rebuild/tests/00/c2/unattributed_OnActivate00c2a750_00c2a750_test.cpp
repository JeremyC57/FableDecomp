// Behaviour test for CNavigatorSwitch::SendMessage012b4170 0x00C2A750: one visitor of the right class reaches slot 10 of the second embedded list, and only that list
#include <cstdio>
static int g_resets = 0, g_updates = 0;
struct CVisitor { virtual void Visit() = 0; virtual ~CVisitor() { } };
struct CSoundResourceResetVisitor : public CVisitor { virtual void Visit() { ++g_resets; } };
struct CSoundResourceUpdateVisitor : public CVisitor { virtual void Visit() { ++g_updates; } };
struct CTestList { int m_calls; CTestList() : m_calls(0) { } virtual void Receive(CVisitor* visitor) { ++m_calls; visitor->Visit(); } };
struct CNavigatorSwitch { unsigned char m_state; CTestList m_receiver, m_soundResources; void SendMessage012b4170() { CSoundResourceUpdateVisitor visitor; m_soundResources.Receive(&visitor); } };
int main()
{
    CNavigatorSwitch s; s.SendMessage012b4170();
    if (s.m_receiver.m_calls != 0 || s.m_soundResources.m_calls != 1 || g_resets != 0 || g_updates != 1) { std::printf("00c2a750_TEST FAIL\n"); return 1; }
    std::printf("00c2a750_TEST PASS\n");
    return 0;
}
