// Behaviour model of CIVCountedPointer<N3DPrimitive::CAnimatedBlock::CDeviceIndependent>::Reset(N3DPrimitive::CAnimatedBlock::CDeviceIndependent*) (row 0x00A94F70, ?Reset@?$CIVCountedPointer@VCDeviceIndependent@CAnimatedBlock@N3DPrimitive@@@@QAEXPAVCDeviceIndependent@CAnimatedBlock@N3DPrimitive@@@Z): the counted pointer releases the held pointee (one counted reference down, Delete through vtable slot 1 on the last one) and
// then stores the new pointer without an AddRef (the adopting form). Self-contained model of the shape (the row object is an
// explicit instantiation of engine/CIVCountedPointer.h; its leaf bytes are graded against retail).
#include <cstdio>
static int g_deletes = 0;
static const void* g_deleted = 0;
struct PointeeModel {                      // the pointee layout the row relies on: vptr, then IVRefCount at +4; slot 1 = Delete
    virtual ~PointeeModel() { }
    virtual void Delete() const { ++g_deletes; g_deleted = this; }
    unsigned long IVRefCount;
};
struct CountedPointerModel {               // CIVCountedPointer<T>: one pointee pointer at +0
    PointeeModel* Object;
    void Release() { PointeeModel* o = Object; if (o) { if (--o->IVRefCount == 0) o->Delete(); Object = 0; } }
    void Reset(PointeeModel* object) { Release(); Object = object; }   // adopts: no AddRef
};
int main()
{
    PointeeModel last, fresh, other;
    last.IVRefCount = 1; fresh.IVRefCount = 1; other.IVRefCount = 3;
    CountedPointerModel p;
    p.Object = &last;
    p.Reset(&fresh);
    if (p.Object != &fresh || fresh.IVRefCount != 1 || last.IVRefCount != 0 || g_deletes != 1 || g_deleted != &last) return 1;
    CountedPointerModel q;
    q.Object = &other;
    q.Reset(0);
    if (q.Object != 0 || other.IVRefCount != 2 || g_deletes != 1) return 2;
    CountedPointerModel e;
    e.Object = 0;
    e.Reset(&other);
    if (e.Object != &other || other.IVRefCount != 2 || g_deletes != 1) return 3;
    std::printf("PASS_00a94f70\n");
    return 0;
}
