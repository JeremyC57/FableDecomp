#!/usr/bin/env python3
# gen15.py PLAN.tsv : P4B_R14A generator (gen13b pattern): CIVCountedPointer<T>::Reset(T*) (adopting) and ::Release() out-of-line COMDAT copies
# become explicit instantiations of engine/CIVCountedPointer.h under their FableWin.pdb names. Writes row + test sources in place (run at the root).
import re, sys, os
sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat = CP.catalog(os.getcwd())
orc = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open('rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8')}
MODS = {'lib_3d_primitive_2': r'.\Debug\lib_3d_primitive_2.obj', 'lib_3d_mesh_file_engine_material': r'.\Debug\lib_3d_mesh_file_engine_material.obj',
        'lib_mesh_data_bank': r'.\Debug\lib_mesh_data_bank.obj', 'animation_set': r'debug\animation_set.obj',
        'lib_3d_animation_state': r'.\Debug\lib_3d_animation_state.obj', 'lib_texture_manager_2': r'.\Debug\lib_texture_manager_2.obj'}
BASE = 'FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_DEF_CLASS_BASE FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR FABLE_RETAIL_CIVCOUNTEDPOINTER FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT'.split()
def fwd(t):
    ps = t.split('::'); d = 'class %s;' % ps[-1]
    for n in reversed(ps[:-1]): d = 'namespace %s { %s }' % (n, d)
    return d
def mang(t): return '@'.join(reversed(t.split('::')))
def sym(mem, t):
    m = mang(t)
    if mem == 'Reset': return '?Reset@?$CIVCountedPointer@V%s@@@@QAEXPAV%s@@@Z' % (m, m)
    if mem == 'dtor': return '??1?$CIVCountedPointer@V%s@@@@QAE@XZ' % m
    return '?Release@?$CIVCountedPointer@V%s@@@@QAEXXZ' % m
