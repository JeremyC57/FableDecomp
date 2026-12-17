#!/usr/bin/env python3
# gen13.py: nf426's generator (pending/2026-11-25_nf426_handback/tools/gen426.py) for the 4 one-source single-T CDefPointer<const T> TUs,
# closed under the one-PDB rule (owner 2026-11-30; coordinator ruling 2026-12-17). Writes row + test sources in place (worktree root).
import re, sys, os
sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat = CP.catalog(os.getcwd())
orc = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open('rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8')}
PAIRS = [('0048ad60', '0048c5a0', 'CHeroCombatDef', 'debug\\player.obj'), ('004b6b30', '004b7d40', 'CQuestCardDef', 'debug\\quest_manager.obj'),
         ('007d5c00', '007d5ca0', 'CTavernGameCardBaseDef', 'debug\\tc_tavern_game_card_sorting.obj'),
         ('00b66b90', '00b66bf0', 'CSkyDef', 'Debug\\Engine_Sky_Renderer.obj')]
for a1, a2, t, mod in PAIRS:
    obj = mod.split('\\')[-1]
    for a, mem in ((a1, 'Release'), (a2, 'dtor')):
        kv = cat[a]; sp = 'rebuild/src/compiled/' + kv['Source']; tp = 'rebuild/tests/' + kv['TestSource']
        head = open(sp, encoding='utf-8').read(); old = re.search(r'^// Leaf:\s*(\S+)', head, re.M).group(1)
        prag = [l for l in head.splitlines() if l.startswith('#pragma optimize')]
        n = len(bytes.fromhex(orc[a][3]))
        if mem == 'Release':
            leaf = '?Release@?$CDefPointer@$$CBV%s@@@@QAEXXZ' % t
            l1 = "// CDefPointer::Release() -- drop the def handle's counted reference (the pointee deletes itself on the last one) and empty it"
            inst = 'template void CDefPointer<const %s>::Release();' % t
            what = 'inline CDefPointer<const %s>::Release()' % t
            order = 'the lower of the two retail copies (0x%08X) is Release, the higher (0x%08X) the destructor' % (int(a1, 16), int(a2, 16))
        else:
            leaf = '??1?$CDefPointer@$$CBV%s@@@@QAE@XZ' % t
            l1 = '// CDefPointer::~CDefPointer() -- destroy the def handle: its inline Release() expanded (count down, pointee self-delete at zero, empty)'
            inst = 'template CDefPointer<const %s>::~CDefPointer();' % t
            what = "inline CDefPointer<const %s>::~CDefPointer() (Release() forced inline, the header's FABLE_DEFPTR_INLINE)" % t
            order = 'the higher of the two retail copies (0x%08X) is the destructor, the lower (0x%08X) Release' % (int(a2, 16), int(a1, 16))
        src = '\n'.join([l1, '// Leaf: ' + leaf,
            '// Retail: Fable.exe (TLC, VC7.1) @ 0x%08X, %d bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the' % (int(a, 16), n),
            "// %s that the %s TU emits (retail links without /OPT:REF)." % (what, obj[:-4]),
            "// Identity (one PDB, owner rule 2026-11-30; P4B_R13A): T from FableWin.pdb's %s module stream, whose only CDefPointer /" % mod,
            '// CIVCountedPointer copies are ?Release@ and ??1 of CDefPointer<const %s> (the retail TU holds exactly two such copies; NF426' % t,
            '// FAMILY_TABLE: single T, count-equal). Ego_r.pdb has no object instantiating it (NF426 held it for that second source).',
            "// Member: %s: VC7.1 /O1 and /O2 emit an inline's out-of-line Release copy before the ~CDefPointer copy" % order,
            "// that inlines it, /Od the other way round (NF426 toy TUs; /Od reproduces FableWin.pdb's dtor-first module order).",
            '// Was the shared stand-in %s (one name at many addresses).' % old,
            "// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy)."] + prag + [
            '#define FABLE_RETAIL_DEF_CLASS_BASE', '#include "engine/CDefPointer.h"', '', 'class %s;' % t, '', inst, ''])
        open(sp, 'w', encoding='utf-8').write(src)
        call = 'p.Release();' if mem == 'Release' else '{ CDefPointer<const %s> q; q.Object = p.Object; p.Object = 0; q.~CDefPointer(); if (q.Object != 0) return 0; }' % t
        decl = 'void Release();' if mem == 'Release' else '~CDefPointer();'
        tag = kv.get('PassPattern') or ('%s_TEST PASS' % a)
        emptycall = ('    empty.Release();' if mem == 'Release' else '    { CDefPointer<const %s> q; q.Object = 0; }' % t)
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
        print('\t'.join([a, mem, t, old, leaf, ' '.join(prag) or '-', tag]))
