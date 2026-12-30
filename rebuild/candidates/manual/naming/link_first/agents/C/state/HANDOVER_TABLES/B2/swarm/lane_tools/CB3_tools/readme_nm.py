# readme_nm.py BASE: README of C_SCRIPTNAMES_1 from the built kit
import os,re,csv,subprocess,sys
L=os.environ['L'];K='C_SCRIPTNAMES_1';D=os.environ['KITS']+'/'+K; W=os.environ['W']; os.chdir(W); B=sys.argv[1]
R=[l.split('\t') for l in open(L+'/g00/rows.tsv').read().splitlines() if l]; 
def dem(n):
    m=re.match(r'\?\?_G(\S+?)@@UAEPAXI@Z',n)
    if m: return '::'.join(m.group(1).split('@')[::-1])+"::`scalar deleting destructor'"
    m=re.match(r'\?(\w+)@(\S+?)@@[A-Z]+',n); return '::'.join(m.group(2).split('@')[::-1])+'::'+m.group(1)
files=[l.split('\t') for l in open(D+'/FILES.tsv').read().splitlines()[1:]]; H=[f for f in files if f[0].startswith('rebuild/include')]
rows=sorted(set(open(D+'/rows.txt').read().split())); own={r[0] for r in R}; V2=['00d73220','00e54310','00e5f240','00e5f640','00e5f880']; ext=[r for r in rows if r not in own and r not in V2]
s6={}; 
for l in open(f'{L}/{K}.step6.txt').read().splitlines():
    m=re.match(r'(00[0-9a-f]{6}) (\w+)',l)
    if m: s6.setdefault(m.group(2),[]).append(m.group(1))
nh=[l.split('\t') for l in open(D+'/NOHOME_BOOK.tsv').read().splitlines()[1:]] if os.path.exists(D+'/NOHOME_BOOK.tsv') else []
def mac(f):
    q=subprocess.run(['git','show',f'{B}:{f}'],capture_output=True,text=True).stdout; n=open(f'{D}/stage/{f}',errors='replace').read(); g=lambda t:set(re.findall(r'#\s*ifdef\s+(FABLE_RETAIL_\w+)',t)); return sorted(g(n)-g(q))
use=lambda m:[a for a,*_ in R if m in open(f'{L}/g00/src/{a}.cpp').read()]+(['00e54310'] if m.startswith('FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_') and not m.endswith('EMIT_VFTABLE') else [])
o=[]; w=o.append
w(f'# {K}: {len(R)} functions of script entities get their retail names and the shared class headers\n')
w(f'Account C kit (builder CB3), from account A\'s research (`name_risk/research/RS1`, group G00_NAMES). {len(R)} rows; {len(H)} shared headers get opt-ins that are off by default (one of them is new). No own function changes its bytes. Five constructor rows of the same classes join, so that every copy of a new name equals the function that has it.')
w(f'Built with `respell_batch.py prep / build` (`--hand`, `--headers`). Built at {B}, on one local throwaway commit that held only the new header `engine/CQ_HeroSoulsMotherScript.h` (the builder takes no new header; the commit was never pushed and is dropped; pre-check, tests and gate run on plain FullDecomp, `FILES.tsv` adds the header). Gated at GATEDSHA (gated at GATEDSHA).\n'.replace('Gated at GATEDSHA (gated at GATEDSHA)','It is gated at GATEDSHA'))
w('## 1. What changes, and why\n')
w('**Problem.** These rows were landed under made-up names, as functions of a small local class (`CClass_00cfcb20::DecrementThrough_00cfcb20`) or under the name of an unrelated class with the same bytes (`CThingSwitch`, `CEngineSubPrimitiveText`, `CLandscapeBackgroundPatch`). '
  'In Fable.exe each of them is a slot of the class table of a script entity, and both PDBs have its name. The rows whose class tables name the real functions (RS1 groups G05, 100 rows) wait for these homes.\n')
w('| Row | Old name | Retail name | What it is |\n|---|---|---|---|')
for a,ol,n in sorted(R): w(f"| 0x{a.upper()} | `{ol}` | `{n}` | {dem(n)} |")
w('\n**Edit.** Each row now includes the shared header of its script and defines the member function there; the local class is gone. The statements are the old ones with the PDB\'s member names. The deleting destructors come from the compiler: the row makes one object through a constructor that exists only for this, so that the unit '
  'emits the class table and with it the destructor (the form of the landed 0x00CEF9A0); the text says that this constructor is not retail\'s.\n')
w('**Headers** (all add-only, off by default):\n\n| Header | Opt-in | Used by |\n|---|---|---|')
for f in H:
    n=os.path.basename(f[0])
    if f[4]=='add': w(f'| `{n}` | new file; members of the PDB at retail\'s offsets, sizes checked (0x6c, entity 0x2c) | {" ".join("0x"+a.upper() for a in own if n in open(f"{L}/g00/src/{a}.cpp").read())} |')
    else:
        for m in mac(f[0]): w(f'| `{n}` | `{m}` | {" ".join("0x"+a.upper() for a in use(m))} |')