for l in open(sys.argv[1]):
    a, mem, t, mod, pl, kind, mac, hdr = l.rstrip('\n').split('\t')
    kv = cat[a]; sp = 'rebuild/src/compiled/' + kv['Source']; tp = 'rebuild/tests/' + kv['TestSource']
    head = open(sp, encoding='utf-8').read(); old = re.search(r'^// Leaf:\s*(\S+)', head, re.M).group(1)
    prag = [x for x in head.splitlines() if x.startswith('#pragma optimize')]
    n = len(bytes.fromhex(orc[a][3])); s = sym(mem, t); M = MODS[mod]
    if mem == 'Reset':
        l1 = "// CIVCountedPointer::Reset(T*) -- adopt a raw pointer: release the current pointee (count down, self-delete at zero, empty), then store the new one with no AddRef"
        what = 'CIVCountedPointer<%s>::Reset(%s*)' % (t, t)
        inst = ['template void CIVCountedPointer<%s>::Reset(%s*);' % (t, t)]
        defs = BASE + ([] if mac == '-' else mac.split()); incs = ['fable_string.h', 'engine/CIVCountedPointer.h'] + hdr.split(); decl = []
    elif mem == 'dtor':
        l1 = "// CIVCountedPointer::~CIVCountedPointer() -- destroy the counted pointer: its inline Release() expanded (count down, pointee self-delete at zero, empty)"
        what = 'CIVCountedPointer<%s>::~CIVCountedPointer()' % t
        inst = ['template CIVCountedPointer<%s>::~CIVCountedPointer();' % t]
        defs = BASE; incs = ['fable_string.h', 'engine/CIVCountedPointer.h']; decl = [fwd(t), '']
    else:
        l1 = "// CIVCountedPointer::Release() -- drop the counted reference (the pointee deletes itself on the last one) and empty the pointer"
        what = 'CIVCountedPointer<%s>::Release()' % t
        inst = ['template void CIVCountedPointer<%s>::Release();' % t]
        defs = BASE; incs = ['fable_string.h', 'engine/CIVCountedPointer.h']; decl = [fwd(t), '']
    if kind == 'single':
        place = ['// Placement: the module lists one %s name of this shape and the retail TU holds exactly one such copy (count-equal).' % ('Reset(T*)' if mem == 'Reset' else 'Release()')]
    elif kind == 'anchors':
        place = ['// Placement (proven, coordinator ruling 2026-12-17 item 2): pinned between the agree_pdb CCountedPointer anchors 0x00A29C50',
                 '// Reset<C3DAnimation2> and 0x00A29D20 Reset<CMeshDataBankEntry>, the gap the module listing gives CAnimationData; one candidate.']
    elif kind == 'group':
        k, N = pl.split('/')
        place = ['// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17 item 2): copy %s of %s byte-identical' % (k, N),
                 "// 27-byte copies of the TU, as many as the module lists ?Release@ and ??1 names of CIVCountedPointer<T>. P4B_R13A's group-then-",
                 "// module-order reading: the Release group first, then the destructor group (each destructor sits just before its T's Reset copy,",
                 "// as the module lists ??1 just before Reset), T order from the module's listing order. Release and the destructor (Release",
                 "// inlined) compile to the same bytes, and the copies carry no relocations, so the bytes cannot place them."]
    else:
        k, N = pl.split('/')
        place = ['// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17 item 2): copy %s of %s in address' % (k, N),
                 "// order, T order taken from the module's listing order of this member. The copies are byte-identical with no relocations, so",
                 '// the bytes cannot place them.']
    src = '\n'.join([l1, '// Leaf: ' + s,
        '// Retail: Fable.exe (TLC, VC7.1) @ 0x%08X, %d bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the' % (int(a, 16), n),
        '// inline %s that the %s TU emits (retail links without /OPT:REF).' % (what, mod),
        "// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's %s module stream lists %s." % (M, s)] + place + [
        '// Was the shared stand-in %s (one name at many addresses).' % old,
        "// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy)."] + prag +
        ['#define ' + d for d in defs] + ['#include "%s"' % i for i in incs] + [''] + decl + inst + [''])
    open(sp, 'w', encoding='utf-8').write(src)
    tag = kv.get('PassPattern') or ('%s_TEST PASS' % a)
    if mem == 'Reset':
        body = '''    void Release() { PointeeModel* o = Object; if (o) { if (--o->IVRefCount == 0) o->Delete(); Object = 0; } }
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
    if (e.Object != &other || other.IVRefCount != 2 || g_deletes != 1) return 3;'''
        desc = 'releases the held pointee (one counted reference down, Delete through vtable slot 1 on the last one) and\n// then stores the new pointer without an AddRef (the adopting form).'
    else:
        body = '''    void Release() { PointeeModel* o = Object; if (o) { if (--o->IVRefCount == 0) o->Delete(); Object = 0; } }
};
static int Run(PointeeModel& obj, unsigned long count)
{
    obj.IVRefCount = count;
    CountedPointerModel p;
    p.Object = &obj;
    p.Release();
    return p.Object == 0 ? 1 : 0;
}
int main()
{
    PointeeModel last, shared;
    if (!Run(last, 1) || last.IVRefCount != 0 || g_deletes != 1 || g_deleted != &last) return 1;
    if (!Run(shared, 2) || shared.IVRefCount != 1 || g_deletes != 1) return 2;
    CountedPointerModel empty;
    empty.Object = 0;
    empty.Release();
    if (g_deletes != 1) return 3;'''
        desc = ('is destroyed: its inline Release() ' if mem == 'dtor' else '') + 'drops one counted reference, the pointee deletes itself (vtable slot 1) on the last one, and the pointer is\n// left empty.'
    test = '''// Behaviour model of %(what)s (row 0x%(A)s, %(leaf)s): the counted pointer %(desc)s Self-contained model of the shape (the row object is an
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
%(body)s
    std::printf("%(tag)s\\n");
    return 0;
}
''' % dict(A=a.upper(), leaf=s, what=what, tag=tag, body=body, desc=desc)
    open(tp, 'w', encoding='utf-8').write(test)
    print('\t'.join([a, mem, t, old, s, ' '.join(prag) or '-', tag]))
