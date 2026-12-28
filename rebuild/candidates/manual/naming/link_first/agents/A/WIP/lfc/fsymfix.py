# fsymfix.py : unwind rows that compile their parent's file take the parent's present name in self_symbols.tsv (as commit 9b7fad1e70). Prints what changed.
import subprocess,sys
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
o=subprocess.run(['python3','-I',S+'/oc/fsym/f.py'],capture_output=True,text=True).stdout.splitlines()
pairs={l.split()[0]:l.split()[1] for l in o if l.split()[2]=='same-file'}
p='rebuild/oracles/self_symbols.tsv'; b=open(p,'rb').read().split(b'\n')
sym={l.split(b'\t')[0].decode():l.split(b'\t')[1] for l in b if l.count(b'\t')>=3}; n=0
for i,l in enumerate(b):
    c=l.split(b'\t'); a=c[0].decode('latin1')
    if a in pairs and len(c)>=4: assert c[3].startswith(b'Unwind@'); c[1]=sym[pairs[a]]; b[i]=b'\t'.join(c); n+=1
open(p,'wb').write(b'\n'.join(b)); print('unwind rows corrected',n,'under',len(set(pairs.values())),'parents; other lines of f.py',len(o)-len(pairs))
