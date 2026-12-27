"""mkreadme2.py KEEPFOLDER KIT "title" "body" : README_draft.md from intro.md, HAND.tsv, others.md, notes.md"""
import os,subprocess,re,sys
E=os.environ['KEEP']+'/'+sys.argv[1]+'/'; kit,title,body=sys.argv[2:5]; R=open(E+'rows.txt').read().split()
H=[l.rstrip('\n').split('\t') for l in open(E+'HAND.tsv')][1:]; X=lambda a:'0x'+a.upper()
def u(n):
    if n.startswith('_'): return n
    o=subprocess.run(['llvm-undname',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    o=re.sub(r'__thiscall |__fastcall |__cdecl |\b(class|struct|enum) ','',o); o=re.sub(r'`anonymous namespace\'|\?A0x\w+','(anonymous)',o); return o if len(o)<125 else o[:122]+'...'
rd=lambda f: open(E+f).read().rstrip() if os.path.exists(E+f) else ''
own=[h for h in H if h[0]==h[3] and h[1]!=h[2]]; cal=[h for h in H if h[0]!=h[3]]
T=['# %s: %s'%(kit,title),'','Built at BASE with `respell_batch.py prep / build --hand --headers` (edits: `logs/edits.patch`). No function byte changes.','',rd('intro.md').replace('%ROWS%',str(len(R))),'']
if own: T+=['## Own names','| row | name at HEAD | now |','|---|---|---|']+['| %s | `%s` | `%s` |'%(X(o),u(a),u(b)) for o,a,b,t in own]+['']
T+=['## Per line','| row | name at HEAD | now | Fable.exe |','|---|---|---|---|']+['| %s | `%s` | `%s` | %s |'%(X(o),u(a),u(b),X(t)) for o,a,b,t in cal]+['']
for f in ('others.md','notes.md'):
    if rd(f): T+=[rd(f),'']
T+=['## Landing','- Queue subject: `land: %s (%s)`'%(title,kit),'- Body: `%s`'%body]
open(E+'README_draft.md','w').write('\n'.join(T)+'\n'); print(len(T),'lines, own',len(own),'lines',len(cal))
