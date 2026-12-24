"""doc.py KEEPFOLDER KIT GROUPS "title" "subject": README_draft.md, LABELS.tsv, MANIFEST_RELABEL.tsv, MODEL.tsv of an RS6 calls kit from KIT.tsv, HAND.tsv and RS6's evidence"""
import csv,os,re,sys,subprocess,glob
K=os.environ['KEEP']+'/'+sys.argv[1]+'/'; kit,groups,title,subj=sys.argv[2:6]; csv.field_size_limit(10**9); S=os.environ['S']
rows=open(K+'rows.txt').read().split(); H=[l.split('\t') for l in open(K+'HAND.tsv').read().splitlines()[1:] if l.count('\t')>=3]
have={h[0] for h in H}; ST={l.split('\t')[0]:l.rstrip('\n').split('\t')[5] for l in open(K+kit+'.tsv') if l.split('\t')[2]=='self'}
cache={}
def dem(n):
    if n not in cache:
        o=subprocess.run(['llvm-undname',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]; o=re.sub(r'\b(public|private|protected): |\bvirtual |__thiscall |__fastcall |__cdecl |__stdcall |class |struct |enum ','',o); cache[n]=o
    return cache[n]
def short(o,n=150): return o if len(o)<=n else o[:n]+' ...'
ev={}
for r in csv.DictReader(open(S+'/research/RS6/EDITS.tsv',errors='replace'),delimiter='\t',quoting=3):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',r['file_or_row'])
    if m: ev[(m[1],r['new'])]=r['evidence']
T=['| row | name in the code at HEAD | now | Fable.exe | basis |','|---|---|---|---|---|']
for o,a,b,t in (h[:4] for h in H):
    e=ev.get((o,b),''); e=re.sub(r'; compiled:.*','',e); e=re.sub(r'edit \S+','',e).strip(' ;'); T.append('| 0x%s | `%s` | `%s` | 0x%s | %s |'%(o.upper(),short(dem(a)),short(dem(b)),t.upper(),e or 'RS6'))
open(K+'MODEL.tsv','w').write('row\twhy\n'+''.join('%s\tdeclaration only\n'%a for a in rows if a not in have and a not in ST))
mf={}
for l in open('rebuild/manifest/functions.tsv',errors='replace'):
    q=l.split('\t')
    if q[0] in ST: mf[q[0]]=(q[1],q[2])
def nm(s):
    if s.startswith('??R'): return re.sub(r'^.*? (?=[\w:<>, ]+::operator\(\))','',dem(s)).split('operator()')[0]+'operator()'
    o=re.sub(r'\(.*','',dem(s)); o=o.split(' ')[-1] if 'operator' not in o else re.sub(r'^.*? (?=[\w:<>]+::operator)','',o); return o
L=['address\tname\tevidence']; M=['address\tmodule\tname\tmanifest_name_now\tmanifest_module_now']
for a,s in sorted(ST.items()):
    n=nm(s); e=ev.get((a,s),'')[:60]; L.append('%s\t%s\t%s'%(a,n,'PDB name' if subprocess.run(['grep','-qF',s,'ghidra_out/egor_obj_functions.tsv','ghidra_out/fablewin_obj_functions.tsv']).returncode==0 else 'descriptive')); mo,_,nn=n.rpartition('::'); old=mf.get(a,('?','?'))
    if (nn,mo or '_global')!=old: M.append('\t'.join((a,mo or '_global',nn,old[0],old[1])))
open(K+'LABELS.tsv','w').write('\n'.join(L)+'\n'); open(K+'MANIFEST_RELABEL.tsv','w').write('\n'.join(M)+'\n')
hd=sorted(set(re.findall(r'(?m)^\+\+\+ b/(rebuild/include\S+)',open(K+'edits.patch',errors='replace').read()))) if os.path.exists(K+'edits.patch') else []
open(K+'README_draft.md','w').write('''# %s: %s

Built at BASE with `respell_batch.py prep / build --hand%s` (edits: `logs/edits.patch`). No function byte changes.

**Problem.** The code of these rows calls a landed function by a name that the function does not have: an invented name, or the right function with other parameter or return types. A linker finds no such function, or a stand-in that is bound to it by hand.

**Change.** %d rows of the research list RS6 (%s) use the name of the landed function now. For each line the place in Fable.exe was read: the call goes to the address in the table, and that address is the landed row with the new name. The class is declared by its shared header where one exists.
%s
| | |
|---|---|
| rows | %d |
| names corrected | %d |
| rows that change their own name | %d |

## Per line
%s

**Checks.** CHECKS

## Landing
- Queue subject: `%s`
- Body: `Name-risk work, list RS6. The callers use the name that the called function has in the landed sources. No function byte changes.`
'''%(kit,title,' --headers' if hd else '',len(rows),groups,('\n**Shared headers.** Declarations only, each under its own new switch: '+', '.join('`%s`'%os.path.basename(x) for x in hd)+'. Nothing else in them changes.\n') if hd else '',len(rows),len(H),len(ST),'\n'.join(T),subj)); print(len(T)-2,'lines',len(ST),'selfs',[x.split('\t')[0] for x in M[1:]],hd)
