#!/usr/bin/env python3
"""datum505.py <b> (NF505 item 2, F504-9 / R504-10): the two hidden binders of 0x013CA818 respelled from the stand-in public static
?Instance@?$CTBaseSingleton@VCFileInstaller@@@@2V?$CCountedPointer@VCFileInstaller@@@@A to the datum's PDB spelling, the private static
?PClass@?$CTBaseSingleton@VCFileInstaller@@@@0V?$CCountedPointer@VCFileInstaller@@@@A (Ego_d carved name; the shared header's member;
the landed binders 0x00599E3F / 0x0098E320 / 0x0059A238 / 0x00404490 and the tp thunk 0x0122A740 bind it). Smallest edit in each row's own
local CTBaseSingleton model: the member renamed PClass under `private:` (R481-1 class type: the row keeps its local CCountedPointer, whose
mangled name equals the header's). Writes batches/<b>/{rows,orig/rows,orig/tests,tests,evidence,head}, rows.txt, renames.tsv, UNITS.tsv_in,
selfren.tsv (empty: no self changes), route.txt."""
import os, re, sys, shutil
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); b = sys.argv[1]; B = W + '/batches/' + b; R = '/home/user/FableDecomp'
OLD = '?Instance@?$CTBaseSingleton@VCFileInstaller@@@@2V?$CCountedPointer@VCFileInstaller@@@@A'
NEW = '?PClass@?$CTBaseSingleton@VCFileInstaller@@@@0V?$CCountedPointer@VCFileInstaller@@@@A'
for d in ('rows', 'orig/rows', 'orig/tests', 'tests', 'evidence', 'head'): os.makedirs(B + '/' + d, exist_ok=True)
NOTE = ('// Naming (NF505 item 2, F504-9 / R504-10): the stand-in public static `Instance` (?Instance@?$CTBaseSingleton@VCFileInstaller@@@@2V...A)\n'
        '// respelled onto the datum 0x013CA818\'s PDB name, the private static ?PClass@?$CTBaseSingleton@VCFileInstaller@@@@0V?$CCountedPointer@VCFileInstaller@@@@A\n'
        '// (Ego_d carved name; engine/CTBaseSingleton.h\'s member; the landed 0x00599E3F / 0x0098E320 / 0x0059A238 / 0x00404490 bind it). Bytes unchanged.\n')
def edit(a, s):
    if a == '00404440':
        o1 = '    static T& __fastcall Get();\n    static CCountedPointer<T> Instance;           // 0x013CA818 for CFileInstaller\n'
        n1 = '    static T& __fastcall Get();\nprivate:\n    static CCountedPointer<T> PClass;             // 0x013CA818 for CFileInstaller (private static, Ego_d ?PClass@...0V...A)\n'
        assert s.count(o1) == 1; s = s.replace(o1, n1)
        o2 = '    if (Instance.Data == 0)\n        Instance = new T;\n    return *Instance.Data;\n'
        n2 = '    if (PClass.Data == 0)\n        PClass = new T;\n    return *PClass.Data;\n'
        assert s.count(o2) == 1; s = s.replace(o2, n2)
    else:
        o1 = ('    static bool Exists() { return Instance.Data != 0; }\n'
              '    static CCountedPointer<T> Instance;                  // 0x013CA818 (spelt as the landed 0x0098E320 / 0x00404440)\n')
        n1 = ('    static bool Exists() { return PClass.Data != 0; }\n'
              'private:\n    static CCountedPointer<T> PClass;                    // 0x013CA818 (private static, Ego_d ?PClass@...0V...A; as 0x0098E320 / 0x00599E3F)\n')
        assert s.count(o1) == 1; s = s.replace(o1, n1)
    assert 'Instance' not in s.split('// Retail bytes')[-1] or a == '0042e3ce'
    return s.rstrip('\n') + '\n' + NOTE
rows = ['00404440', '0042e3ce']
for a in rows:
    src = nf.src_of(a); s = open(src, encoding='utf-8').read()
    shutil.copy(src, B + '/orig/rows/%s.cpp' % a); t = nf.test_of(a)
    if t and os.path.exists(t): shutil.copy(t, B + '/orig/tests/%s_test.cpp' % a)
    open(B + '/rows/%s.cpp' % a, 'w', encoding='utf-8').write(edit(a, s))
open(B + '/rows.txt', 'w').write('\n'.join(rows) + '\n')
open(B + '/renames.tsv', 'w').write(''.join('%s\t%s\t%s\t013ca818\n' % (a, OLD, NEW) for a in rows))
open(B + '/UNITS.tsv_in', 'w').write(''.join('%s\t013ca818\n' % a for a in rows))
open(B + '/selfren.tsv', 'w').write('')
open(B + '/route.txt', 'w').write('NF505 item 2 (F504-9 / R504-10): the two hidden binders of 0x013CA818 respelled from the stand-in static Instance onto the datum\'s PDB name PClass (private static) in their own local CTBaseSingleton models; one unit, so 0x013CA818 and the tp unit 0x01224090 / 0x0122A740 close')
print('datum505', b, rows)
