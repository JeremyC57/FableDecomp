// Behaviour test for NUISystem::CMenuEntry::GoBackwards (0x0053DDD0): inside a list that is not part of a list tree the entry cancels
// key redefinition, runs its on-back actions and records only its own input time; otherwise, with more than one stacked list, it plays
// the back sound, sends the top list to state 0 (PC style) or 6, pops it, sends the next to state 3, withdraws its UI / thing action
// parameters and stops being observed; then it runs the on-back actions and records its own and the global input time.
#include <cstdio>
#include <list>

struct Log { int cancels, sounds, onBack, uiRemoved, thingRemoved, observerRemoved; };
struct StackedList { unsigned long state; };
struct Entry {
    bool inList, partOfListTree, pcStyle; float time, lastInputTime; int nUI, nThing;
};
static double GNow = 5.0;
static double GLastInputTime = 0.0;
static std::list<StackedList*> GPreviousSelected;

static void GoBackwards(Entry& e, Log& log)
{
    if (e.inList) {
        ++log.cancels;
        if (!e.partOfListTree) { ++log.onBack; e.lastInputTime = e.time; return; }
    }
    if (GPreviousSelected.size() > 1) {
        ++log.sounds;
        GPreviousSelected.front()->state = e.pcStyle ? 0 : 6;
        GPreviousSelected.pop_front();
        GPreviousSelected.front()->state = 3;
        log.uiRemoved += e.nUI; log.thingRemoved += e.nThing; ++log.observerRemoved;
    }
    ++log.onBack;
    e.lastInputTime = e.time;
    GLastInputTime = GNow;
}

int main()
{
    int fails = 0;
    {   // list, not part of a list tree: early out, global time untouched
        Entry e = { true, false, false, 3.0f, 0.0f, 2, 1 }; Log log = { 0 };
        GoBackwards(e, log);
        if (log.cancels != 1 || log.onBack != 1 || log.sounds != 0 || e.lastInputTime != 3.0f || GLastInputTime != 0.0) ++fails;
    }
    StackedList a = { 9 }, b = { 9 };
    GPreviousSelected.push_back(&a); GPreviousSelected.push_back(&b);
    {   // two stacked lists, console style: top to 6, next to 3, parameters withdrawn
        Entry e = { false, false, false, 4.0f, 0.0f, 2, 3 }; Log log = { 0 };
        GoBackwards(e, log);
        if (a.state != 6 || b.state != 3 || GPreviousSelected.size() != 1 || log.sounds != 1 || log.uiRemoved != 2 ||
            log.thingRemoved != 3 || log.observerRemoved != 1 || log.onBack != 1 || e.lastInputTime != 4.0f || GLastInputTime != 5.0)
            ++fails;
    }
    {   // one stacked list left (and in a list-tree list): nothing popped, still runs the on-back actions and both times
        GNow = 7.0; Entry e = { true, true, true, 6.0f, 0.0f, 1, 1 }; Log log = { 0 };
        GoBackwards(e, log);
        if (log.cancels != 1 || log.sounds != 0 || GPreviousSelected.size() != 1 || log.onBack != 1 || GLastInputTime != 7.0) ++fails;
    }
    StackedList c = { 9 };
    GPreviousSelected.push_front(&c);
    {   // PC style: top to 0
        Entry e = { false, false, true, 1.0f, 0.0f, 0, 0 }; Log log = { 0 };
        GoBackwards(e, log);
        if (c.state != 0 || b.state != 3 || log.uiRemoved != 0) ++fails;
    }
    if (fails == 0) std::printf("0053ddd0_TEST PASS\n");
    else std::printf("0053ddd0_TEST FAIL %d\n", fails);
    return fails;
}
