// Test for 0x005BA0CC CCountedPointer<const C3DSkeletalMorph>::ReleaseData: includes the row's unit, so it exercises the landed text.
#include <stdio.h>
#include "../src/compiled/00/5b/CCountedPointerC3DSkeletalMorphconst_ReleaseData_005ba0cc.cpp"
class C3DSkeletalMorph { public: int Tag; };
static int ndel;
static void* lastdel;
static void FABLE_FASTCALL CountDelete(void* p) { ++ndel; lastdel = p; }
int main()
{
    C3DSkeletalMorph m; m.Tag = 7;
    CCountedPointer<const C3DSkeletalMorph> a, b, c;
    CCPPointerInfo* info = new CCPPointerInfo(2, CountDelete, &m);
    a.Data = &m; a.Info = info; b.Data = &m; b.Info = info;
    a.ReleaseData();                                     // 2 -> 1: nothing deleted, a cleared
    int ok = ndel == 0 && info->RefCount == 1 && a.Data == 0 && a.Info == 0;
    b.ReleaseData();                                     // 1 -> 0: DeleteFunc(Data) runs, the block is freed, b cleared
    ok = ok && ndel == 1 && lastdel == &m && b.Data == 0 && b.Info == 0;
    c.Data = &m;                                         // no count block: Data is cleared, nothing deleted
    c.ReleaseData();
    ok = ok && ndel == 1 && c.Data == 0 && c.Info == 0;
    a.ReleaseData();                                     // already empty: unchanged
    ok = ok && ndel == 1 && a.Data == 0 && a.Info == 0;
    puts(ok ? "005ba0cc_TEST PASS" : "005ba0cc_TEST FAIL");
    return ok ? 0 : 1;
}
