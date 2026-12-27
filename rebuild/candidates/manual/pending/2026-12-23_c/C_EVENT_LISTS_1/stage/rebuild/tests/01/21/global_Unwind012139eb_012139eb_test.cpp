// Behaviour test for 0x012139EB, unwind code of the constructor 0x00C2CBD0: the destructor of the channel list (0x00C2D030) runs when the second or the third step throws. It runs the row's own code: the whole test of 0x00C2CBD0, and with exceptions each throwing step again, for four fillings of the memory and with and without another system.
#define main TestOfTheConstructor
#include "../tests/00/c2/CEventScript_CEventScript_00c2cbd0_test.cpp"
#undef main
#ifdef _CPPUNWIND
static const void* Table(const void* object) { return *static_cast<const void* const*>(object); }
static int CheckUnwind()
{
    CSoundAtmos* whole = new CSoundAtmos(NewSystem()); const void* gone[4] = { 0, 0, 0, 0 };
    const void* live[4] = { Table(whole), Table(&whole->m_channels), Table(&whole->m_channels.m_tree), Table(&whole->m_mixer) };
    for (int which = 0; which < 16; ++which)
        for (g_throwAt = 1; g_throwAt < 4; ++g_throwAt)
        {
            static double room[(sizeof(CSoundAtmos) + 47) / 8]; unsigned char* raw = reinterpret_cast<unsigned char*>(room); const int fill = 0x31 + 17 * (which >> 2); std::memset(raw, fill, sizeof(room));
            PKCDeferredBank* systems[3] = { NewSystem(), NewSystem(), NewSystem() }; g_newSystem[1] = which & 1 ? systems[1] : 0; g_newSystem[2] = which & 2 ? systems[2] : 0; int last = which & 2 ? 2 : which & 1;
            int caught = 0, trees = g_nTrees; g_log[0] = 0; g_steps[0] = 0; g_treeDead = 0; g_active = reinterpret_cast<CSoundAtmos*>(raw + 16);
            try { ::new (raw + 16) CSoundAtmos(systems[0]); } catch (int number) { caught = number; }
            if (caught != g_throwAt || std::strcmp(g_steps, g_throwAt == 1 ? "1" : g_throwAt == 2 ? "12" : "123") || std::strstr(g_log, "~atmos") || std::strstr(g_log, "DeleteAtmos")) return 1;
            if (g_throwAt == 1 ? g_nTrees != trees + 1 || g_treeDead != 0 : g_nTrees != trees || g_treeDead != &g_active->m_channels.m_tree) return 2;      // a tree whose own constructor throws has no destructor run
            for (int i = 0; i < 3; ++i) if (systems[i]->m_atmospheres.GetCount() != (g_throwAt == 3 && i == last)) return 3;      // the unwinding takes nothing off the system's list
            const void* now[4] = { Table(g_active), Table(&g_active->m_channels), Table(&g_active->m_channels.m_tree), Table(&g_active->m_mixer) };
            for (int part = 0; part < (g_throwAt == 1 ? 3 : 4); ++part)      // each destructor leaves the class table of the base behind, the same one every time
            {
                if (!gone[part]) gone[part] = now[part];
                if (now[part] == live[part] || now[part] != gone[part]) return 4;
            }
            for (int j = 0; j < 16; ++j) if (raw[j] != fill || raw[16 + sizeof(CSoundAtmos) + j] != fill) return 5;
            g_active = 0;
        }
    g_throwAt = 0; g_newSystem[1] = g_newSystem[2] = 0;
    return 0;
}
#else
static int CheckUnwind() { return 0; }
#endif
int main()
{
    int step = TestOfTheConstructor(); if (step) return step;
    step = CheckUnwind();
    if (step) { std::printf("012139eb FAIL unwind step %d\n", step); return 1; }
    std::printf("012139eb_TEST PASS\n");
    return 0;
}
