// Behaviour test for 0x00F09830: model plus the body verbatim from the row, callees stubbed.
// Checks the immediate-terminate exit, a kill before the contact intro (ContactDead), a kill after it
// (BanditContactKilledBeforeQuestEnd), that the watch keeps running after a kill, that termination inside the kill block
// sets no flag, and that the by-value contact is released on every exit; MsgIsKilledBy gets the empty killer name.
#include "fable_compiler.h"
#include <stdio.h>
#include <string.h>
#ifndef _MSC_VER
#define _snprintf snprintf
#endif
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
static int g_live = 0, g_iatt = 0, g_termAt = 1 << 30, g_termFrame = 1 << 30, g_frames = 0, g_killAt = -1;
static bool g_badName = false;
static bool Term() { ++g_iatt; return g_iatt >= g_termAt || g_frames >= g_termFrame; }
class CCharString { public:
    const char* Text;
    CCharString(const char* text, long length = -1) : Text(text) { (void)length; }
    ~CCharString() { }
};
class CScriptThing { public:
    int Id;
    explicit CScriptThing(int id) : Id(id) { ++g_live; }
    CScriptThing(const CScriptThing& o) : Id(o.Id) { ++g_live; }
    ~CScriptThing() { --g_live; }
    bool MsgIsKilledBy(const CCharString& k) const { if (strcmp(k.Text, "") != 0 || Id != 7) g_badName = true; return g_frames == g_killAt; }
};
class CGameScriptInterfaceBase { public:
    void NewScriptFrame() const { ++g_frames; }
};
namespace NScript {
struct CQ_AmbushTradersScript {
    CGameScriptInterfaceBase& Game;
    bool ContactDead, BanditContactIntroComplete, BanditContactKilledBeforeQuestEnd;
    explicit CQ_AmbushTradersScript(CGameScriptInterfaceBase& g) : Game(g) {}
    bool IsActiveThreadTerminating() { return Term(); }
    void WatchForContactDeath(CScriptThing contact);
};
}
void NScript::CQ_AmbushTradersScript::WatchForContactDeath(CScriptThing contact)
{
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        if (contact.MsgIsKilledBy("")) {
            if (IsActiveThreadTerminating())
                return;
            if (!BanditContactIntroComplete) {
                if (IsActiveThreadTerminating())
                    return;
                ContactDead = true;
            } else {
                if (IsActiveThreadTerminating())
                    return;
                BanditContactKilledBeforeQuestEnd = true;
            }
        }
        Game.NewScriptFrame();
    }
}
static CGameScriptInterfaceBase g_game;
static void Run(NScript::CQ_AmbushTradersScript& s, bool intro, int killAt, int termAt, int termFrame)
{
    g_live = 0; g_iatt = 0; g_frames = 0; g_badName = false;
    g_killAt = killAt; g_termAt = termAt; g_termFrame = termFrame;
    s.ContactDead = false; s.BanditContactKilledBeforeQuestEnd = false; s.BanditContactIntroComplete = intro;
    s.WatchForContactDeath(CScriptThing(7));
}
int main()
{
    NScript::CQ_AmbushTradersScript s(g_game);
    Run(s, false, -1, 1, 1 << 30);   CHECK(g_frames == 0 && g_live == 0 && !s.ContactDead && !s.BanditContactKilledBeforeQuestEnd);
    Run(s, false, 2, 1 << 30, 6);    CHECK(s.ContactDead && !s.BanditContactKilledBeforeQuestEnd && g_frames == 6 && g_live == 0 && !g_badName);
    Run(s, true, 3, 1 << 30, 5);     CHECK(!s.ContactDead && s.BanditContactKilledBeforeQuestEnd && g_frames == 5 && g_live == 0);
    Run(s, false, 1 << 30, 1 << 30, 4); CHECK(!s.ContactDead && !s.BanditContactKilledBeforeQuestEnd && g_frames == 4 && g_live == 0);
    Run(s, false, 0, 2, 1 << 30);    CHECK(!s.ContactDead && g_frames == 0 && g_live == 0);   // terminates in the kill block
    Run(s, true, 0, 3, 1 << 30);     CHECK(!s.BanditContactKilledBeforeQuestEnd && g_frames == 0 && g_live == 0); // in the flag block
    char line[64];
    _snprintf(line, sizeof(line), "00f09830_TEST %s", g_fail ? "FAIL" : "PASS");
    puts(line);
    return g_fail ? 1 : 0;
}
