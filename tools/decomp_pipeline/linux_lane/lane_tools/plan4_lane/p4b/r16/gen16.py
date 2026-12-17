#!/usr/bin/env python3
# gen16.py PLAN.tsv : P4B_R16A generator (gen15 pattern): CDefPointer<const T>::Reset(const T*) adopting out-of-line COMDAT copies become
# explicit instantiations of engine/CDefPointer.h's FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT body under their FableWin.pdb names. Run at the root.
import re, sys, os
sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat = CP.catalog(os.getcwd())
orc = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open('rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8')}
BASE = ['FABLE_RETAIL_DEF_CLASS_BASE', 'FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT']
def sym(t): return '?Reset@?$CDefPointer@$$CBV%s@@@@QAEXPBV%s@@@Z' % (t, t)
for l in open(sys.argv[1]):
    a, t, mod, pl, kind, mac, hdr = l.rstrip('\n').split('\t')
    kv = cat[a]; sp = 'rebuild/src/compiled/' + kv['Source']; tp = 'rebuild/tests/' + kv['TestSource']
    head = open(sp, encoding='utf-8').read(); old = re.search(r'^// Leaf:\s*(\S+)', head, re.M).group(1)
    n = len(bytes.fromhex(orc[a][3])); s = sym(t); M = mod
    what = 'CDefPointer<const %s>::Reset(const %s*)' % (t, t)
    if kind == 'single':
        place = ['// Placement: the module lists one Reset(const T*) name of this shape and the retail TU holds exactly one such copy (count-equal).']
    else:
        k, N = pl.split('/')
        place = ['// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17 item 2): copy %s of %s in address' % (k, N),
                 "// order, T order taken from the module's listing order of this member. The copies are byte-identical with no relocations, so",
                 '// the bytes cannot place them.']
    defs = BASE + ([] if mac == '-' else mac.split())
    src = '\n'.join(['// CDefPointer::Reset(T*) -- adopt a raw pointer: release the current def (count down, self-delete at zero, empty), then store the new one with no AddRef',
        '// Leaf: ' + s,
        '// Retail: Fable.exe (TLC, VC7.1) @ 0x%08X, %d bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the' % (int(a, 16), n),
        '// inline %s that the %s TU emits (retail links without /OPT:REF).' % (what, mod),
        "// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's debug\\%s.obj module stream lists %s." % (mod, s)] + place + [
        '// Was the shared stand-in %s (one name at many addresses).' % old,
        "// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy); the adopting body",
        '// is the per-row opt-in FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT of engine/CDefPointer.h (coordinator ruling 4, 2026-12-17).'] +
        ['#define ' + d for d in defs] + ['#include "engine/CDefPointer.h"'] + ['#include "%s"' % i for i in hdr.split()] + ['',
        'template void CDefPointer<const %s>::Reset(const %s*);' % (t, t), ''])
    open(sp, 'w', encoding='utf-8').write(src)
    tag = kv.get('PassPattern') or ('%s_TEST PASS' % a)
    test = '''// Behaviour model of %(what)s (row 0x%(A)s, %(leaf)s): the def handle releases the held def (one counted
// reference down, Delete through vtable slot 1 on the last one) and then stores the new pointer without an AddRef (the adopting form).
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
    void Reset(PointeeModel* object) { Release(); Object = object; }   // adopts: no AddRef
};
int main()
{
    PointeeModel last, fresh, other;
    last.IVRefCount = 1; fresh.IVRefCount = 1; other.IVRefCount = 3;
    DefPointerModel p;
    p.Object = &last;
    p.Reset(&fresh);
    if (p.Object != &fresh || fresh.IVRefCount != 1 || last.IVRefCount != 0 || g_deletes != 1 || g_deleted != &last) return 1;
    DefPointerModel q;
    q.Object = &other;
    q.Reset(0);
    if (q.Object != 0 || other.IVRefCount != 2 || g_deletes != 1) return 2;
    DefPointerModel e;
    e.Object = 0;
    e.Reset(&other);
    if (e.Object != &other || other.IVRefCount != 2 || g_deletes != 1) return 3;
    std::printf("%(tag)s\\n");
    return 0;
}
''' % dict(A=a.upper(), leaf=s, what=what, tag=tag)
    open(tp, 'w', encoding='utf-8').write(test)
    print('\t'.join([a, t, old, s, tag]))
