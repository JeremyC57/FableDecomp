// Behaviour test for CancelUndoStat (0x0056E974): both dialog parts leave the manager's concurrent exclusive observers, the pointer is observed
// again and watches mouse movement (25), and each yes / no button found is released.
#include <cstdio>
#include <cstring>
struct Comp { const char* yes; const char* no; int events; long last; Comp* yb; Comp* nb;
    void ObserveEvent(long e) { events++; last = e; }
    Comp* FindChild(const char* n) { return !std::strcmp(n, "PC_YESNO_GAME_YESBUTTON") ? yb : !std::strcmp(n, "PC_YESNO_GAME_NOBUTTON") ? nb : 0; } };
struct Manager { int removed, added; Comp* lastRemoved;
    void RemoveConcurrentExclusiveObserver(Comp* c) { removed++; lastRemoved = c; } void AddObserver(Comp*) { added++; } };
static Manager g_manager; static Comp* g_dialog; static Comp* g_pointer;
static void CancelUndoStat()
{
    g_manager.RemoveConcurrentExclusiveObserver(g_dialog);
    g_manager.RemoveConcurrentExclusiveObserver(g_pointer);
    g_manager.AddObserver(g_pointer);
    g_pointer->ObserveEvent(25);
    Comp* y = g_dialog->FindChild("PC_YESNO_GAME_YESBUTTON"); if (y) g_manager.RemoveConcurrentExclusiveObserver(y);
    Comp* n = g_dialog->FindChild("PC_YESNO_GAME_NOBUTTON"); if (n) g_manager.RemoveConcurrentExclusiveObserver(n);
}
int main()
{
    Comp yes = { 0 }, ptr = { 0 }, dlg = { 0 }; dlg.yb = &yes; dlg.nb = 0;
    g_dialog = &dlg; g_pointer = &ptr;
    CancelUndoStat();
    bool ok = g_manager.removed == 3 && g_manager.added == 1 && ptr.events == 1 && ptr.last == 25 && g_manager.lastRemoved == &yes;
    std::printf(ok ? "0056e974_TEST PASS\n" : "0056e974_TEST FAIL\n");
    return ok ? 0 : 1;
}