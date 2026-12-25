"""virt.py CLASS..: virtual functions of a class (decorated names of FableWin.pdb and Ego_r.pdb function lists) as declarations"""
import re,subprocess
G='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tt/act2/vt/ghidra_out/'; T={p:open(G+f).read() for p,f in (('F','fablewin_obj_functions.tsv'),('E','egor_obj_functions.tsv'))}
for p,f in (('F','FableWin.txt'),('E','Ego_r.txt')): T[p]+=open('/tmp/claude-0/s/912842151751/scratchpad/research/pdbnames/'+f,errors='replace').read()   # the object lists leave names out
def virt(c):
    d={}
    for p in T:
        for s in re.findall(r'(\?\w+@%s@@[UME][AB]E[^\s]+)'%c,T[p]): d.setdefault(s,'' ); d[s]+=p if p not in d[s] else ''
    out=[]
    for s in d:
        u=subprocess.run(['llvm-undname',s],capture_output=True,text=True).stdout.strip().split('\n')[-1]
        acc=u.split(':')[0]; x=re.sub(r'^\w+: virtual ','',u).replace('__thiscall ','').replace(c+'::','').replace('class ','').replace('struct ','').replace('(void)','()').replace(' *','* ').replace(' &','& ').replace('* )','*)').replace('  ',' ')
        x=re.sub(r' ?([*&]) (?=[,)])',r'\1',x); out.append((acc,x,s,d[s]))
    return out
if __name__=='__main__':
    import sys
    for c in sys.argv[1:]:
        print('##',c)
        for v in virt(c): print('  ',v[0],v[1],v[3])