w('\nEach opt-in is one of three kinds: the PDB\'s nested class with its real members and virtual functions in table order and a size check; virtual functions that the header\'s class did not declare yet; or the constructor for the class table. '
  'In `CV_BookCollectingScript.h` the opt-in also gives the two `vector<bool>` members the size they have in retail (12 bytes; the header holds the 20 bytes of the PDB build), so the class is 0xB8 bytes, as the landed 0x00E57A50 allocates it.\n')
w('**Five constructor rows** (0x00D73220 0x00E54310 0x00E5F240 0x00E5F640 0x00E5F880; version 2 of the kit). They construct the entities and the script whose deleting destructors get their names here, and each holds a copy of that deleting destructor, in slot 0 of the class table it stores. '
  'Their local class had a vector without a destructor, so the copy did not destroy the vector (30 bytes for 40, in 0x00E54310 48 for 30) and differed from the function that now has the name.\n')
w('- 0x00D73220 0x00E5F240 0x00E5F640 0x00E5F880: the local `std::vector` declares its destructor, which Fable.exe has out of line for `CScriptThing` at 0x008AC970. One line per row; the rest of the local template stays.')
w('- 0x00E54310: the local class goes; the row uses the shared `engine/CV_BookCollectingScript.h` with its virtual functions, members and vectors, and defines the constructor there (opt-in `FABLE_RETAIL_CV_BOOKCOLLECTINGSCRIPT_CTOR`, a declaration).')
w('- After the edit each of the five copies has the bytes and the calls of its home (compared with Fable.exe at 0x00D732C0 0x00E57A80 0x00E5FCB0 0x00E5FCE0 0x00E5FD10), and the constructors keep their bytes.\n')
w('## 2. Evidence\n')
w('- Names: slot of the class table in Fable.exe and the function\'s name in both PDBs (Ego_r and FableWin), row by row in RS1 `EDITS.tsv`, group G00_NAMES.')
w('- The builder compared each function with the landed one: bytes equal (`LEAFEQ.tsv`).')
w(f'- Headers: every landed row that includes one of them was preprocessed before and after (gate step 4b). {"No row outside the kit changes." if not ext else "Rows outside the list that changed: "+" ".join("0x"+x.upper() for x in ext)}')
w('- Class tables, read from Fable.exe by gate step 6: '+', '.join(f'{len(v)} {k}' for k,v in s6.items())+'.')
if nh: w('- `NOHOME_BOOK.tsv` books copies at their retail address, compared there with Fable.exe by gate step 5: '+'; '.join(f'`{q[0]}` at 0x{q[1].split(":")[-1].upper()}' for q in nh)+'.')
w('- Behaviour tests: `logs/kit_tests.log`: '+open(D+'/logs/kit_tests.log').read().splitlines()[-1]+'.\n')
w('## 3. Counts by list entry\n'); w(f'- RS1, G00_NAMES: {len(R)} of 112 names closed.\n')
w('## 4. Not checked, and left out\n')
w('- 0x00D907B0 and 0x00D90B30 (James and the nymph in the Hobbe cave) are not in the kit. Their natural text does not give the bytes with any flag tried (`LEFT.tsv` lists the range and the nearest result: the first exit stays a call where Fable.exe expands it). Two `inline_depth` regions do give them, but then the row\'s copy of `??_GCIsThingAlive` is one byte longer than 0x00CDF160, and today it is equal. They come later.\n- 0x00E1BC70 and 0x00EF3F00 (`Main` of the screamer point and of the leader) are not in the kit. Their natural text gives the bytes only with `/d2inlT62` (61 to 63). With that flag the compiler no longer expands `~CScriptThing` in the row\'s own copy of `??_GCScriptThing`: 30 bytes with a call against the 87 bytes of the home 0x004AB170. The copy would be new, so the builder refuses it. From 64 on the copy is equal to the home, but the function itself is not (741 bytes for 751, 544 for 547).\n- 0x00D8F6D0, 0x00E02950, 0x00E0D6A0 wait for names of other rows.\n- Most of the behaviour tests hold a model of their own of the function; they were not changed.\n')
w('## Landing'); w(f'- Queue subject: `land: {len(R)} script entity functions get their retail names and the shared class headers ({K})`')
w(f'- Body: `Name-risk work, account C with the research of account A (RS1 G00_NAMES). OnPredicateFail, Init, Main and deleting destructors of script entities stood under made-up names over local classes. They are now members of the shared script headers, named as in both PDBs. {len(H)} headers get opt-ins, off by default, one header is new. Five constructor rows of the same classes get the destructor of a member, so every copy of a new name is equal to its function. Bytes unchanged.`')
open(D+'/README.md','w').write('\n'.join(o)+'\n'); print('README',len(rows),'rows',len(ext),'outside',len(H),'headers')
