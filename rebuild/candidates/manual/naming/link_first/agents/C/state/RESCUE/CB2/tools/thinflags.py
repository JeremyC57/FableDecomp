"""thinflags.py KIT.. : thin rows of r/KIT/e whose catalog CompilerFlags (HEAD + extra/KIT/CATALOG_EDITS.tsv) differ from those of the row they include"""
import re,sys,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'
t=open(S+'wt_cb2_g/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); C={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",t,re.S):
    k=dict(re.findall(r"(\w+) = '([^']*)'",b))
    if 'Address' in k: C[k['Address'].lower()]=k.get('CompilerFlags','')
for K in sys.argv[1:]:
    F=dict(C); p=L+'extra/%s/CATALOG_EDITS.tsv'%K; n=0; bad=0
    if os.path.exists(p):
        for l in open(p):
            q=l.rstrip('\n').split('\t')
            if len(q)>3 and q[1]=='CompilerFlags': F[q[0]]=q[3]
    for f in sorted(glob.glob(L+'r/%s/e/*.cpp'%K)):
        a=os.path.basename(f)[:-4]; m=re.search(r'^#include "\.\./src/compiled/\S*_([0-9a-f]{8})\.cpp"',open(f,encoding='latin1').read(),re.M)
        if m:
            n+=1
            if (F.get(a,'') or '/O2 /Oy /W3')!=(F.get(m[1],'') or '/O2 /Oy /W3'): bad+=1; print(K,a,repr(F.get(a,'')),'parent',m[1],repr(F.get(m[1],'')))
    print('THINFLAGS',K,'thin rows',n,'other flags',bad)
