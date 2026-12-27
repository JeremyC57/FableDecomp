"""defslots.py: own slots (0,18-24) of every DEF table of GROUPS2 whose landed home has another name than the PDB form -> r/defslots.tsv"""
import sys,re,collections
sys.argv=['vt.py']; L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
import importlib.util,io,contextlib
src=open(L+'r/vt.py').read()
g={'__name__':'vtlib'}
try: exec(compile(src,'vt','exec'),g)
except SystemExit: pass
rd=g['rd']; selfof=g['selfof']
W={18:'?Transfer@%s@@UAEXAAVCPersistContext@@@Z',19:'?Copy@%s@@UAEXPBVCDefClassBase@@@Z',20:'?GetSizeofClass@%s@@UAEKXZ',23:'?Validate@%s@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z',0:'??_G%s@@UAEPAXI@Z'}
PD=set()
for f in ('egor','fablewin'):
    for l in open(f'ghidra_out/{f}_pdb_names.tsv',errors='replace'): PD.add(l.rstrip('\n').split('\t')[-1])
import subprocess,os
F={os.path.basename(p)[-12:-4]:p for p in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()}
n=collections.Counter(); out=[]
for l in open('/tmp/claude-0/s/912842151751/scratchpad/research/sweep/GROUPS2.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[1]!='CB4' or q[2]!='DEF': continue
    c=q[6][4:q[6].index('@@6B')]; t=int(q[5],16)
    for s,w in W.items():
        a='%08x'%rd(t+4*s); want=w%c
        have=selfof.get(int(a,16))
        if have is None and a in F:
            m=re.search(r'^// Leaf: (\S+)',open(F[a]).read(),re.M); have=m.group(1) if m else 'NOLEAF'
        if have is None: st='UNLANDED'
        elif have==want: st='OK'
        elif s in (18,19,20,23) and want not in PD: st='notinPDB'
        else: st='WRONG'
        n[s,st]+=1
        if st in ('WRONG','UNLANDED'): out.append((q[0],c,q[5],s,a,have,want))
open(L+'r/defslots.tsv','w').write(''.join('\t'.join(map(str,o))+'\n' for o in out))
print(sorted(n.items()))
