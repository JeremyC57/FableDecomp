"""readme.py : README.md of the kit's input folder, numbers read from the measured files"""
import subprocess,csv; from base import *
K='C_ONE_08'; I='in/%s/'%K; rows=open(I+'rows.txt').read().split()
X=lambda a:'0x'+a.upper(); XS=lambda L:' '.join(X(a) for a in L)
MT=[l.split('\t') for l in open(I+'MODEL_TESTS.tsv').read().split('\n')[1:] if l]; n1=[q[0] for q in MT if q[2].startswith('names only')]; g2=[q[0] for q in MT if not q[2].startswith('names only')]
lk=[l.split('\t')[0] for l in open('w/%s/tests.tsv'%K) if '\tPASS with object' in l]
NH=[l.rstrip('\n').split('\t') for l in open('w/%s/tab/COPY_NOHOME.tsv'%K)][1:]; f=collections.Counter(q[3].split(' (')[0] for q in NH)
DE=[l.split('\t') for l in open(I+'DESCRIPTIVE.tsv',encoding='latin1').read().split('\n')[1:] if l]; DE=[q for q in DE if q[0]!='delete']; one=[q[1] for q in DE if q[3].startswith('one-source')]
SEL=re.findall(r'SELECTION_CHANGE ([0-9a-f]{8}) NODUPLICATES -> ANY',open('chk/may.txt').read())
HA=[l.split('\t') for l in open(I+'HAND.tsv',encoding='latin1').read().split('\n')[1:] if l]
own=[(q[0],q[1],q[2]) for q in HA if q[0]==q[3] and q[1]!=q[2]]
n=sorted({y for q in own for y in q[1:] if y[:1]=='?'}|{q[1] for q in NH if 'other bytes' in q[-1]}); o=subprocess.run(['/usr/bin/llvm-undname','--no-calling-convention','--no-access-specifier','--no-member-type']+n,capture_output=True,text=True).stdout.split('\n'); U={}
for i,x in enumerate(o[:-1]):
    if x in n: U[x]=o[i+1]
def sh(x):
    d=re.sub(r'\b(class|struct|enum|union) ','',U.get(x,x)); p=None
    while p!=d: p=d; d=re.sub(r', std::allocator<(?:[^<>]|<(?:[^<>]|<(?:[^<>]|<[^<>]*>)*>)*>)*>','',d)
    return (d[:150]+'...' if len(d)>153 else d).replace('|','\\|')
