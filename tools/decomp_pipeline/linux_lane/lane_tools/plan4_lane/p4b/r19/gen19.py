#!/usr/bin/env python3
# gen19.py PLAN.tsv : C6 generator, kind `hdr` (agent B round 19): rewrite a stand-in __uninitialized_copy row as the explicit
# instantiation of stlport/fable_containers.h's STLport 4.6 non-POD __uninitialized_copy over T, T modelled by its shared engine header
# (probe r18/probe18.py: byte-equal). PLAN columns: address kind(hdr) target_spelling caller self_symbol
import re, sys, os
sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cat = CP.catalog(os.getcwd())
for l in open(sys.argv[1]):
    if not l.strip() or l.startswith('#'): continue
    a, kind, tgt, caller, selfsym = l.rstrip('\n').split('\t'); assert kind == 'hdr'
    kv = cat[a]; sp = 'rebuild/src/compiled/' + kv['Source']; head = open(sp, encoding='utf-8').read()
    m = re.match(r'^\?\?\$__uninitialized_copy@P([AB])V(\w+)@@PAV1@@std@@YI', tgt); assert m, a
    const = m.group(1) == 'B'; T = m.group(2); hdr = 'engine/%s.h' % T; assert os.path.exists('rebuild/include/' + hdr), a
    I = ('const %s*' % T) if const else ('%s*' % T)
    prag = [x for x in head.splitlines() if x.startswith('#pragma optimize')]
    hc = [x for x in head.splitlines() if x.startswith('//') and not x.startswith('// Leaf:')]
    src = '\n'.join(
        ['// std::__uninitialized_copy(%s first, %s last, %s* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h: copy-construct' % (I, I, T),
         '// [first, last) into raw storage at result (placement new per element under its null test), return the end',
         '// Leaf: ' + tgt,
         '// Retail: Fable.exe (TLC, VC7.1) @ 0x%08X, `__fastcall` (first ecx, last edx, result and the tag reference on the stack), `ret 8`.' % int(a, 16),
         '// Identity: T from the caller: %s calls this copy through the binder spelled as above (T = %s).' % (caller, T),
         '// Body: the STLport 4.6 template of the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over %s' % T,
         '//   (its shared header %s; FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: the non-POD copy on its native fastcall ABI,' % hdr,
         '//   as landed row 0x004477C0).',
         '// Was the generated stand-in %s; its notes (pre-port, local models):' % selfsym] +
        ['//   ' + x[2:].strip() for x in hc] + prag +
        ['#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26', '#include "%s"' % hdr, '#include "stlport/fable_containers.h"', '',
         'typedef %s Elem;' % T,
         'template Elem* __fastcall std::__uninitialized_copy<%s, Elem*>(%s, %s, Elem*, const std::__false_type&);' %
         (('const Elem*',) * 3 if const else ('Elem*',) * 3), ''])
    open(sp, 'w', encoding='utf-8').write(src)
    print('\t'.join([a, T, 'const' if const else '-', selfsym]))
