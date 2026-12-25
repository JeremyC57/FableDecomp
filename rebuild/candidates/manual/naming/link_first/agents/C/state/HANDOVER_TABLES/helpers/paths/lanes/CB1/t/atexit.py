# atexit.py: the thunk rows of k/C_ATEXIT_1/thunks.tsv become thin rows of their initializer's unit (PLAN4 ruling R1; the landed form of 0x01229240)
from lib import *
MW=os.environ['MW']; K=L+'/k/C_ATEXIT_1'
fs={re.search(r'_([0-9a-f]{8})\.cpp$',f)[1]:f for f in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n') if re.search(r'_([0-9a-f]{8})\.cpp$',f)}
B=[l.rstrip('\n').split('\t') for l in open(W+'/rebuild/oracles/reloc_bindings.tsv')]
pr=collections.defaultdict(dict)
for k,fn in (('Ego_r.pdb','egor_obj_functions.tsv'),('FableWin.pdb','fablewin_obj_functions.tsv')):
    for l in open(MW+'/ghidra_out/'+fn,errors='replace'):
        for q in l.rstrip('\n').split('\t'):
            if "dynamic atexit destructor for '" in q: pr[q][k]=1
sp=[]
for l in open(K+'/thunks.tsv'):
    r,d=l.split()
    ini=[q[2] for q in B if len(q)>2 and q[1]==r and q[0]=='_$E2']; assert len(ini)==1,(r,ini); ini=ini[0]
    p=subprocess.run(['git','-C',W,'show','HEAD:'+fs[r]],capture_output=True,text=True).stdout
    w='_0099b510' in p; ds='??1CWideString@@QAE@XZ' if w else '??1CCharString@@QAE@XZ'
    sy=[q[0] for q in B if len(q)>2 and q[1]==d and q[2]==ini]; it=open(W+'/'+fs[ini]).read()
    if not sy: print('no datum binding',r,d,ini); sy=['?SymbolHeaderDir@NBankFileManager@@3VCWideString@@A'] if d=='013ca7d4' else ['?']
    sy=sy[0]; n=sy.lstrip('_') if sy[0]!='?' else sy[1:].split('@')[0]
    names=[x for x in pr if re.search(r"(?:^|[':])%s''?$"%re.escape(n),x.split("for ",1)[1]) or x.endswith("::%s''"%n)]
    both=[x for x in names if len(pr[x])>=1]
    by=' '.join('%02x'%b for b in rd(int(r,16),10)); assert by.startswith('b9')
    old=re.findall(r'void (Invoke\w*)\(\)',p)[0]
    nl="// Name: %s."%('; '.join("%s (%s)"%(x,', '.join(sorted(pr[x]))) for x in both[:2])) if both else "// Name: no PDB atexit proc found for %s; the row keeps its oracle name."%n
    t='''// dynamic atexit destructor of %s -- destroys the static %s at exit (%s)
// Leaf: _$E2
// Retail: Fable.exe @ 0x%s, 10 bytes: %s (the `_$E2` the initializer row 0x%s registers with _atexit).
%s
//   The static: %s (0x%s), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x%s's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/%s"
'''%(n,n,ds,r.upper(),by,ini.upper(),nl,sy,d.upper(),ini.upper(),fs[ini][len('rebuild/src/compiled/'):])
    open(W+'/'+fs[r],'w').write(t)
    tp='rebuild/tests/'+fs[r][len('rebuild/src/compiled/'):-4]+'_test.cpp'; assert os.path.exists(W+'/'+tp)
    open(W+'/'+tp,'w').write('''// Behaviour model of the dynamic atexit destructor of %s (row 0x%s, _$E2): the static that the
// initializer 0x%s constructs is destroyed once by its atexit destructor. Self-contained model of the shape (the row object is the
// initializer's TU, an Option S thin row; its leaf bytes and relocations are graded against retail).
#include <cstdio>
static int g_destroyed = 0;
struct StaticStringModel { const char* text; StaticStringModel(const char* s) : text(s) { } ~StaticStringModel() { ++g_destroyed; text = 0; } };
static StaticStringModel g_static("x");
int main()
{
    int ok = (g_destroyed == 0 && g_static.text != 0);
    g_static.~StaticStringModel();                     // what `_$E2` does at exit: the destructor on the static, once
    ok = ok && g_destroyed == 1 && g_static.text == 0;
    std::printf(ok ? "AUTO_TINY_%s_TEST PASS\\n" : "AUTO_TINY_%s_TEST FAIL\\n");
    return ok ? 0 : 1;
}
'''%(n,r.upper(),ini.upper(),r,r))
    g=re.search(r'extern AutoTinyThunkTarget (\w+);',p)[1]
    sp.append((r,'?GlobalMethodTailThunk_%s@@YIXXZ'%r,'_$E2',r)); sp.append((r,'?%s@AutoTinyThunkTarget@@QAEXXZ'%old,ds,'0099b510' if w else '0099eae0')); sp.append((r,'?%s@@3UAutoTinyThunkTarget@@A'%g,sy,d))
    print(r,ini,n,'|',nl[:150],'|',flags(ini),'|',flags(r))
open(K+'/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(x)+'\n' for x in sp))
