// Behaviour model of inline CDefPointer<const CSpecialAbilitiesDrainLifeDataDef>::~CDefPointer() (Release() forced inline, the header's FABLE_DEFPTR_INLINE) (row 0x007C39C0, ??1?$CDefPointer@$$CBVCSpecialAbilitiesDrainLifeDataDef@@@@QAE@XZ): the def handle's inline Release drops one
// counted reference, the pointee deletes itself (vtable slot 1) on the last one, and the handle is left empty. Self-contained model of
// the shape (the row object is an explicit instantiation of engine/CDefPointer.h; its leaf bytes are graded against retail).
#include <cstdio>
static int g_deletes = 0;
static const void* g_deleted = 0;
struct PointeeModel {                      // the pointee layout the row relies on: vptr, then IVRefCount at +4; slot 1 = Delete
    virtual ~PointeeModel() { }
    virtual void Delete() const { ++g_deletes; g_deleted = this; }
    unsigned long IVRefCount;
};
struct DefHandleModel {                    // CDefPointer<T>: one pointee pointer at +0
    PointeeModel* Object;
    void Release() { PointeeModel* o = Object; if (o) { if (--o->IVRefCount == 0) o->Delete(); Object = 0; } }
};
static int Run(PointeeModel& obj, unsigned long count)
{
    obj.IVRefCount = count;
    DefHandleModel p;
    p.Object = &obj;
    p.Release();
    return p.Object == 0 ? 1 : 0;
}
int main()
{
    PointeeModel last, shared;
    if (!Run(last, 1) || last.IVRefCount != 0 || g_deletes != 1 || g_deleted != &last) return 1;
    if (!Run(shared, 2) || shared.IVRefCount != 1 || g_deletes != 1) return 2;
    DefHandleModel empty;
    empty.Object = 0;
    empty.Release();
    if (g_deletes != 1) return 3;
    std::printf("AUTO_TINY_007c39c0_TEST PASS\n");
    return 0;
}
