# fin_act.py: fills the sentences of readme_act.md (after readme_ctc.py C_ACTTAB_1)
import os,re; L=os.environ['L']
p=os.environ['L']+'/readme_act.md'; t=open(p).read()
W={'BASE_OBJECT':'the retail form of `CBaseObject`, the root class, with its virtual destructor','CCHARSTRING':'the shared `CCharString` in place of a local one','CCREATUREACTIONBASE':'the retail form of the base class, with its whole virtual list',
'CCREATUREACTIONBASE_ANIMCTOR':'declares the constructor 0x00693B30 and `GetRandomAnimFromName` 0x006924B0, which these rows call','CCREATUREACTIONBASE_COPYCTOR':'declares the copy constructor 0x0062EBC0, which these rows call','CCREATUREACTIONBASE_SOUNDCTOR':'declares the constructor 0x00693C70, which these rows call'}
for k,v in W.items(): t=t.replace('SWREASON_FABLE_RETAIL_'+k+'.',v+'.')
t=t.replace('short local class for x.','short local class for a creature action.')
a='**Effect, measured on the objects'; assert a in t
t=t.replace(a,'''**0x008F57F0**, the copy constructor of `CCreatureAction_DragonSwoop`, held a body of `Clone` only to make the compiler write the constructor. With the PDB declaration that body would be a second `Clone` beside the landed one, 0x008F57C0. A helper that is not retail's, in an anonymous namespace, copies one object in its place; it is never called.

**Destructor lines (5 rows: 0x008C9930 0x008CC5A0 0x008CF0F0 0x008CF190 0x00953A80, and 0x00916710).** The local class declared `virtual ~X();`, so its deleting destructor called a `~X` that Fable.exe does not have as a function. The line is gone; the compiler writes the destructor into the deleting destructor, as in Fable.exe.

'''.replace('(5 rows: 0x008C9930 0x008CC5A0 0x008CF0F0 0x008CF190 0x00953A80, and 0x00916710)','(6 rows: 0x008C9930 0x008CC5A0 0x008CF0F0 0x008CF190 0x00916710 0x00953A80)')+a,1)
t=t.replace('LEFTTEXT','''- 48 more rows of the list's actions are not in this kit.
  - 0x008AE2A0 0x00953D60 0x00977100: slot 0 names a deleting destructor whose landed function has another own name or other bytes.
  - 0x008B8260 0x008B8310: slot 12, `Initialise` 0x008B6520, is landed under a name of its own. 0x00953DF0: its new copy of `??_GCCreatureAction_DragonBurninateInto` would differ from 0x00953A40.
  - 0x00842370 0x008424F0 0x00842570 0x00842960 0x00842C70 0x008440C0 0x00865940 0x008ED650 0x00945410: with another editor at the moment.
  - 33 others: most tables still name functions that are landed under other names, so the names have to land first.''')
def rows_of(k): return re.search(r'Switch `FABLE_RETAIL_'+k+r'` in ((?:0x\w+ ?)+):',t)[1].strip()
bo=re.search(r'`engine/CBaseObject.h` is included in ((?:0x\w+ ?)+)\.',t)[1].strip()
ex=[('0x00693EF0','the constructor of `CCreatureActionBase` itself: its own local class gets the whole virtual list, no shared header'),('0x008F57F0','a helper in an anonymous namespace takes the place of a body of `Clone` (section 1)'),('0x008C9930 0x008CC5A0 0x008CF0F0 0x008CF190 0x00916710 0x00953A80','the line `virtual ~X();` goes (section 1)'),(bo,'the class stands directly on `CBaseObject`: `engine/CBaseObject.h`, not `engine/CCreatureActionBase.h`'),
(rows_of('CCREATUREACTIONBASE_COPYCTOR'),'a copy constructor: one switch more, `FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR`'),(rows_of('CCREATUREACTIONBASE_ANIMCTOR'),'one switch more, `FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR`'),(rows_of('CCREATUREACTIONBASE_SOUNDCTOR'),'one switch more, `FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR`'),(rows_of('CCHARSTRING'),'the shared `CCharString` in place of a local one')]
al=set(re.findall(r'0x[0-9A-F]{8}',' '.join(a for a,_ in ex))); nr=int(re.search(r'class tables of (\d+)',t)[1])
t=t.replace('## 1. What changes, and why',f'**Rows that are not the plain pattern.** The plain pattern is: the row\'s local class takes its base class from `engine/CCreatureActionBase.h` (two switches) and declares the virtual functions it has. {nr-len(al)} of the {nr} rows are that and nothing else. These {len(al)} have more (a row can stand in two lines):\n\n| Rows | What else |\n|---|---|\n'+'\n'.join(f'| {a} | {b} |' for a,b in ex)+'\n\n**Rows that only include a file this kit edits.** Four, each the deleting destructor of the same class: 0x0084AAC0 (includes 0x00843A80), 0x0087E5C0 (0x0087CDF0), 0x008D6140 (0x008D5020), 0x00953960 (0x00953BC0). They are not rows of the kit. Compiled with HEAD\'s text and with the kit\'s, their own function is the same; of the rest only the class table changes, it is complete now. None of them has a line in `datum_witnesses.tsv`, `einit_anchors.tsv` or `einit_thunks.tsv`.\n\n## 1. What changes, and why',1)
R2=[l.rstrip('\n').split('\t') for l in open(L+'/uc/act2.tsv')][1:]
sec='**Names still open: deleting destructors in slot 0.** The class tables of this kit name 23 deleting destructors whose landed function still has another own name (24 copies in 24 rows). Bytes and calls of every copy equal the landed function; only its name is open, so a link finds no home under the name of the slot. The class table proves each name. They are the next kit, C_ACTTAB_2.\n\n| Landed function | Own name at HEAD | Name in slot 0 | Rows of this kit |\n|---|---|---|---|\n'+'\n'.join('| 0x%s | `%s` | `%s` | %s |'%(r[0].upper(),r[1],r[2],' '.join('0x'+x.upper() for x in r[3].split())) for r in R2)+'\n\n'
if 'Names still open' not in t: i=t.index('## Landing'); t=t[:i]+sec+t[i:]
open(p,'w').write(t); print(sorted(set(re.findall(r'SWREASON\w+|LEFTTEXT| x\.',t))))
