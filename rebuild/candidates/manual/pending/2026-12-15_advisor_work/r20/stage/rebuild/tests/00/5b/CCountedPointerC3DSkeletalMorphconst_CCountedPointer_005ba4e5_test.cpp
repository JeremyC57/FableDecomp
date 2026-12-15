// Test for 0x005BA4E5 CCountedPointer<const C3DSkeletalMorph>::~CCountedPointer: includes the row's unit, so it exercises the landed text
// (the destructor forwards to ReleaseData: the last owner's destruction runs DeleteFunc and frees the block).
#include <stdio.h>
#include "../src/compiled/00/5b/CCountedPointerC3DSkeletalMorphconst_CCountedPointer_005ba4e5.cpp"
class C3DSkeletalMorph { public: int Tag; };
static int ndel;
static void* lastdel;
static void FABLE_FASTCALL CountDelete(void* p) { ++ndel; lastdel = p; }
int main()
{
    C3DSkeletalMorph m; m.Tag = 3;
    CCountedPointer<const C3DSkeletalMorph>* a = new CCountedPointer<const C3DSkeletalMorph>;
    CCountedPointer<const C3DSkeletalMorph>* b = new CCountedPointer<const C3DSkeletalMorph>;
    CCPPointerInfo* info = new CCPPointerInfo(2, CountDelete, &m);
    a->Data = &m; a->Info = info; b->Data = &m; b->Info = info;
    delete a;                                            // 2 -> 1
    int ok = ndel == 0 && info->RefCount == 1;
    delete b;                                            // 1 -> 0: DeleteFunc(Data)
    ok = ok && ndel == 1 && lastdel == &m;
    { CCountedPointer<const C3DSkeletalMorph> empty; }                      // empty pointer: nothing to release
    ok = ok && ndel == 1;
    puts(ok ? "005ba4e5_TEST PASS" : "005ba4e5_TEST FAIL");
    return ok ? 0 : 1;
}
