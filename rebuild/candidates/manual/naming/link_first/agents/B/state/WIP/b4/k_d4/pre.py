p='rebuild/build_candidates.ps1'; b=open(p,newline='',encoding='utf-8').read(); nl='\r\n' if '\r\n' in b else '\n'
for l in open('/opt/fable_lane/p9_b4/k_d4/CATALOG_EDITS.tsv').read().splitlines()[1:]:
    a,f,old,new=l.split('\t')
    if f!='CompilerFlags': continue
    i=b.index("Address = '%s'"%a); j=b.index(nl+'    }',i); s=b[i:j]; assert old=='-' and 'CompilerFlags' not in s; b=b[:i]+s+nl+"        CompilerFlags = '%s'"%new+b[j:]
open(p,'w',newline='',encoding='utf-8').write(b)
import subprocess   # own clone only (push address no_push): the builder takes the flags from a committed catalog; the kit carries them in CATALOG_EDITS.tsv
assert subprocess.run(['git','remote','get-url','--push','origin'],capture_output=True,text=True).stdout.strip()=='no_push'
subprocess.run(['git','-c','user.name=b4','-c','user.email=b4@localhost','commit','-q','-m','THROWAWAY (never pushed): CompilerFlags changes of B_DSHOW_2','--',p],check=True)
