// Test for 0x007874C0 CTCSkeletalMorph::`scalar deleting destructor': includes the row's unit, so it exercises the landed text.
// The counted skeletal-morph pointer (+0x1c) is released first (its last owner runs DeleteFunc), then the morph array (+0x10), then
// the CTCBase base; the object is freed only for flag bit 0.
#include <stdio.h>
#include "../src/compiled/00/78/CTCSkeletalMorph_scalardeletingdestructor_007874c0.cpp"
static int g_order[8]; static int g_n = 0;
// The unit declares ~CCountedPointer only (retail calls its row 0x005BA4F1 out of line): the fixture is that row's text, { ReleaseData(); }.
template<class T> CCountedPointer<T>::~CCountedPointer() { ReleaseData(); }
CTCBase::CTCBase(CThing&) : ParentThing(0), ToBeRemoved(false), IsInGlobalUpdateTCs(false) { }
CTCBase::~CTCBase() { g_order[g_n++] = 1; }
void CTCBase::v00() { }
CSkeletalMorphArray::CSkeletalMorphArray() : m_pData(0), m_size(0), m_capacity(0) { }
CSkeletalMorphArray::~CSkeletalMorphArray() { g_order[g_n++] = 2; }
class C3DSkeletalMorph { public: int Tag; };
static void FABLE_FASTCALL CountDelete(void*) { g_order[g_n++] = 3; }
int main()
{
    static char owner[4];
    C3DSkeletalMorph morph;
    CTCSkeletalMorph* tc = Create_CTCSkeletalMorph(*(CThing*)owner);
    tc->PSkeletalMorph.Data = &morph;
    tc->PSkeletalMorph.Info = new CCPPointerInfo(1, CountDelete, &morph);
    CTCBase* base = tc;
    delete base;                                          // ??_G with bit 0: release, array, base, free
    int ok = g_n == 3 && g_order[0] == 3 && g_order[1] == 2 && g_order[2] == 1;
    g_n = 0;
    { CTCSkeletalMorph local(*(CThing*)owner); }         // no count block: only the array and the base
    ok = ok && g_n == 2 && g_order[0] == 2 && g_order[1] == 1;
    puts(ok ? "007874c0_TEST PASS" : "007874c0_TEST FAIL");
    return ok ? 0 : 1;
}
