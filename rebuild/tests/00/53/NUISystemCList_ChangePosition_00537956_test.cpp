// Behaviour test for 0x00537956 (NUISystem::CList::ChangePosition): limit the target by CanMove when the def uses a view area, then
// the base move and the three refreshes (ComputeChildrenVisibility, ComputeScrollBarZoom, ComputeScrollBarPosition).
#include <cstdio>
struct V { float x, y; };
struct Def { long IVRefCount; bool UseViewArea; int deleted; };
struct List {
    Def* def; V moved; float time; bool immediate; int refresh[3]; int n;
    Def* LoadAndReturnDef() { ++def->IVRefCount; return def; }
    void Release(Def* d) { if (--d->IVRefCount == 0) ++d->deleted; }
    V CanMove(const V& p) { V r = { p.x * 2, p.y * 2 }; return r; }
    void ComponentChangePosition(const V& p, float t, bool i) { moved = p; time = t; immediate = i; }
    void ChangePosition(const V& position, float t, bool i)
    {
        V target = position;
        Def* d = LoadAndReturnDef(); bool use_view_area = d->UseViewArea; Release(d);
        if (use_view_area) target = CanMove(position);
        ComponentChangePosition(target, t, i);
        refresh[n++] = 185; refresh[n++] = 187; refresh[n++] = 186;
    }
};
int main()
{
    Def d = { 1, false, 0 };
    List l; l.def = &d; l.n = 0;
    V p = { 3, 4 };
    l.ChangePosition(p, 0.5f, true);
    int ok = l.moved.x == 3 && l.moved.y == 4 && l.time == 0.5f && l.immediate && d.IVRefCount == 1 && d.deleted == 0 && l.refresh[1] == 187;
    d.UseViewArea = true; l.n = 0; l.ChangePosition(p, 1.0f, false);
    ok &= l.moved.x == 6 && l.moved.y == 8 && !l.immediate;
    if (!ok) { std::printf("00537956_TEST FAIL\n"); return 1; }
    std::printf("00537956_TEST PASS\n");
    return 0;
}
