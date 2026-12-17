#!/usr/bin/env python3
# gen18.py PLAN.tsv : C6 generator (agent B round 18). Rewrites the placeholder __uninitialized_copy stand-in rows into explicit
# instantiations of stlport/fable_containers.h's STLport 4.6 non-POD __uninitialized_copy over the real T (the target spelling of the
# record, which the caller's binder already carries), following landed rows 0x00AD1990 / 0x0059ADA2 / 0x004477C0.
# PLAN columns: address kind(ccp) target_spelling caller self_symbol
# kind ccp: T = CCountedPointer<X>; X forward-declared (namespace) or its engine header (nested class).
import re, sys, os
sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat = CP.catalog(os.getcwd())
def qual(m):   # mangled qualified name pieces 'CShape@NShape' -> (['NShape'], 'CShape')
    p = [x for x in m.split('@') if x]; return list(reversed(p[1:])), p[0]
for l in open(sys.argv[1]):
    if not l.strip() or l.startswith('#'): continue
    a, kind, tgt, caller, selfsym = l.rstrip('\n').split('\t')
    kv = cat[a]; sp = 'rebuild/src/compiled/' + kv['Source']
    head = open(sp, encoding='utf-8').read()
    old = selfsym
    flags = [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3', 'none')]
    prag = [x for x in head.splitlines() if x.startswith('#pragma optimize')]
    assert kind == 'ccp'
    m = re.match(r'^\?\?\$__uninitialized_copy@P([AB])V\?\$CCountedPointer@V(.+?)@@@@PAV1@@std@@YI', tgt); assert m, a
    const = m.group(1) == 'B'; outer, cls = qual(m.group(2))
    X = '::'.join(outer + [cls]); T = 'CCountedPointer<%s>' % X; I = ('const %s*' % T) if const else ('%s*' % T)
    decl = []; inc = ['#include "engine/CCountedPointer.h"', '#include "stlport/fable_containers.h"']
    if outer and os.path.exists('rebuild/include/engine/%s.h' % outer[0]) and not outer[0].startswith('N'):
        inc.insert(0, '#include "engine/%s.h"' % outer[0])          # nested class: the enclosing class's shared header
    elif outer:
        assert all(o.startswith('N') or o == 'QuadricOptimiserInternals' for o in outer), (a, outer)
        d = 'class %s;' % cls
        for o in reversed(outer): d = 'namespace %s { %s }' % (o, d)
        decl.append(d)
    else: decl.append('class %s;' % cls)
    hc = [x for x in head.splitlines() if x.startswith('//') and not x.startswith('// Leaf:')]
    src = '\n'.join(
        ['// std::__uninitialized_copy(%s first, %s last, %s* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h: copy-construct' % (I, I, T),
         '// [first, last) into raw storage at result (placement new per element: the copy bumps the shared count block), return the end',
         '// Leaf: ' + tgt,
         '// Retail: Fable.exe (TLC, VC7.1) @ 0x%08X, `__fastcall` (first ecx, last edx, result and the tag reference on the stack), `ret 8`.' % int(a, 16),
         "// Identity: T from the caller: %s calls this copy through the binder spelled as above (T = %s)." % (caller, T),
         '// Body: the STLport 4.6 template of the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over %s' % T,
         '//   (FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: the non-POD copy on its native fastcall ABI, as landed row 0x004477C0).',
         '// Was the generated stand-in %s; its notes (pre-port, local models):' % (old or '-')] +
        ['//   ' + x[2:].strip() for x in hc] + prag +
        ['#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26'] + inc + [''] + decl +
        ['typedef %s Counted;' % T,
         'template Counted* __fastcall std::__uninitialized_copy<%s, Counted*>(%s, %s, Counted*, const std::__false_type&);' %
         (('const Counted*',) * 3 if const else ('Counted*',) * 3), ''])
    open(sp, 'w', encoding='utf-8').write(src)
    print('\t'.join([a, X, 'const' if const else '-', old or '-', ' '.join(flags) or '-']))
