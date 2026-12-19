// Behaviour test for CQ_NewOakValeIntroScript::WatchBarrels (0x00DBE890), one frame of the counting loop at a time: the first broken
// barrel is a bad deed, the second-to-last puts a gold coin into a remaining barrel, and of the others only the last three before it
// (count > numBarrels - 4) spawn a beetle; the loop ends when the attack is over.
#include <cstdio>

struct Watch {
    long numBarrels, broken, badDeeds, gold, beetles; bool brokenFlag, attackOver;
    Watch(long n) : numBarrels(n), broken(0), badDeeds(0), gold(0), beetles(0), brokenFlag(false), attackOver(false) { }
    bool Frame()
    {
        if (attackOver) return false;
        if (brokenFlag) {
            ++broken; brokenFlag = false;
            if (broken == 1) ++badDeeds;
            else if (broken == numBarrels - 1) ++gold;
            else if (broken > numBarrels - 4) ++beetles;
        }
        return true;
    }
};

int main()
{
    bool ok = true;
    Watch w(8);
    ok = ok && w.Frame() && w.broken == 0;                                   // nothing broken: nothing counted
    for (int i = 1; i <= 8; ++i) { w.brokenFlag = true; ok = ok && w.Frame() && w.broken == i && !w.brokenFlag; }
    ok = ok && w.badDeeds == 1 && w.gold == 1 && w.beetles == 3;             // 1 bad deed; 7 gold; 5, 6 and 8 beetles; 2..4 nothing
    Watch x(8); x.brokenFlag = true; x.Frame(); ok = ok && x.badDeeds == 1 && x.gold == 0 && x.beetles == 0;
    for (int i = 2; i <= 4; ++i) { x.brokenFlag = true; x.Frame(); } ok = ok && x.beetles == 0 && x.gold == 0;
    x.brokenFlag = true; x.Frame(); ok = ok && x.beetles == 1;
    x.attackOver = true; x.brokenFlag = true; ok = ok && !x.Frame() && x.broken == 5 && x.brokenFlag;   // attack over: the loop ends first
    Watch y(2); y.brokenFlag = true; y.Frame(); ok = ok && y.badDeeds == 1 && y.gold == 0;               // with two barrels the first is only the bad deed
    y.brokenFlag = true; y.Frame(); ok = ok && y.gold == 0 && y.beetles == 1;
    std::printf(ok ? "00dbe890_TEST PASS\n" : "00dbe890_TEST FAIL\n");
    return ok ? 0 : 1;
}
