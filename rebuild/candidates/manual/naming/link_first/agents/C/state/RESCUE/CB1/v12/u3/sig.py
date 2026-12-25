"""sig.py: for every overriding or new slot of ov.txt the mangled names bound to that address (self_symbols, reloc_bindings, // Leaf:), each marked by the PDB lists that hold it (R Ego_r, F FableWin, D Ego_d)"""
import os,re,subprocess,sys
sys.path.insert(0,os.environ['L']+'/v12/ui'); import ov
W=os.environ['W']; G=W+'/ghidra_out/'; N={}
def load(p,k):
    t=open(G+p,errors='replace').read()
    for s in set(re.findall(r'\?[^\s\t"]+@NUISystem@@[^\s\t"]*',t)): N.setdefault(s,set()).add(k)
load('egor_pdb_names.tsv','R'); load('fablewin_pdb_names.tsv','F'); load('egod_carved_names.tsv','D'); load('egod_pdb_names.tsv','D')
A={}
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and '@NUISystem@@' in q[0]: A.setdefault(q[1].lower(),[]).append(q[0])
for a,s in ov.S.items(): A.setdefault(a,[]).extend(s)
for l in subprocess.run("grep -rH '^// Leaf:' rebuild/src/compiled/00/5[2-5] rebuild/src/compiled/00/41 rebuild/src/compiled/00/53",shell=True,capture_output=True,text=True,cwd=W).stdout.splitlines():
    m=re.search(r'_([0-9a-f]{8})\.cpp:// Leaf: (\S+)',l)
    if m: A.setdefault(m[1],[]).append(m[2])
for l in open(os.environ['L']+'/v12/u3/ov.txt'):
    m=re.match(r'\s+(\d+) ([0-9a-f]{8}) (over|NEW)',l)
    if l.startswith('=='): c=l.split()[1].split('::')[1]; print(l.rstrip())
    elif not m: print(l.rstrip()[:60])
    elif m[1]!='0':
        s=sorted(set(A.get(m[2],[])),key=lambda x:(x not in N,x)); g=[x for x in s if x in N and '@%s@NUISystem@@'%c in x]
        print('%4s %s %s %s'%(m[1],m[2],m[3],'  '.join('%s[%s]'%(x,''.join(sorted(N[x]))) for x in g) if g else 'NOPDB '+'  '.join(x+('['+''.join(sorted(N[x]))+']' if x in N else '') for x in s[:3])))
