"""r2.readme.py KIT: README draft of a C_R2PLAIN kit; hand text in in/KIT/readme_items.py (TITLE PROBLEM ITEMS DIRECTION SIGS OPEN SUBJECT BODY)"""
import re,subprocess,sys,collections
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; K=sys.argv[1]; I=L+'in/'+K+'/'; d={}; exec(open(I+'readme_items.py').read(),d)
rows=open(I+'rows.txt').read().split(); n=len(rows)
rt=subprocess.run(['python3',L+'tools/mkrt.py',K],capture_output=True,text=True).stdout
g=collections.defaultdict(list); thin=[]
for l in subprocess.run(['python3',L+'tools/chgsum.py',K],capture_output=True,text=True).stdout.splitlines():
    r=l[:8]; m=re.search(r'\+inc (\S+)',l)
    if not m: continue
    h=[x for x in m[1].split(',') if x.startswith(('engine/','stlport/','fable_','libpk/','rebuild_'))]; t=[x for x in m[1].split(',') if 'src/compiled' in x]
    if t: thin.append((r,t[0][-12:-4]))
    elif h: g[', '.join(h)].append(r)
X=lambda r:'0x'+r.upper()
it=list(d['ITEMS'])
if thin: it.append('**Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:\n\n| Row | Unit |\n|---|---|\n'+''.join(f'| {X(a)} | {X(b)} |\n' for a,b in thin).rstrip('\n'))
if g: it.append(f'**{sum(map(len,g.values()))} rows use more shared headers**, {d.get('SW','with switches that exist already')}, in place of declarations of their own:\n\n| Headers | Rows |\n|---|---|\n'+''.join(f'| {h} | {len(v)}: {" ".join(map(X,v))} |\n' for h,v in sorted(g.items(),key=lambda z:-len(z[1]))).rstrip('\n'))
no=rt.count('no PDB; see')
t=f'''# {K}: {d['TITLE'].replace('NROWS',str(n))}

Account C kit (builder CB4), built from the edits of {d.get('SOURCE','reader R2 (sheet R2_PLAIN_'+K[-1]+')')}. Built at BASESHA. Gated at GATEDSHA. {d.get('HEADERS','No shared header changes.')}

**Problem.** {d['PROBLEM']}

**Not a plain rename.** In these rows more than the spelling of a name changes:

'''+'\n\n'.join(f'{i}. {x}' for i,x in enumerate(it,1))+f'''

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. {d['DIRECTION']}

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. {d['SIGS']}

**Rows ({n})**

{rt}
'''+(d.get('NOPDB','A name with "no PDB" is a function of STLport 4.6; the PDB builds use another STL. `DESCRIPTIVE.tsv` gives for each the element type and the caller that proves it.')+'\n\n' if no else '')+f'''**Own functions.** All {n} rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** {d['OPEN']}

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: {d['SUBJECT'].replace('NROWS',str(n))} ({K})`
- Body: `{d['BODY']}`
'''
open(L+f'r/{K}.draft.md','w').write(t); print(len(t),'bytes, items',len(it))
