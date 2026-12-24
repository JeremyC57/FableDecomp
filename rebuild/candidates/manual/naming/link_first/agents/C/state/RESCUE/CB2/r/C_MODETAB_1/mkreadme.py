import re,collections
M='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_1/'
def rd(f):
    T=collections.defaultdict(dict)
    for l in open(M+f):
        q=l.split()
        if len(q)<5 or 'CMode' not in l: continue
        T[(q[1],q[2])][q[0]]=(int(q[3]),l)
    return T
new=rd('tab.txt'); rows=set(open(M+'in.txt').read().split())
S='/tmp/claude-0/s/912842151751/scratchpad/research/sweep/GROUPS2.tsv'; G={}
for l in open(S):
    q=l.rstrip('\n').split('\t')
    if q[2:3]==['MODE']: G[q[6]]=q
out=['| Table | Class | Slots in Fable.exe | Slots at HEAD | Slots now | Wrong slots now | Rows |','|---|---|---|---|---|---|---|']
n=0
for (nm,ad),R in sorted(new.items(),key=lambda x:x[0][1]):
    if 'CMode' not in nm: continue
    g=G.get(nm); assert g,nm; assert all(v[0]==12 for v in R.values()),nm; assert not any(re.search(r'\bBAD\b',v[1]) for v in R.values()),nm
    left=set(g[9].split(','))-rows; assert not left,(nm,left)
    n+=1; out.append('| 0x%s | %s | %s | %s | 12 | 0 | %s |'%(ad.upper(),re.sub(r'\?\?_7|@NCreatureMode@@6B@','',nm),g[7],g[8],' '.join('0x'+r.upper() for r in sorted(R))))
print(n,'tables',len(rows),'rows'); T='\n'.join(out)
SD='| Row | Name |\n|---|---|\n'+'\n'.join('| 0x%s | `%s` |'%(q[0].upper(),q[1].replace('??_E','??_G')) for q in (l.split() for l in open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/mode_sdd.tsv')))
TP=sorted({tuple(l.rstrip('\n').split('\t')) for g in ('b_pairs.tsv','pairs.tsv') if __import__('os').path.exists(M+g) for l in open(M+g) if '\t??_7' in l and l.split('\t')[1]!=l.split('\t')[2]})
TN='| Row | Table | Name before | Name now |\n|---|---|---|---|\n'+'\n'.join('| 0x%s | 0x%s | `%s` | `%s` |'%(q[0].upper(),q[3].upper(),q[1],q[2]) for q in TP) if TP else 'PAIRS?'
T=T.replace('| CModeSad | 13 |','| CModeSad | 12 (see below) |').replace('| CModeKnockedDown |  |  |','| CModeKnockedDown | 12 | 12, slot 4 wrong |'); assert 'see below' in T and 'slot 4 wrong' in T
open(M+'readme.txt','w').write(f'''[title]
{n} class tables of the creature modes get their whole list of functions
[intro]
Account C link-first kit, from A's list of wrong and short class tables (group MODE). No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** The constructors below wrote class tables that were too short: the local class, or the switches of the shared headers, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. All rows that hold one of these {n} tables are in this kit.

**Tables, slots before and after.** The length was read in Fable.exe: 12 slots each, up to the next word that is no code address.

{T}

A's list gives 13 slots for 0x01267720 (CModeSad). The word behind the twelfth is 0x00444153, the text "SAD" of the animation group, which happens to be a code address too. The class has twelve functions like all the others.

Slot 0 of each table is the class's deleting destructor. Its row is landed under a stand-in name (`..._CompositeScalarDeletingDestructor`), so the name of the slot has no home yet; the address and the body are right. The rows take their names in the kits for all deleting destructors. They are:

{SD}

**How.** The virtual functions of the mode base class stand behind switches of engine/CTCCreatureModeManager.h (FABLE_RETAIL_CMODEBASE_VIRTUALS) and engine/CModeStandBase.h (_ACTIVATE, _DEACTIVATE, _PASS22_VTABLE), which the rows now set, and each mode class declares the functions that it overrides. Names and order are those of Ego_r.pdb and FableWin.pdb, checked against the slots.

**Local classes replaced by shared headers.** 0x0073FF70 and 0x008AC3C0 take engine/NCreatureMode_CModeSitFloor.h, 0x007413C0 and 0x00868220 engine/NCreatureMode_CModeDrained.h. 0x00868220 uses the shared CThing and CTCCreatureModeManager too; the row wrote its own CThing before. 0x0093B1D0 keeps its local classes, because the order of its stack slots depends on them; the mode classes and the filter classes in it have the whole list of functions now. Its tables of CAnimFilterBase, CAnimFilterOfGroup and CAnimFilterAnyGroup had 2 slots in place of 3 and are whole now too.

**New headers** (one class each, used by more than one row): engine/NCreatureMode_CModeJackOfBladesDeath.h, _CModeHitByEpicSpell.h, _CModeCarryingGenericBox.h, _CModeChargeForcePush.h, _CModeScripted.h.

**Edited headers** (switches off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/NCreatureMode_CModeSitFloor.h | FABLE_RETAIL_NCREATUREMODE_CMODESITFLOOR_CTORS | the constructor with one argument, Filter with its type, no written destructor | 0x0073FF70 0x008AC3C0 |
| engine/NCreatureMode_CModeDrained.h | FABLE_RETAIL_NCREATUREMODE_CMODEDRAINED_CTORS | the constructor with one argument, no written destructor | 0x007413C0 0x00868220 |
| engine/NCreatureMode_CModeKnockedDown.h | FABLE_RETAIL_CMODEKNOCKEDDOWN_GETANIMFILTER | declares GetAnimFilter (slot 4) | 0x008664F0 |

**The deleting destructor of CAnimFilterBase** (0x0041CCE4, 29 bytes) is a size-optimised function in Fable.exe. The rows of this kit made a copy of 31 bytes, and their table 0x0122FFCC used it. They set FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27 of engine/CAnimFilterBase.h now, as the landed rows do that already have the right copy; 0x0093B1D0 has the same pragma on its local class. The copies are equal to 0x0041CCE4 now. In 0x0093B1D0 the class CModeSitFloor also loses its written destructor: Fable.exe has it inline in the deleting destructor 0x00740010, as an implicit one is.

**Names.** Five functions stand in these tables under a wrong or stand-in name and take the name of their slot, in both PDBs: 0x008D6860 and 0x008D6890 (CModeJackOfBladesDeath::OnActivate, OnDeactivate; the second was `vfunc_6`), 0x008D6A80 (CModeHitByEpicSpell::OnActivate), 0x0073FBD0 and 0x00741480 (IsAllowingPlayerSpecialMovementMoves of CModeCarryingGenericBox and CModeDrained).
**Table names that change in a row** (the rows named them otherwise before; the address is the same):

{TN}
[open]
- The class tables of the other mode classes follow in a second kit.
- 0x0093B1D0 still writes its classes locally.
[subject]
land: {n} creature-mode class tables have their whole list of functions
[body]
The constructors of these modes wrote class tables with one to five functions where Fable.exe has twelve. The shared mode headers now declare the whole list, and every row that holds one of the tables uses them. Five functions take the name of their slot. No function changes.
[checks]
CHECKS?
''')
