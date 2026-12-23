# flags_commit.py KDIR KIT : flags.tsv (address<TAB>flags; an old CompilerFlags entry is replaced) into build_candidates.ps1 as one throwaway commit; own clone only (push address no_push)
import re,sys,subprocess
K,N=sys.argv[1:3]; p='rebuild/build_candidates.ps1'
assert subprocess.run(['git','remote','get-url','--push','origin'],capture_output=True,text=True).stdout.strip()=='no_push'
b=open(p,newline='',encoding='utf-8').read(); nl='\r\n' if '\r\n' in b else '\n'
for l in open(K+'/flags.tsv').read().split('\n'):
    if not l: continue
    a,new,*cc=l.split('\t'); i=b.index("Address = '%s'"%a); j=b.index(nl+'    }',i); s=b[i:j]; s=re.sub(re.escape(nl)+r"\s*CompilerFlags = '[^']*'",'',s); b=b[:i]+s+nl+"        CompilerFlags = '%s'"%new+(nl+"        Compiler = '%s'"%cc[0] if cc else '')+b[j:]
open(p,'w',newline='',encoding='utf-8').write(b)
subprocess.run(['git','-c','user.name=b7','-c','user.email=b7@localhost','commit','-q','-m','THROWAWAY (never pushed): CompilerFlags of '+N,'--',p],check=True); print('flags commit ok')
