// Links the row object: CAIBrain::ForceReset(CBrainOutput&): ends the active state group, waits for its update, cleans it up and hands on the output that the clean-up left.
#include <stdio.h>
#include <string.h>
class CBrainOutput { public: unsigned long words[18]; CBrainOutput& operator=(const CBrainOutput& other); };
class CAIStateGroupBase { public: void Terminate(); void CleanupMain(); };
static unsigned long g_brain[48], g_group[8], g_next[8];
static char g_log[32]; static int g_n, g_left; static bool g_gives; static const void *g_from, *g_to; static CAIStateGroupBase* g_who;
static unsigned char& Byte(int offset) { return ((unsigned char*)g_brain)[offset]; }
static void Log(char c) { g_log[g_n++] = c; g_log[g_n] = 0; }
CBrainOutput& CBrainOutput::operator=(const CBrainOutput& other) { Log('='); g_to = this; g_from = &other; memcpy(words, other.words, sizeof words); return *this; }
void CAIStateGroupBase::Terminate() { Log('T'); g_who = this; ((unsigned char*)this)[0x10] = 1; }
void CAIStateGroupBase::CleanupMain() { Log(Byte(0x8c) ? '!' : 'C'); g_who = this; if (g_gives) Byte(0x8c) = 1; }      // '!': the old output was still marked valid
struct Table { virtual void s0() { Log('0'); } virtual void Update() { Log('U'); if (--g_left == 0) Byte(0x8d) = 0; } virtual void s2() { Log('2'); } };
class CAIBrain { public: bool ForceReset(CBrainOutput& output); };
static void Init(bool active, bool terminated, int updates, bool gives)
{
    static Table table; memset(g_brain, 0, sizeof g_brain); memset(g_group, 0, sizeof g_group); g_brain[0] = *(unsigned long*)&table;
    for (int i = 0; i < 18; ++i) g_brain[17 + i] = 1000 + i;
    g_brain[14] = active ? (unsigned long)g_group : 0; g_brain[15] = 77; g_brain[16] = (unsigned long)g_next; ((unsigned char*)g_group)[0x10] = terminated;
    Byte(0x8c) = 1; Byte(0x8d) = updates != 0; g_left = updates; g_gives = gives; g_n = 0; g_log[0] = 0; g_who = 0;
}
#define CHECK(x) if (!(x)) { printf("0088ba40_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CAIBrain* brain = (CAIBrain*)g_brain; CBrainOutput out; int i;
    CHECK(sizeof(CBrainOutput) == 0x48)
    memset(&out, 0, sizeof out); Init(true, false, 3, true);
    CHECK(brain->ForceReset(out) && !strcmp(g_log, "TUUUC=") && g_who == (CAIStateGroupBase*)g_group && g_to == &out && g_from == g_brain + 17)
    for (i = 0; i < 18; ++i) CHECK(out.words[i] == 1000u + i)
    CHECK(g_brain[14] == 0 && g_brain[15] == 77 && g_brain[16] == 0 && Byte(0x8c) == 1 && Byte(0x8d) == 0)
    memset(&out, 0, sizeof out); Init(true, true, 0, false);                       // already ended, no output from the clean-up
    CHECK(!brain->ForceReset(out) && !strcmp(g_log, "C") && out.words[0] == 0 && g_brain[14] == 0 && g_brain[15] == 77 && g_brain[16] == 0 && Byte(0x8c) == 0)
    Init(true, true, 1, true); CHECK(brain->ForceReset(out) && !strcmp(g_log, "UC="))
    Init(false, false, 2, true);                                                   // no active group: only the waiting one is dropped
    CHECK(!brain->ForceReset(out) && g_n == 0 && g_left == 2 && g_brain[14] == 0 && g_brain[16] == 0 && Byte(0x8c) == 1 && Byte(0x8d) == 1)
    printf("0088ba40_TEST PASS\n");
    return 0;
}
