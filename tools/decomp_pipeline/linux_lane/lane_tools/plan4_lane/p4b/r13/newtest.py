import re,sys
NEW = """    test = '''// Behaviour model of %(what)s (row 0x%(A)s, %(leaf)s): the def handle's inline Release drops one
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
    std::printf("%(tag)s\\\\n");
    return 0;
}
''' % dict(A=a.upper(), leaf=leaf, what=what, tag=tag)
"""
for fn, ind in (('gen13.py','        '),('gen13b.py','    ')):
    g=open(fn).read(); s=g.index(ind+"test = '''"); e=g.index(ind+"open(tp, 'w'")
    body=''.join((ind[4:]+l if l.strip() and l.startswith('    test') or l.startswith("''' %") else l) for l in NEW.splitlines(True))
    # re-indent: NEW is written for 4-space indent
    if ind=='        ': body=''.join(('    '+l if (l.startswith('    test') or l.startswith("''' %")) else l) for l in NEW.splitlines(True))
    else: body=NEW
    g=g[:s]+body+g[e:]; open(fn,'w').write(g)
