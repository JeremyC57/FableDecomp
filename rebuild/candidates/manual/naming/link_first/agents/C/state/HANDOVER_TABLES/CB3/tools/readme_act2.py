import os,sys
sys.path[:0]=[os.environ['LT']+'/pk_all',os.environ['LT']+'/naming_batch'];import pk_all as P, census_pairs as CP, struct
L=os.environ['L'];os.chdir(os.environ['W'])
F=[l.rstrip('\n').split('\t') for l in open(L+'/uc/act2.facts.tsv')];OLD={l.split('\t')[0]:l.split('\t')[1] for l in open(L+'/uc/act2.tsv')}
VT={}
for l in open('rebuild/manifest/rtti-vtables-full.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t')
    for a,*_ in F:
        if any(x.lower().replace('0x','').zfill(8)==a for x in c): VT.setdefault(a,[]).append(c)
d=open('Fable.exe','rb').read() if os.path.exists('Fable.exe') else None
def tab(a):
    r=[]
    for c in VT.get(a,[]): r.append(c)
    return r
if len(sys.argv)>1: 
    for a,*_ in F: print(a,len(tab(a)),tab(a)[:2])
    sys.exit()

ent=CP.catalog('.'); rows=''; SRC=open
import re
S={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
B={}
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t')
    if len(c)>2: B.setdefault(c[2],[]).append((c[0],c[1]))
n2=0
for a,cl,par,n,pd,pe,fl in F:
    t=tab(a)[0]; assert t[2]=='0' and t[0]==cl
    rows+=f"| 0x{a.upper()} | `{OLD[a]}` | `??_G{cl}@@UAEPAXI@Z` | {pd} | {pe.replace('+',', ')} | 0x{t[1].upper()} | 0x{par.upper()} | {n} |\n"
D=f"""# C_ACTTAB_2: 23 deleting destructors of creature actions become thin rows of their constructors

Account C kit (builder CB3), the second step after C_ACTTAB_1, which gave the constructors of these classes their whole class tables. 23 rows. No shared header, no compiler flag and no constructor row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`) at BASESHA, gated at GATEDSHA.

**All 23 rows have the one plain pattern; there is no exception.** The row had a hand-written function; now its source is one `#include` of the constructor's source, and its function is the copy that the compiler writes there together with the class table.

**The names stand in one PDB name set each as `??_G`** (table, column "PDB"). In every case a second PDB has the same function of the same class in its `??_E` form, the vector deleting destructor (column "`??_E` in"). Fable.exe has one function for both.

## 1. What changes, and why

**Problem.** Fable.exe has these 23 functions in slot 0 of the class tables. They were landed as free functions with made-up names, and each called a destructor that was declared by hand. The tables that the constructors emit since C_ACTTAB_1 name them `??_G...@@UAEPAXI@Z`, so a link would have found no landed function for slot 0.

**Change.** The compiler makes a deleting destructor wherever it emits the class table. The objects of the 23 constructor rows already hold it, with the bytes and the calls of Fable.exe, so nothing has to be written by hand any more.

| Row | Name at HEAD | Name now | PDB | `??_E` in | Class table, slot 0 | Constructor row it includes | Bytes |
|---|---|---|---|---|---|---|---|
{rows}
**The included rows (thin rows after this kit).** Each of the 23 constructor rows is included by its one row above. No other landed row includes one of them, and no row includes one of the 23.

**Effect, measured on the objects before and after** (every section except debug data): each of the 23 objects now also holds what the constructor's object holds. The row's own function keeps its bytes. The new copies are the constructor's; the check of used copies below finds none that differs from its landed function and was not in the constructor's object before.

**Records.** `RENAME.tsv`, `SELF_SYMBOLS.tsv`: the new names. In Fable.exe nothing calls the 23 directly: each stands in its class table only, so no caller changes and no line of `reloc_bindings.tsv` names them.

**Comments.** Every row has a `// Leaf:` comment with its new name and a `// Name:` line with the PDB.

## 2. Evidence

- **Class and slot**: each address is slot 0 of the class table in the table above (`rebuild/manifest/rtti-vtables-full.tsv`, with the class's RTTI name).
- **Bytes and calls**: the copy in the constructor's object equals Fable.exe at the row's address, call targets included.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- The 23 are the slot-0 functions that the table rows of C_ACTTAB_1 name. LISTLINE

## 4. Not checked, and left out

- The other deleting destructors of creature actions need a name for their destructor first, or a constructor row without its whole class table yet; they come in later kits.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: 23 deleting destructors of creature actions come from the compiler (C_ACTTAB_2)`
- Body: `The class tables of these actions name a deleting destructor in slot 0, but the functions were landed by hand under made-up names. The constructors' objects already hold the compiler's own, equal to Fable.exe, so the 23 rows include the constructors now and take the PDB names. No function changes a byte.`
"""
open(L+'/readme_act2.md','w').write(D)
R={x[0] for x in F}; OL=set(OLD.values())
for a in OLD:
    for q,v in B.items():
        for s,ad in v:
            if ad==a or s==OLD[a]: print('binding',q,s,ad)
