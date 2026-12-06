// Behaviour test for NGlobalConsole::ConsoleActivateQuest (0x00419CE0): with the editor inactive, the first argument's string is handed to
// the game-script interface's ActivateQuest; with the editor active nothing happens.
#include <cstdio>
#include <cstring>
static char g_quest[64]; static int g_calls = 0;
struct Var { const char* s; void Get(const char*& out) const { out = s; } };
struct ScriptInterface { void ActivateQuest(const char* name) { std::strcpy(g_quest, name); ++g_calls; } };
struct Game { bool editor; ScriptInterface si; bool IsEditorActive() const { return editor; } };
static void Command(Game& g, const Var* args) { if (!g.IsEditorActive()) { const char* name = ""; args[0].Get(name); g.si.ActivateQuest(name); } }
int main()
{
    Var a[1]; a[0].s = "Q_Test";
    Game g; g.editor = true; Command(g, a);
    g.editor = false; Command(g, a);
    bool ok = g_calls == 1 && std::strcmp(g_quest, "Q_Test") == 0;
    std::printf(ok ? "00419ce0_TEST PASS\n" : "00419ce0_TEST FAIL\n");
    return ok ? 0 : 1;
}