"""rdm.py: fills the tokens of the README of C_NMIX_24 that are known before the build -> readme_nmix24_v.md (fin.sh calls it); after the build it copies the logs of the controls into the kit"""
import os,re,shutil,glob
L='SCRATCH/lanes/CD2/';B=L+'x24/'; os.chdir(B); s=open(L+'readme_nmix24.md').read(); I='t/rebuild/include/engine/'; H={os.path.basename(p)[:-2] for p in glob.glob(I+'*.h')}; R=open('rows.txt').read().split(); assert f'{len(R)} changed rows' in s
def loc(D):
    n=0;w=set()
    for r in R:
        t=re.sub(r'//[^\n]*','',open(f'{D}/{r}.cpp',encoding='latin-1').read())
        k=sum(m[1] in H for m in re.finditer(r'^[ \t]*(?:template *<[^>]*> *)?(?:class|struct) (\w+)\s*(?::(?!:)[^;{]*)?\{',t,re.M)); n+=k; w|={r} if k else set()
    return n,len(w)
def put(k,v):
    global s
    assert s.count(k)==1,(k,s.count(k)); s=s.replace(k,v)
import subprocess; subprocess.run(['python3','loc.py'],check=True); put('LOCALTABLE',open('loc.md.txt').read().rstrip())
for x in ('\n'+open('readme_tok.txt').read()).split('\n== '):
    if x.strip(): k,v=x.split('\n',1); put(k.strip(),v.strip())
open(L+'readme_nmix24_v.md','w').write(s)
for d in(L+'../../codex_review/kits/C_NMIX_24/',L+'b/C_NMIX_24/'):
    if os.path.isdir(d): os.makedirs(d+'logs',exist_ok=True); [shutil.copy(B+x,d+'logs/'+x) for x in('ctl.log','ctls.log','miss.tsv','co.tsv','retail.tsv','marks.log','localdefs.txt','localdefs_head.txt','kitchkx.log','thin_a868.log','readers.log')]
print('rows',len(R),'tokens left',sorted(set(re.findall(r'\b[A-Z]{5,}\b',re.sub(r'`[^`]*`','',s)))))
