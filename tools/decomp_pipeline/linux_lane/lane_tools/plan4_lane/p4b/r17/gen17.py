#!/usr/bin/env python3
# gen17.py PLAN.tsv : P4B_R17A generator: the 47-byte size-mode CDefPointer<const T>::SetDynamicCast<const CDefClassBase> unreferenced COMDAT
# copies become explicit instantiations of engine/CDefPointer.h (FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD) under their FableWin.pdb names.
import re, sys, os
sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat = CP.catalog(os.getcwd())
BASE = ['FABLE_RETAIL_DEF_CLASS_BASE', 'FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD']
def sym(t): return '??$SetDynamicCast@$$CBVCDefClassBase@@@?$CDefPointer@$$CBV%s@@@@QAEXABV?$CDefPointer@$$CBVCDefClassBase@@@@@Z' % t
for l in open(sys.argv[1]):
    a, t, mod, pl, kind = l.rstrip('\n').split('\t')
    kv = cat[a]; sp = 'rebuild/src/compiled/' + kv['Source']; tp = 'rebuild/tests/' + kv['TestSource']
    head = open(sp, encoding='utf-8').read(); old = re.search(r'^// Leaf:\s*(\S+)', head, re.M).group(1)
    prag = head.splitlines()[0]; assert prag.startswith('#pragma optimize("s"'), a
    s = sym(t); what = 'CDefPointer<const %s>::SetDynamicCast<const CDefClassBase>(const CDefPointer<const CDefClassBase>&)' % t
    if kind == 'single':
        place = ['// Placement: the module lists one SetDynamicCast name and the retail TU holds exactly one such copy (count-equal).']
    else:
        k, N = pl.split('/')
        place = ['// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17 item 2): copy %s of %s in address' % (k, N),
                 "// order, T order taken from the module's listing order of this member. The copies are byte-identical with no relocations, so",
                 '// the bytes cannot place them.']
    src = '\n'.join([prag,
        '// CDefPointer::SetDynamicCast<U> (release build) -- take the other handle\'s def: if it differs, release the held def (count down,',
        '// self-delete at zero, empty), re-read the source, store it and AddRef it',
        '// Leaf: ' + s,
        '// Retail: Fable.exe (TLC, VC7.1) @ 0x%08X, 47 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the' % int(a, 16),
        '// inline %s' % what,
        '// that the %s TU emits in size mode (retail links without /OPT:REF).' % mod,
        "// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's debug\\%s.obj module stream lists %s." % (mod, s)] + place + [
        '// Was the shared stand-in %s (one name at many addresses).' % old,
        "// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy); the release-build",
        '// body re-reads the source after the Release call (engine/CDefPointer.h FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD, GOTCHAS).'] +
        ['#define ' + d for d in BASE] + ['#include "engine/CDefPointer.h"', '', 'class CDefClassBase;', 'class %s;' % t, '',
        'template void CDefPointer<const %s>::SetDynamicCast<const CDefClassBase>(const CDefPointer<const CDefClassBase>&);' % t, ''])
    open(sp, 'w', encoding='utf-8').write(src)
    tag = kv.get('PassPattern') or ('%s_TEST PASS' % a)
    test = '''// Behaviour model of %(what)s (row 0x%(A)s, %(leaf)s):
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
    std::printf("%(tag)s\\n");
    return 0;
}
''' % dict(A=a.upper(), leaf=s, what=what, tag=tag)
    open(tp, 'w', encoding='utf-8').write(test)
    print('\t'.join([a, t, old, s, tag]))
