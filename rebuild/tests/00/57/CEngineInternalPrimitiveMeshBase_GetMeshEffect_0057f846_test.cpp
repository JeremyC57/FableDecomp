// Behaviour model of CDefPointer<const CSpecialAbilitiesDrunkennessDef>::SetDynamicCast<const CDefClassBase>(const CDefPointer<const CDefClassBase>&) (row 0x0057F846, ??$SetDynamicCast@$$CBVCDefClassBase@@@?$CDefPointer@$$CBVCSpecialAbilitiesDrunkennessDef@@@@QAEXABV?$CDefPointer@$$CBVCDefClassBase@@@@@Z):
// when the source handle holds a different def, the held def is released (one counted reference down, Delete through vtable slot 1 on
// the last one, the handle emptied), then the source's def is stored and counted up; the same def is left alone.
// Self-contained model of the shape (the row object is an explicit instantiation of engine/CDefPointer.h; its leaf bytes are graded
// against retail).
#include <cstdio>
static int g_deletes = 0;
static const void* g_deleted = 0;
struct PointeeModel {                      // the CDefPointeeBase layout the row relies on: vptr, then IVRefCount at +4; slot 1 = Delete
    virtual ~PointeeModel() { }
    virtual void Delete() const { ++g_deletes; g_deleted = this; }
    unsigned long IVRefCount;
};
struct DefPointerModel {                   // CDefPointer<const T>: one CDefPointeeBase* at +0
    PointeeModel* Object;
    void Release() { PointeeModel* o = Object; if (o) { if (--o->IVRefCount == 0) o->Delete(); Object = 0; } }
    void SetDynamicCast(const DefPointerModel& other)
    {
        if (Object != other.Object) { Release(); Object = other.Object; if (Object) ++Object->IVRefCount; }
    }
};
int main()
{
    PointeeModel last, fresh, other;
    last.IVRefCount = 1; fresh.IVRefCount = 1; other.IVRefCount = 3;
    DefPointerModel p, src;
    p.Object = &last; src.Object = &fresh;
    p.SetDynamicCast(src);
    if (p.Object != &fresh || fresh.IVRefCount != 2 || last.IVRefCount != 0 || g_deletes != 1 || g_deleted != &last) return 1;
    p.SetDynamicCast(src);
    if (p.Object != &fresh || fresh.IVRefCount != 2 || g_deletes != 1) return 2;
    DefPointerModel q, none;
    q.Object = &other; none.Object = 0;
    q.SetDynamicCast(none);
    if (q.Object != 0 || other.IVRefCount != 2 || g_deletes != 1) return 3;
    DefPointerModel e;
    e.Object = 0; src.Object = &other;
    e.SetDynamicCast(src);
    if (e.Object != &other || other.IVRefCount != 3 || g_deletes != 1) return 4;
    std::printf("AUTO_TINY_0057f846_TEST PASS\n");
    return 0;
}
