"""sigdoc.py KEEPFOLDER KIT "title" "subject" "body": README_draft.md of a kit from KEEPFOLDER/text.md (Problem / Change paragraphs), KIT.tsv, HAND.tsv, edits.patch"""
import os,re,sys,subprocess
K=os.environ['KEEP']+'/'+sys.argv[1]+'/'; kit,title,subj,bod=sys.argv[2:6]
rows=open(K+'rows.txt').read().split(); H=[l.split('\t') for l in open(K+'HAND.tsv').read().splitlines()[1:] if l.count('\t')>=3]
ST={}
for l in open(K+(kit+'.tsv' if os.path.exists(K+kit+'.tsv') else 'KIT.tsv')):
    q=l.rstrip('\n').split('\t')
    if len(q)>5 and q[2]=='self': ST[q[0]]=q[5]
c={}
def dem(n):
    if n not in c:
        o=subprocess.run(['llvm-undname',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]; c[n]=re.sub(r'\b(public|private|protected): |\bvirtual |__thiscall |__fastcall |__cdecl |__stdcall |class |struct |enum ','',o)
    return c[n]
sh=lambda o,n=150: o if len(o)<=n else o[:n]+' ...'
pdb=open('ghidra_out/egor_obj_functions.tsv',errors='replace').read()+open('ghidra_out/fablewin_obj_functions.tsv',errors='replace').read()+open('ghidra_out/egor_pdb_names.tsv',errors='replace').read()+open('ghidra_out/fablewin_pdb_names.tsv',errors='replace').read()
self_=[h for h in H if h[0]==h[3]]; T=['| row | name in the code at HEAD | now | Fable.exe | basis |','|---|---|---|---|---|']
for o,a,b,t in (h[:4] for h in H):
    T.append('| 0x%s | `%s` | `%s` | 0x%s | %s |'%(o.upper(),sh(dem(a)),sh(dem(b)),t.upper(),('own name' if o==t else 'call')+(', PDB' if b in pdb else '')))
hd=sorted(set(re.findall(r'(?m)^\+\+\+ b/(rebuild/include\S+)',open(K+'edits.patch',errors='replace').read())))
open(K+'README_draft.md','w').write('''# %s: %s

Built at BASE with `respell_batch.py prep / build --hand%s` (edits: `logs/edits.patch`). No function byte changes.

%s
%s| | |
|---|---|
| rows | %d |
| rows that change their own name | %d |
| lines in the table | %d |

## Per line
%s

**Checks.** CHECKS

## Landing
- Queue subject: `%s`
- Body: `%s No function byte changes.`
'''%(kit,title,' --headers' if hd else '',open(K+'text.md').read().strip()+'\n',('**Shared headers.** Declarations only, each under its own new switch: '+', '.join('`%s`'%os.path.basename(x) for x in hd)+'. Nothing else in them changes.\n\n') if hd else '',len(rows),len(ST),len(H),'\n'.join(T),subj,bod))
print(len(rows),'rows',len(ST),'own names',len(H),'lines',len(hd),'headers')