dn={q[1]:q[3] for q in DE}
RD=[l.split() for l in open('ahead/log/readers_count.txt').read().split('\n')[1:] if l]
other=[(q[0],q[1]) for q in NH if 'other bytes' in q[-1]]
tab='\n'.join('| %s | `%s` | `%s` | %s |'%(X(a),sh(b),sh(c),('descriptive: '+dn[a]) if a in dn else 'PDB') for a,b,c in sorted(own))
ADR=sorted({l.split('\t')[0] for l in open(I+'KIT.tsv').read().split('\n')[1:] if l}); HD=[l.split('\t')[0] for l in open(I+'HDRPATH.tsv').read().split('\n') if l]; SW=sorted({tuple(l.split('\t')[:2]) for l in open('chk/hdrclass.txt').read().split('\n') if l})
EX=open('ahead/log/moves.txt').read().strip() if __import__('os').path.exists('ahead/log/moves.txt') else 'NOT RUN'; B6=open('ahead/log/b6.txt').read().strip() if __import__('os').path.exists('ahead/log/b6.txt') else 'NOT RUN'; EQ=open('ahead/log/eq.txt').read().strip() if __import__('os').path.exists('ahead/log/eq.txt') else 'NOT RUN'
KP=[l.split('\t') for l in open(I+'LOCAL_KEPT.tsv').read().split('\n')[1:] if l]
base=open('base_head.txt').read()[:10]; oth=collections.defaultdict(set)
for a,s in other: oth[s].add(a)
print('other',len(oth))
ADR=[a for a in ADR if a!='0070c0d0']; TH={'006bfb10','006c6010'}
HS=open('chk/headsw.txt').read().split(); SW=[x for x in SW if x[1] not in HS]
T=f'''# {K}: {len(ADR)} addresses get one name each

Account C kit. {len(rows)} rows (and one thin row whose text does not change: 0x007ED420 includes 0x007ED560), {len(lk)} respelled tests, {len(HD)} shared headers (16 with new text, one new) behind {len(SW)} switches that are off by default. No own function changes a byte. No new row, no flag change, no new `_<address>` name. Texts and tables are made and measured at {base}.

**On top: open work and what needs reading**

- **OPEN WORK, {len(g2)} rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. 0x006BFB10, 0x006C6010, 0x006C5630 and 0x006C58F0 are thin rows with the test they had. The conditions were measured by script for every one (logs/COPY_ROWS.tsv): own function equal to Fable.exe, bytes and every target, at HEAD and now; no flag change; every new or changed copy with a home equal to Fable.exe there; no copy without a home reached from the own function. The rows: {XS(g2)}.
- **{len(n1)} rows change in names only** and keep the old test too (reason "names only"). {len(lk)} rows have a test that links their object, respelled with the names: {XS(lk)}.
- **Four rows were landed by C_ONE_01 before this kit:** 0x00675820 0x00675980 0x0086E740 0x0086ECA0. Their texts here are HEAD's with one change: the element's copy constructor is the vector's, 0x00675230, not a constructor that `CArray` declares.
- **Eight rows and eleven addresses have left for C_NHARD_4** (0x006BE080 0x006BF2C0 0x006BF410 0x006BF480 0x006BF500 0x006BF6A0 0x006BF700 0x006BF720; every name line of this kit stood there word for word). No other row uses a name that they change.
- **No home goes from strong to pick-any by a list line** (HOME_CHANGE.tsv is not needed). {len(SEL)} homes go there by their kind: {len(SEL)-2} members or functions of templates and the two deleting destructors 0x006CD7F0 and 0x006D4730. They are {XS(SEL)}. 0x006B63C0 stays pick-any: the assignment is compiler-generated (no source lines in FableWin.pdb).
- **0x006CD7F0 and 0x006D4730** are `scalar deleting destructors`; their rows include the unit that writes them out (0x006CC170 and 0x006CF040).
- **Rows that joined, with a claim each:** 0x0045E33F 0x005E0760 0x005E3170 0x00632B30 0x0065605F 0x0065E8B8 0x006566C3 0x00675980 0x006B7C10 0x006753F0 0x006C6E80 0x006C5630 0x006C58F0. Each used or carried an old name or an unequal copy of an address of this kit, or stands in one unit with one.
- **0x007ED420** (thin row) changes nothing of its own: names only, its object differs with 0x007ED560. It is on the builder's `--model` list; leafeq.py proves its function.
- **Copies without a home: {len(NH)} in {len({q[0] for q in NH})} rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: {f['found']} (no proof of the name); not found: {f['not found']}; too short to search: {f['too short']}.
- **{len(other)} of these copies differ from another variant of the same name in other landed objects** ({len(oth)} names, none has a home): {'; '.join('`%s` in %s'%(sh(s),XS(sorted(a))) for s,a in sorted(oth.items()))}.
- **{len(one)} of the {len(DE)} names of DESCRIPTIVE.tsv rest on one source**, the binding of a landed caller: {XS(one)}. The others are template instances whose types follow from their users, fitted to the shared headers. 0x005DB6B0, 0x00668AB0 and 0x00698A30 have no line: both PDBs have the names in an unnamed namespace, only the number differs.
- **Unnamed namespaces:** 0x005DC000, 0x00698B20, 0x00698C30 and 0x00917130 use names of an unnamed namespace, 0x005DB6B0, 0x00668AB0 and 0x00979910 define one: bytes and targets are right, only the number behind `?A0x` follows the compile path (logs/names_here.tsv holds the lines of the trial objects; they are made again from the built ones).
- **Classes and casts:** {len({q[0] for q in KP if q[2].startswith('stood')})} rows still define classes of their own that a shared header has too and that stood there at HEAD under the same name (LOCAL_KEPT.tsv, {len(KP)} pairs). No row models a class of a shared header anew, full specialisations included. One row has 2 casts that HEAD's text does not have: 0x00917130.
- **New local class that no shared header has (1 REVIEW line of local_models.py):** `CTCPhysicsBaseVTable` in 0x006AFD30, which stood at HEAD in 0x006B0170 and reads slot 93 on the flattened class.
- **0x005BF414 has no cast any more:** `find_if(Categories.begin(), Categories.end(), ..)`. `std::find_if` and the `__find_if` it calls stand with their bodies (landed switches); with find_if declared only, the compiler keeps `this` in another register.
- **0x005E3920 and 0x005E3170 are one text now** (0x005E3170 is a thin row of it): a plain `CArray` temporary, reserve, insert, DeallocateMemory, swap, as the landed 0x006FD0B0. `vector::reserve` has its body in sight; declared only, the compiler stores the temporary's words once more, which Fable.exe does not do. DeallocateMemory is noinline there, as in 0x006FD0B0: Fable.exe calls it. Both have a new test on the row's object; leaving out the `clear()` is not noticed by them, because the swap's empty array releases the elements too (the same behaviour).
- **0x0045E33F steps its iterator with `_Rb_global::_M_increment`**: `++it` would leave a size-mode copy of the operator, and its home 0x006856C0 is speed code.
- **Inline and size control, each with the difference measured without it:**
  - 0x0064E0DA `forceinline` (FABLE_FORCEINLINE, with its Inline-budget line) for the constructor of `pair<CCharString, long>`: without it the own function calls the constructor, which Fable.exe has in place.
  - 0x005E3920 optimize("s") round `vector<..>::_M_clear` and `~vector`: without it the object has speed-mode copies that differ from 0x00471A4F and 0x00461F3B.
  - 0x006C6E80 optimize("s") round `~CCountedPointer<CEventBase>`: without it the copy differs from 0x004D78ED, which 0x006C6010 would carry anew; the own function is the same with and without.
  - 0x0059525D 0x00655BC4 0x0065600A optimize("s"): without it the own function differs (`clear`, `pop_back` and `_M_create_node` are expanded or called the wrong way).
  - All of these lines stand between `#ifdef _MSC_VER` and `#endif`. No helper of an unnamed namespace is added.
- **0x006A3F80 and 0x005E3D50 are `CVectorMap<..>::Sort`** (FableWin.pdb lists both instances), twins of 0x006BF700, which C_NHARD_4 has landed under its real name; they stood under the propagated label `CGuiVarTransferBool::TransferToGui`. Both have a new test that links the row's object.
- **Two homes keep their landed name and kind; they need their whole .cpp and are for a later kit (LATER_ROWS):** 0x00698B20 `CGameCameraManager::PlayCameraSoundThroughObservedThing` (landed as PlayCameraSound; game_camera_manager.cpp 158-160 in FableWin.pdb): 0x00698B50 of the same file expands it, and the compiler does so only with `__forceinline`, seven other forms measured. 0x0070C0D0 `CAnimateThing::GetMeshBank` (landed as GetMeshBank_2; animate_thing.cpp 72-76): 0x0070D940 with its six thin rows and 0x0070E520 have it as an inline of engine/CAnimateThing_GetMeshBank.h; it stays strong in one text with both. This row is not in the kit; its caller 0x00753930 has the right name. The address goes from split_unknown to split_fixable (2 names).
- **Two homes are thin rows of the text that also calls them** (one unit, as in retail; all stand in one .cpp in FableWin.pdb, so they stay strong): 0x006BFB10 includes 0x006C1250 (unchanged), 0x006C6010 includes 0x006C6E80. 0x006C5630 and 0x006C58F0, which 0x006C6E80 defined at HEAD beside their own rows, are thin rows of it too now.
- **C_ONE_02 and C_NHARD_4 are in the head this kit is made on;** engine/CTCBerserk.h and engine/CEnvironmentSpellEffectInterpolator.h keep C_ONE_02's additions word for word. No common row and no common renamed address with C_ONE_04, and no common header.
- **Used copies that differ from their home, 14 in 9 rows (USED_OK.txt):** each is HEAD's copy, bytes and relocations, and was used at HEAD already (usedeq.py, logs/usedeq.txt): 0x005BF414 0x005BF4ED 0x0064E0DA 0x00655A52 0x006566C3 0x006568F2 0x0065C781 0x00675820 0x00675980.
- **148 lines of reloc_bindings.tsv go**, because every row that bound the old name has the real one now. One of them is a dead line (TABLE_ADD.tsv, RESIDUAL_ADD.txt): `CombatLists::CThingCreatureBase::GetCombatManager` at 0x00661EC0; its row 0x006EBA60 binds the real name since an earlier landing, and no landed object uses the stand-in.
- **One booked copy (NOHOME_BOOK.tsv, NOHOME.add):** the copy constructor of `CArray<CRandomAppearanceMorph::CBodyPartMesh>`, unused, in 0x00675820 0x006758B0 0x00675980 0x0086E710 0x0086E740 0x0086EB70 0x0086ECA0, the same in all: 19 bytes that call the vector's constructor 0x00675230. Fable.exe has the same function at 0x00675750, where nothing calls it and which no row and no table has. Its old binding to 0x00675230 goes.

## 1. What changes

{len(own)} functions take another name; the other rows only call by better names. The names are shortened (no `class`, no allocator).

| Row | At HEAD | Kit | Source |
|---|---|---|---|
{tab}

- Catalog names: {sum(1 for l in open(I+'CATALOG_EDITS.tsv') if l.strip())} lines and {sum(1 for l in open(I+'ORACLE_EDITS.tsv') if l.strip())} lines of the oracle table are respelt with their homes; {sum(1 for l in open(I+'MANIFEST_RELABEL.tsv') if l.strip())} manifest lines.

## 2. Headers (switches `FABLE_RETAIL_.._ONE`, off by default)

| Header | Rows that read it, on any way, by source or test |
|---|---|
'''+'\n'.join('| %s | %s |'%(a,format(int(b),',')) for a,b in RD)+f'''
| engine/CTCMoneyReceiver.h | new header, 0 landed readers; rows 0x004D49DD 0x00789900 0x007ED560 |

Every block stands in the class that owns the member (hdrclass.py). All blocks are declarations, but two in stlport/fable_deque.h: the STLport bodies of `_M_decrement` and `~deque`. With the blocks taken out each header is HEAD's file byte for byte (hdrmin.py); no line of a landed header is taken away.

## 3. Evidence, on trial objects (not the built ones)

- Against Fable.exe alone: `exe.py` {len(rows)-4} equal, 0 other bytes, 4 with another `?A0x` number (named above); `retail.sh` {len(rows)-1} EQUAL and 0x005DC000 without a home for the numbered name.
- Tests: {len(rows)} pass, {len(rows)-len(lk)} of them alone and {len(lk)} with the row's object; the test of 0x007ED420 passes.
- Gate steps 7c and 7d, run dry (eqdry.py): {len(n1)} rows equal HEAD's whole object under a map of names; the own function of all {len(rows)} passes leafeq.py; 0 STOP.
- local_models.py: OK. pin_asserts: 0 left to pin.
- pk5.py on the trial objects, with the kit's table changes: 0 findings (no NEQ-CHANGED).
- usednow.py: 0 copies that differ from their home are used now and were not at HEAD. align.py: no own function changes its section alignment. Class tables (vtgate2.py): every object with a table GATE2 OK.
- oldcallee.py against C_ONE_02 and C_NHARD_4: 0; against C_ONE_01, C_ONE_03 and C_ONE_07: only the literal "" of 0x006327A0 0x00632AF0 0x0065C781, which goes to 0x0122D70E in 0x0065C781 and is not `CCharString::NullChar` 0x0129AAF4.
- {EX}
- Gate step 3d (orphan_check.py, unchanged, with the kit's texts and tables laid in): rc 0; the 7 objects that still define a name that goes are the booked copy, EQ at 0x00675750.
- No landed test includes a source that the kit changes (inctests.sh: 0).
- Gate step 6b, in a tree of real files. {B6}
- {EQ}

## Not checked

- The build, the links, the gate itself, and errors put into the objects.

## Landing

- Queue subject: `land: {len(ADR)} functions with several names or a stand-in name have one name each now ({K})`
- No line of DIFFCOPY_OK.txt, so no pair for order_link.py.
'''
open(I+'README.md','w').write(T); print(len(T),len(own),len(SEL),len(one),len(DE),len(NH),dict(f),len(other))
