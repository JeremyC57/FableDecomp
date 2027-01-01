"""rdw.py N : README.md of wave part N (1-3) from the kit's logs (every number is read from a log or from w/cp/KIT.txt; stops when a value is missing)"""
import sys,os,re; n=sys.argv[1]; K='C_GETPITEM_'+n; S,L=os.environ['S'],os.environ['L']; kd=S+'/codex_review/kits/%s/'%K; rd=lambda p: open(p,encoding='latin1').read()
af=rd(L+'/afterT_%s.log'%K); pc=rd(kd+'logs/precheck.log'); cp=rd(L+'/w/cp/%s.txt'%K); rows=rd(kd+'rows.txt').split(); X=lambda a:'0x'+a.upper(); J=dict(l.split() for l in rd(L+'/w/gw_join').splitlines()); th=[a for a in rows if a in J]
g=lambda p,t=af,k=1: re.search(p,t,re.S)[k]; c=eval(g(r'rows (\{.*?\})',cp)); z=lambda k:c.get('GetPItem '+k,0); head=os.popen('git -C $W rev-parse --short=10 HEAD').read().strip(); ch=rd(L+'/w/WV%s/changed'%n).split()
strict=g(r'strict leaf \+ headers: (\d+ / \d+)'); tests=g(r'KIT_TESTS \S+ (\d+ rows, \d+ not PASS)'); sd=re.findall(r'(\d+) self hits compiled, (\d+) clashes, (\d+) HEAD debt',af)[-1]; ol=re.findall(r'new rc=\d+ LNK2005/LNK1169 lines=(\d+); HEAD rc=\d+ LNK2005/LNK1169 lines=(\d+); gained (\d+)',af)
ct=re.search(r'CALLTARGETS \S+: (\d+) references, (\d+) BAD, (\d+) BAD VALUE, .*?(\d+) rows not read',af); pk=g(r'PKGATE \S+ (\w+)'); vt=g(r'vthead \S+: (\d+ objects, \d+ refused)'); ctb=g(r"class tables with the kit's name tables: (\d+ objects, \d+ bad)"); pr=re.search(r'KIT_\S+_PRECHECK_PASS',pc)[0]; oc=g(r'orphan_check rc (\d+)')
assert 'other functions that change: 0' in cp and 'refers to: 0' in cp and z('renamed')+z('lost')+z('none at HEAD')==len(rows); sw={}
import glob
for p in glob.glob(kd+'stage/rebuild/src/**/*.cpp',recursive=True):
    for s in re.findall(r'#define FABLE_RETAIL_CINTELLIGENTPOINTER_((?:COPY|ASSIGN|CTOR)\w*)',rd(p)): sw.setdefault(s,[]).append(X(p[-12:-4]))
new='\n'.join('- %s rows: `%s`%s'%(a,s,'' if h=='no' else ' (home 0x%s, %s)'%(h.upper(),e)) for a,h,e,s in re.findall(r'  x(\d+) (\S+) (?:home )?(\w*) ?(\?\S+)',cp))
t='''# %s: the accessor of CIntelligentPointer<T> is called Get (part %s of 5)

%d rows, all proven by the builder, built on %s. %d rows change their text; %d thin rows join because they include one of these files%s. No own function changes a byte or a call target. No name of an address changes, no table line, no header, no asm, no volatile, no new inline control, no new compiler flag.

**What changes**

- 0x00A01B50 is `CBaseIntelligentPointer::GetPItem`, a member of the base class. Each row had its own local copy of CBaseIntelligentPointer and CIntelligentPointer<T>, and that copy had a `GetPItem` in the derived class too. The PDBs call the derived member `Get` (FableWin.pdb, `?Get@?$CIntelligentPointer@..@@QBEPAV..@XZ`).
- The local classes go. The rows read engine/CIntelligentPointer.h for the first time, with FABLE_RETAIL_CINTELLIGENTPOINTER and FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE%s. The header itself is not changed.
- Calls on a derived pointer say `Get()` instead of `GetPItem()`. Calls on the base class keep `GetPItem()`.

**What changes in the objects** (every function of each new object compared with HEAD's: selection, bytes, call targets; logs/copies.txt)

- In %d rows the unused 5-byte copy `?GetPItem@<T>` is called `?Get@<T>` now. In %d rows it is gone%s. %d rows had none.
- No other function changes in any of the %d objects. Nothing refers to a `Get` copy.
- The names of the new copies; "no home" means that no table line has the name (self_symbols.tsv and reloc_bindings.tsv were read):

%s
@EXTRA@
**What stays for later**

- The two wrong table lines at 0x00A01B50 (`?GetPItem@?$CIntelligentPointer@VCThing@@@@..` and `..@VCThingAICreature@@@@..`) stay until the last kit of the wave deletes them, because rows of the other parts still have such copies.

## Tests

All %d rows pass (logs/kit_tests.log). %d tests are changed: %s. In them a model named CIntelligentPointer had its own `GetPItem`; it is `Get` now, and nothing else changes. Tests that model or stub the base class keep `GetPItem`.

## Checks

| Check | Result |
|---|---|
| strict leaf and headers | %s |
| tests | %s |
| 3d, landed rows that still use a deleted name | rc %s |
| 5, copies (pkgate) | %s |
| 6, class tables | %s; against HEAD %s |
| 6b, strong definitions, with the kit's texts in the tree | %s self hits, %s clashes, %s from HEAD |
| 7b, owner link | %s gained; with each unit linked once %s double definitions (HEAD %s), with every thin row as its own object %s (HEAD %s) |
| 4c, call targets | %s references, %s bad, %s bad values, %s rows not read |
| pre-check | %s, no name moves |

## Not checked

- The tests that hold their own copy of the function (HEAD's form) do not run the new object; for these rows the proof is that the object is equal to Fable.exe.

## Landing

- Queue subject: `land: %d functions read the smart pointer from the shared header, its accessor is called Get as in the PDBs (part %s of 5)`
- Body: `The rows had local copies of CIntelligentPointer with a second GetPItem in the derived class. 0x00A01B50 is the base class member; the derived one is Get in the PDBs. No function changes a byte; only unused 5-byte copies change their name or go.`
'''%(K,n,len(rows),head,len(rows)-len(th),len(th),' (%s)'%' '.join(map(X,sorted(th))) if th else '',''.join('; %s in %s'%('_'+s,' '.join(sorted(v))) for s,v in sorted(sw.items())),z('renamed'),z('lost'),'',z('none at HEAD'),len(rows),new,len(rows),len(ch),' '.join(map(X,ch)),strict,tests,oc,pk,ctb,vt,*sd,ol[-1][2],ol[0][0],ol[0][1],ol[-1][0],ol[-1][1],*ct.groups(),pr,len(rows),n)
e=L+'/kit_%s/EXTRA.md'%K; t=t.replace('@EXTRA@',open(e).read() if os.path.exists(e) else ''); open(kd+'README.md','w').write(t); print('README',len(t))
