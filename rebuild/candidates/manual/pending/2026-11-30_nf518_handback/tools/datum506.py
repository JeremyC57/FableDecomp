#!/usr/bin/env python3
"""datum506.py <b> (NF506 item 2, F505-1): datum505's B2 form as a one-row unit for 0x00436FB0 (CTBaseSingleton<CEngineManager>::Get),
the only stand-in binder of the tp datum 0x013BA854. The row's local CTBaseSingleton model spells the datum as the public static
?Instance@?$CTBaseSingleton@VCEngineManager@@@@2V?$CCountedPointer@VCEngineManager@@@@A; the datum's PDB spelling is the private static
?PClass@?$CTBaseSingleton@VCEngineManager@@@@0V?$CCountedPointer@VCEngineManager@@@@A (Ego_d carved; engine/CTBaseSingleton.h's member;
bound by the landed 0x00507650). Smallest edit in the row's own model: the member renamed PClass under `private:` with `public:` restored
after it (Get stays public static: its symbol is unchanged), and its three uses renamed. The standalone test models the same class with
`Instance` and reads it from main (R490-3: same declaration edit; `friend int main();` keeps main's reads). Writes batches/<b>/{rows,
orig/rows,orig/tests,tests,evidence,head}, rows.txt, renames.tsv, UNITS.tsv_in, selfren.tsv (empty), route.txt."""
import os, sys, shutil
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); b = sys.argv[1]; B = W + '/batches/' + b; a = '00436fb0'; D = '013ba854'
OLD = '?Instance@?$CTBaseSingleton@VCEngineManager@@@@2V?$CCountedPointer@VCEngineManager@@@@A'
NEW = '?PClass@?$CTBaseSingleton@VCEngineManager@@@@0V?$CCountedPointer@VCEngineManager@@@@A'
for d in ('rows', 'orig/rows', 'orig/tests', 'tests', 'evidence', 'head'): os.makedirs(B + '/' + d, exist_ok=True)
NOTE = ('// Naming (NF506 item 2, F505-1): the stand-in public static `Instance` (?Instance@?$CTBaseSingleton@VCEngineManager@@@@2V...A)\n'
        '// respelled onto the datum 0x013BA854\'s PDB name, the private static ?PClass@?$CTBaseSingleton@VCEngineManager@@@@0V?$CCountedPointer@VCEngineManager@@@@A\n'
        '// (Ego_d carved name; engine/CTBaseSingleton.h\'s member; the landed 0x00507650 binds it). Bytes unchanged.\n')
def rep(s, o, n):
    assert s.count(o) == 1, o; return s.replace(o, n)
src = nf.src_of(a); s = open(src, encoding='utf-8').read(); shutil.copy(src, B + '/orig/rows/%s.cpp' % a)
s = rep(s, '    static CCountedPointer<T> Instance;                  // 0x013BA854 for CEngineManager\n',
        'private:\n    static CCountedPointer<T> PClass;                    // 0x013BA854 for CEngineManager (private static, Ego_d ?PClass@...0V...A; as 0x00507650)\npublic:\n')
s = rep(s, '        if (!Instance.Data)\n            Instance.Reset(new T);\n        return *Instance.Data;\n',
        '        if (!PClass.Data)\n            PClass.Reset(new T);\n        return *PClass.Data;\n')
code = '\n'.join(l for l in s.splitlines() if not l.lstrip().startswith('//'))
assert 'Instance' not in code
open(B + '/rows/%s.cpp' % a, 'w', encoding='utf-8').write(s.rstrip('\n') + '\n' + NOTE)
t = nf.test_of(a); shutil.copy(t, B + '/orig/tests/%s_test.cpp' % a); u = open(t, encoding='utf-8').read()
u = rep(u, '    static CCountedPointer<T> Instance;\n', '    friend int main();\nprivate:\n    static CCountedPointer<T> PClass;\npublic:\n')
u = rep(u, 'static T& Get() { if (!Instance.Data) Instance.Reset(new T); return *Instance.Data; }',
        'static T& Get() { if (!PClass.Data) PClass.Reset(new T); return *PClass.Data; }')
u = rep(u, 'CTBaseSingleton<CEngineManager>::Instance = { 0, 0, 0 };', 'CTBaseSingleton<CEngineManager>::PClass = { 0, 0, 0 };')
u = u.replace('CTBaseSingleton<CEngineManager>::Instance.', 'CTBaseSingleton<CEngineManager>::PClass.')
ucode = '\n'.join(l for l in u.splitlines() if not l.lstrip().startswith('//'))
assert 'Instance' not in ucode
open(B + '/tests/%s_test.cpp' % a, 'w', encoding='utf-8').write(u)
open(B + '/rows.txt', 'w').write(a + '\n')
open(B + '/renames.tsv', 'w').write('%s\t%s\t%s\t%s\n' % (a, OLD, NEW, D))
open(B + '/UNITS.tsv_in', 'w').write('%s\t%s\n' % (a, D))
open(B + '/selfren.tsv', 'w').write('')
open(B + '/route.txt', 'w').write('NF506 item 2 (F505-1): the one stand-in binder of the tp datum 0x013BA854 respelled from the stand-in static Instance onto the datum\'s PDB name PClass (private static) in its own local CTBaseSingleton model (datum505\'s B2 form, one-row unit)')
print('datum506', b, a)
