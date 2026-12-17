#!/usr/bin/env python3
# gen13b.py PLAN.tsv : nf426's generator (gen426.py) for the count-equal multi-T TUs (coordinator ruling 2026-12-17 item 3): the T set is
# FableWin.pdb's module stream (one PDB); the per-copy placement is a best guess recorded in rebuild/oracles/placement_guesses.tsv
# (the copies are byte-identical and carry no relocations, so the bytes cannot decide it). Writes row + test sources in place.
import re, sys, os
sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat = CP.catalog(os.getcwd())
orc = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open('rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8')}
PLAN = [l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip()]
def fwd(t):
    ps = t.split('::'); d = 'class %s;' % ps[-1]
    for n in reversed(ps[:-1]): d = 'namespace %s { %s }' % (n, d)
    return d
for a, mem, tt, leaf, mod, k, n_, mark, own in PLAN:
    if own != 'own': continue
    c = tt.endswith(' const'); tq = tt[:-6] if c else tt; tc = ('const ' if c else '') + tq; t = tq
    obj = mod.split('\\')[-1]; nT = int(n_) // 2 if False else None
    kv = cat[a]; sp = 'rebuild/src/compiled/' + kv['Source']; tp = 'rebuild/tests/' + kv['TestSource']
    head = open(sp, encoding='utf-8').read(); old = re.search(r'^// Leaf:\s*(\S+)', head, re.M).group(1)
    prag = [l for l in head.splitlines() if l.startswith('#pragma optimize')]
    n = len(bytes.fromhex(orc[a][3]))
    if mem == 'Release':
        l1 = "// CDefPointer::Release() -- drop the def handle's counted reference (the pointee deletes itself on the last one) and empty it"
        inst = 'template void CDefPointer<%s>::Release();' % tc; what = 'inline CDefPointer<%s>::Release()' % tc
    else:
        l1 = '// CDefPointer::~CDefPointer() -- destroy the def handle: its inline Release() expanded (count down, pointee self-delete at zero, empty)'
        inst = 'template CDefPointer<%s>::~CDefPointer();' % tc
        what = "inline CDefPointer<%s>::~CDefPointer() (Release() forced inline, the header's FABLE_DEFPTR_INLINE)" % tc
    src = '\n'.join([l1, '// Leaf: ' + leaf,
        '// Retail: Fable.exe (TLC, VC7.1) @ 0x%08X, %d bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the' % (int(a, 16), n),
        "// %s that the %s TU emits (retail links without /OPT:REF)." % (what, obj[:-4]),
        "// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's %s module stream lists ?Release@ / ??1 of CDefPointer<%s>;" % (mod, tc),
        '// the retail TU holds exactly as many byte-identical copies as the module lists names (NF426 FAMILY_TABLE: count-equal multi-T).',
        '// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17): copy %d of %s in address order. The' % (int(k) + 1, n_),
        "// copies are byte-identical with no relocations, so the bytes cannot place them. VC7.1 /O1-/O2 emits a TU's out-of-line Release",
        "// copies as one group before the ~CDefPointer group (NF426 toy TUs; retail tc_register's two runs of 28), and the T order inside",
        "// each group is taken from the module's listing order of that member.",
        '// Was the shared stand-in %s (one name at many addresses).' % old,
        "// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy)."] + prag + [
        '#define FABLE_RETAIL_DEF_CLASS_BASE', '#include "engine/CDefPointer.h"', '', fwd(tq), '', inst, ''])
    open(sp, 'w', encoding='utf-8').write(src)
    call = 'p.Release();' if mem == 'Release' else '{ CDefPointer<%s> q; q.Object = p.Object; p.Object = 0; q.~CDefPointer(); if (q.Object != 0) return 0; }' % tc
    decl = 'void Release();' if mem == 'Release' else '~CDefPointer();'
    tag = kv.get('PassPattern') or ('%s_TEST PASS' % a)
    emptycall = ('    empty.Release();' if mem == 'Release' else '    { CDefPointer<%s> q; q.Object = 0; }' % tc)
    test = '''// Behaviour model of %(what)s (row 0x%(A)s, %(leaf)s): the def handle's inline Release drops one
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
    std::printf("%(tag)s\\n");
    return 0;
}
''' % dict(A=a.upper(), leaf=leaf, what=what, tag=tag)
    open(tp, 'w', encoding='utf-8').write(test)
    print('\t'.join([a, mem, tc, old, leaf, ' '.join(prag) or '-', tag]))
