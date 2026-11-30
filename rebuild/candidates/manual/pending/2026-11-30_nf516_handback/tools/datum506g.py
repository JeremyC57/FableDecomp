#!/usr/bin/env python3
"""datum506g.py <b> <addr:Class:datum>... (NF506 item 2, F505-2): datum505 / datum506's B2 form for any binder whose own local
`template <class T> class CTBaseSingleton` model declares the datum as a public static `Instance`: the declaration line becomes
`private: static CCountedPointer<T> PClass; public:` and every whole-word `Instance` in code (not comments) becomes PClass. The new
spelling is ?PClass@?$CTBaseSingleton@V<Class>@@@@0V?$CCountedPointer@V<Class>@@@@A (private static; Ego_d carved, checked here).
The standalone test gets the same rename (R490-3); its member stays public when code outside the class reads it (a test binary binds
nothing in the table), noted per row. One unit per binder (its datum). No compile."""
import os, re, sys, shutil
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); b = sys.argv[1]; B = W + '/batches/' + b; R = '/home/user/FableDecomp'
for d in ('rows', 'orig/rows', 'orig/tests', 'tests', 'evidence', 'head'): os.makedirs(B + '/' + d, exist_ok=True)
egod = open(R + '/ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace').read()
DECL = re.compile(r'^([ \t]*)static CCountedPointer<T> Instance;([^\n]*)\n', re.M)
def recode(s, fn):
    out = []
    for l in s.split('\n'):
        i = l.find('//'); code, com = (l, '') if i < 0 else (l[:i], l[i:])
        out.append(fn(code) + com)
    return '\n'.join(out)
rows, ren, units, notes = [], [], [], []
for spec in sys.argv[2:]:
    a, C, D = spec.split(':')
    OLD = '?Instance@?$CTBaseSingleton@V%s@@@@2V?$CCountedPointer@V%s@@@@A' % (C, C)
    NEW = '?PClass@?$CTBaseSingleton@V%s@@@@0V?$CCountedPointer@V%s@@@@A' % (C, C)
    assert NEW in egod, 'new spelling not in Ego_d carved: ' + NEW
    src = nf.src_of(a); s = open(src, encoding='utf-8').read(); shutil.copy(src, B + '/orig/rows/%s.cpp' % a)
    ms = DECL.findall(s); assert len(ms) == 1, (a, 'declaration lines', len(ms))
    s = DECL.sub(lambda m: '%sprivate:\n%sstatic CCountedPointer<T> PClass;%s (private static, Ego_d ?PClass@...0V...A)\n%spublic:\n' % (m.group(1)[:-4] if len(m.group(1)) >= 4 else '', m.group(1), m.group(2), m.group(1)[:-4] if len(m.group(1)) >= 4 else ''), s)
    s = recode(s, lambda c: re.sub(r'\bInstance\b', 'PClass', c))
    note = ('// Naming (NF506 item 2, F505-2): the stand-in public static `Instance` (%s)\n'
            '// respelled onto the datum 0x%s\'s PDB name, the private static %s\n'
            '// (Ego_d carved name; the shared CTBaseSingleton header\'s member). Bytes unchanged.\n') % (OLD, D.upper(), NEW)
    open(B + '/rows/%s.cpp' % a, 'w', encoding='utf-8').write(s.rstrip('\n') + '\n' + note)
    t = nf.test_of(a)
    if t and os.path.exists(t):
        shutil.copy(t, B + '/orig/tests/%s_test.cpp' % a); u = open(t, encoding='utf-8').read()
        u = recode(u, lambda c: re.sub(r'\bInstance\b', 'PClass', c))
        open(B + '/tests/%s_test.cpp' % a, 'w', encoding='utf-8').write(u)
        notes.append((a, 'test renamed Instance -> PClass, member left public (read outside the class)'))
    rows.append(a); ren.append((a, OLD, NEW, D)); units.append((a, D))
open(B + '/rows.txt', 'w').write(''.join(x + '\n' for x in rows))
open(B + '/renames.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in ren))
open(B + '/UNITS.tsv_in', 'w').write(''.join('\t'.join(x) + '\n' for x in units))
open(B + '/selfren.tsv', 'w').write('')
open(B + '/TEST_NOTES.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in notes))
open(B + '/route.txt', 'w').write('NF506 item 2 (F505-2): stand-in binders of tp datums respelled from the stand-in static Instance onto the datum\'s PDB name PClass (private static) in their own local CTBaseSingleton models (datum505\'s B2 form, one-row units)')
print('datum506g', b, rows)
