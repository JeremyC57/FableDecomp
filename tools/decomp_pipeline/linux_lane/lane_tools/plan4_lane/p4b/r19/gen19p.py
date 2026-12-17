#!/usr/bin/env python3
# gen19p.py PLAN.tsv : C6 generator kind `pair` (agent B round 19): a stand-in __uninitialized_copy row becomes the explicit instantiation of
# stlport/fable_containers.h's STLport 4.6 non-POD __uninitialized_copy over std::pair<K, V>, K / V modelled by their shared engine headers
# (probe r19/d/probe19.py: byte-equal). PLAN columns: address const(c|-) K V includes(;) extra caller target self_symbol
import sys, os
sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
CS = ['class CCharString {', 'public:', '    CCharString(const CCharString& other);                       // 0x0099EC30 ??0CCharString@@QAE@ABV0@@Z',
      '    ~CCharString();                                              // 0x0099EAE0 ??1CCharString@@QAE@XZ',
      '    const CCharString& operator=(const CCharString& other);      // 0x0099EFB0 ??4CCharString@@QAEABV0@ABV0@@Z',
      '    class CCharStringData* PStringData;                          // +0x00 (Ego_r.pdb, 4 bytes; local model as landed 0x006D3770)', '};']
cat = CP.catalog(os.getcwd())
for l in open(sys.argv[1]):
    if not l.strip() or l.startswith('#'): continue
    a, c, K, V, inc, extra, caller, tgt, selfsym = l.rstrip('\n').split('\t')
    sp = 'rebuild/src/compiled/' + cat[a]['Source']; head = open(sp, encoding='utf-8').read()
    T = 'std::pair<%s, %s >' % (K, V); I = ('const %s*' % T) if c == 'c' else ('%s*' % T)
    prag = [x for x in head.splitlines() if x.startswith('#pragma optimize')]
    hc = [x for x in head.splitlines() if x.startswith('//') and not x.startswith('// Leaf:')]
    ex = [x for x in extra.split(',') if x and x != '-']
    pre = ['class %s;' % x[4:] for x in ex if x.startswith('fwd:')]
    defs = [x for x in ex if x.startswith('#define')]
    if 'cs' in ex: pre = CS + pre
    incs = [h for h in inc.split(';') if h]
    src = '\n'.join(
        ['// std::__uninitialized_copy(%s first, %s last, %s* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h:' % (I, I, T),
         '// copy-construct [first, last) into raw storage at result (placement new per element: the pair copy constructor), return the end',
         '// Leaf: ' + tgt,
         '// Retail: Fable.exe (TLC, VC7.1) @ 0x%08X, `__fastcall` (first ecx, last edx, result and the tag reference on the stack), `ret 8`.' % int(a, 16),
         '// Identity: T from the caller: %s (its own std spelling names vector<%s >) calls this copy through the binder spelled as above.' % (caller, T),
         '// Body: the STLport 4.6 template of the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over %s' % T,
         '//   (K / V from %s; FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: the non-POD copy on its native fastcall ABI,' % (', '.join(incs) or 'builtin types'),
         '//   as landed row 0x004477C0).',
         '// Was the generated stand-in %s; its notes (pre-port, local models):' % selfsym] +
        ['//   ' + x[2:].strip() for x in hc] + prag +
        ['#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26'] + defs + ['#include "rebuild_abi.h"'] + ['#include "%s"' % h for h in incs] +
        ['#include "stlport/fable_containers.h"', ''] + pre +
        ['typedef %s Elem;' % T,
         'template Elem* __fastcall std::__uninitialized_copy<%s, Elem*>(%s, %s, Elem*, const std::__false_type&);' %
         (('const Elem*',) * 3 if c == 'c' else ('Elem*',) * 3), ''])
    open(sp, 'w', encoding='utf-8').write(src)
    print('\t'.join([a, T, c, selfsym]))
