# readme_ed.py: README drafts of C_DEL3_1 and C_THIN3_1 (nv/ed/*.facts; class facts from ED1's proof, checked again)
import os,re,subprocess
L=os.environ['L']; os.chdir(os.environ['W']); X=lambda a:'0x'+a.upper()
def F(k): return [l.rstrip('\n').split('\t') for l in open(f'{L}/nv/ed/{k}.facts')]
def T(k,rows):
    o=['| Row | Name at HEAD | Name now | PDB | `??_E` in | Included row |','|---|---|---|---|---|---|']
    for a,p,pd,pe,cs,nt,old,new in rows: o.append(f'| {X(a)} | `{old}` | `{new}` | {pd.replace("+",", ")} | {pe.replace("+",", ")} | {X(p)} |')
    return '\n'.join(o)
COMMON="""- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE."""
R=open(L+'/nv/ed/proof_del3.md').read()
D=F('C_DEL3_1'); one=[X(a) for a,p,pd,pe,*_ in D if len({*pd.split('+'),*pe.split('+')}-{'-'})==1]
open(L+'/readme_del3.md','w').write(f"""# C_DEL3_1: twelve constructors with their whole class table, twelve deleting destructors and six destructors under their class's name

Account C kit (builder CB3), from the draft DEL_3 of A's editor ED1, cut again on today's text. 30 rows: 12 constructors change their text, 18 rows become thin rows of them. No shared header and no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`) at BASESHA, gated at GATEDSHA.JOINED

**1. The homes 0x0066C2F0 0x006CA760 0x007B2720 0x009005EC 0x0090190F 0x00903456 go from strong to pick-any** (`HOME_CHANGE.tsv`): the destructors of six classes. The original compiler wrote them, so they are pick-any functions there too. All outside objects are identical: no landed object outside the kit holds a function under one of the six names. The conditions of `EXTRA_RULES.md` (2026-12-19) hold for each: the type records of Ego_r.pdb and of FableWin.pdb both flag the destructor as compiler-generated; the bytes store no class table of the class itself; the implicit form gives the bytes and the calls of Fable.exe; the name is a PDB name.

**2. 0x007FEC60 (`CTCUserActionPointBase`) keeps a declared destructor, although both PDBs flag it as compiler-generated.** Its landed function 0x004DDF6F stands in a file compiled for size and has 47 bytes. With the implicit form the constructor's object makes a copy with 51 bytes (first difference at +0x11: `add esp,4` for `pop ecx`), and the deleting destructor would use that copy. With the declaration it calls 0x004DDF6F, as 0x007FEFA0 does in Fable.exe.

**3. Three constructors get a size switch between two pragma lines: 0x0090059C 0x009018B8 0x00903177** (`#pragma optimize("s", on)` before the code, `#pragma optimize("", on)` at the end), and 0x00457A83 gets the first line only. Their deleting destructors end in `pop ecx` in Fable.exe, so these files were compiled for size. VC7.1 compiles template members with the setting at the end of the file; the last line keeps the copies of `CIntelligentPointer`'s deleting destructors as they are at HEAD.

**4. 0x007DDF90 also loses a hand-written vector class.** It called `vector<C3DVector>::resize` (0x0075C040) by the name `?resize@CVector3D@@QAEXIABVC3DVector@@@Z`; now it uses the shared `std::vector` and calls it by its landed name. Same bytes.

**5. Names in one PDB only:** {', '.join(one) or 'none'}.

## 1. Problem and change

**Problem.** The twelve constructors had class models with one or no virtual function and with members that have no destructor. The class table in their objects was short, and the deleting destructor beside it called the base class's destructor: an object destroyed through it would keep its own members. The landed deleting destructors stood in files of their own as free functions with made-up names, and six destructors were named after their address.

**Constructors (12).** Each class lists all virtual functions as FableWin.pdb's class record has them. Eleven no longer declare a destructor: the class gets the members that have one (`CIntelligentPointer`, `CDefPointer`, `CCharString`, vectors, lists), and the compiler makes the class's own. These copies equal the landed destructors in bytes and call targets: 0x00457AE4, 0x0066C2F0, 0x006866F0, 0x006CA760, 0x00785D80, 0x0079A4D0, 0x007B2720, 0x007DE440, 0x009005EC, 0x0090190F, 0x00903456. The twelfth is 0x007FEC60, see 2 above. No constructor changes a byte.

**Thin rows (18).** The source of each is one `#include` of the constructor's source; the function is the copy that the compiler writes there.

{T('C_DEL3_1',[r for r in D if r[1]!='-'])}

**Effect, measured on the objects before and after** (every section except debug data): EFFECT

**Records.** `RENAME.tsv`, `SELF_SYMBOLS.tsv`: the new names. In Fable.exe each of the twelve deleting destructors stands in its class table only, and each of the six destructors has one direct caller, the deleting destructor of its class. All of them are in this kit, so no other caller changes.

**Comments.** Every thin row has a `// Leaf:` comment with its new name.

## 2. Evidence

**Class of each address.** Read in Fable.exe: the class table that the constructor stores, the class name in front of that table (RTTI), slot 0 of the table, the function that slot 0 calls, and the member offsets that this function uses before it goes to the base class's destructor (0x00686830 `~CTCBase`, 0x008FD288 `~CAIStateGroupBase`, 0x00430300 `~CParentDefClassBase`).

{R}
**Copies of the deleting destructors.** A class table names each of the twelve, so they count as used. The search over all landed objects found each in one object only, that of its constructor, and it equals Fable.exe there, the called destructor included.

{COMMON}

## 3. Counts by list entry

- The kit takes all 30 rows of ED1's DEL_3. The twelve deleting destructors stand in `name_risk/research/editors/ROWS_TABLES_B.tsv` or in list RS2.

## 4. Not checked, and left out

- Copies that differ and that nothing uses in the object of 0x00684420, both at HEAD too: `COpinionSet::COpinionSet` (0x004538EB) and the `_List_base<COpinionTransientOffset>` constructor (0x00450D90). Both are expanded in the constructor, as in Fable.exe.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: twelve constructors with their whole class table, their deleting destructors and six named destructors (C_DEL3_1)`
- Body: `The deleting destructors in the objects of these constructors called the base class's destructor. The classes have their real members and virtual functions now, so they call the class's own, as Fable.exe does; 18 rows with made-up names include the constructor and take the PDB names. No function changes a byte.`
""")
H=F('C_THIN3_1'); t=[r for r in H if not(r[0]=='0045071a' and r[6].startswith('?Handle'))]; one=[X(a) for a,p,pd,pe,*_ in t if len({*pd.split('+'),*pe.split('+')}-{'-'})==1]; none=[X(r[0]) for r in t if r[2]=='-' and r[3]=='-']
open(L+'/readme_thin3.md','w').write(f"""# C_THIN3_1: 19 rows become thin rows of files that already hold their function

Account C kit (builder CB3), from the draft THIN_3 of A's editor ED1, cut again on today's text. 19 rows and 2 tests; no shared header. One compiler flag line changes: 0x004AD960 gets `/Gr`, because a thin row is compiled as the row that it includes (`CATALOG_EDITS.tsv`). Built with `respell_batch.py prep / build` (`--model`, `--hand`) at BASESHA, gated at GATEDSHA.JOINED

**1. The homes 0x004AD960 and 0x00550800 go from strong to pick-any** (`HOME_CHANGE.tsv`). All outside objects are identical: every landed object outside the kit that holds one of the two equals Fable.exe.

- **0x004AD960 `~CBulletTimeManager`.** Ego_r.pdb and FableWin.pdb both flag it as compiler-generated, it stores no class table, and the implicit form matches. The member with a destructor is `BulletTimeInfoMap` at +0x00, so the code is that of the map's destructor. Which function it is: Fable.exe has this code three times over the same tree (all three call 0x004AA650). Two are landed: 0x004AC4E0 `~_Rb_tree` and 0x004AD1D0 `~map` of `map<void *, CBulletTimeManager::CBulletTimeInfo>`. The linker keeps one copy for each name, so the third is another function. FableWin.pdb (one PDB) has `??1CBulletTimeManager@@QAE@XZ` in world.obj, and the compiler writes exactly these three out of line for `CWorld::Init` (0x004A6E30). Its place: member `PBulletTimeManager` (+0x68) of `CWorld`. Nothing calls 0x004AD960 directly; `boost::checked_delete<CBulletTimeManager>` (0x004AE080), called by `CWorld`'s destructor at 0x004A6CAD with that member, has it inline.
- **0x00550800 `~CIVCountedPointeeBase`.** Written by hand, but inline in its header: FableWin.pdb (one PDB) has it from definition_manager.obj, which has nothing to do with the class. The inline place in Fable.exe is 0x004C2F50, the deleting destructor of `CEngineMeshEffect`: it holds the body, the store of the class table 0x012354D0.

**2. 0x005938D5 stands in no class table.** It is the deleting destructor of `std::pair<long, CDefPointer<const CContextSensitiveItemDef> >`, a class without a table. FableWin.pdb (one PDB) has the name, and Fable.exe has no call of it.

**3. Names.** In no PDB: {', '.join(none)}. These are template members: the name is the one that the compiler gives the function in the included file. In one PDB only: {', '.join(one)}.

## 1. Problem and change

**Problem.** These rows had a file of their own with an invented wrapper, a list class named after its address or an `operator delete` text around the body. In Fable.exe the compiler makes each of these functions where a class table or a container is used, and a landed file already holds it under its real name.

**Change.** Each row includes that file and has no code of its own. The file's object holds the function with the bytes and the call targets of Fable.exe. The included files do not change.

{T('C_THIN3_1',t)}

**Effect, measured on the objects before and after** (every section except debug data): EFFECT

**Tests.** The tests of 0x00512890 and 0x005142E0 linked the old free function by name. They now link the row's object and call the row's own function, with the same check: a list with two nodes (each element destroyed with flags 0, both nodes and the head freed in this order) and an empty list. They run the real `clear`, which was a stub before.

**Records.** `RENAME.tsv`, `SELF_SYMBOLS.tsv`: the new names.

**Comments.** Every row has a `// Leaf:` comment with its new name.

## 2. Evidence

- **Bytes and calls**: the copy in the included row's object equals Fable.exe at the row's address, call targets included.
- **Deleting destructors** (0x00457DE7 and the nine from 0x00743960 on): each address stands once in Fable.exe's data, in slot 0 of the class table that the included constructor stores; the RTTI name in front of the table is the class. The search over all landed objects found no differing copy of them. 0x005938D5 is the deleting destructor of a `std::pair`; no class table names it.
{COMMON}

## 3. Counts by list entry

- The kit takes 19 of the 22 rows of ED1's THIN_3.

## 4. Not checked, and left out

- **0x0056A320** (tree destructor of `CTCHeroOnlineScoreboard`'s map): the included file calls `_M_erase` by its real name, and that row (0x00569A80) still has the made-up name `?Erase@CRetailTree_erase00569a80@@QAEXPAUnode@1@@Z`. The two rows and the six other users of 0x00569A80 go into one later kit.
- **0x004302CD and 0x0057988C** (tree destructors): five landed objects hold a copy of the first that differs from Fable.exe (0x004304E0, 0x004317D0, 0x006768F0, 0x009D4E90, 0x00A2CFE0), one holds such a copy of the second (0x009CE180). Nothing uses them, and they are the same at HEAD, but the two homes would turn to pick-any beside them. They go into a later kit that cures the copies first, together with three landed callers that use other names for 0x004302CD: 0x00459E46, 0x004E4552, 0x004E5EEC.
- **Landed callers that use a third name for one of these functions, not touched here:** for 0x004519C2: 0x00456D43 (`?MemberAt3C_dtor@@YIXPAX@Z`); for 0x00512890: 0x0065B598 (`??1CCreaturePointerList@@QAE@XZ`), 0x0065C36E (`??1CPeopleList@@QAE@XZ`); for 0x005142E0: 0x006D58F0 and 0x007BB630 (`?DestructFirstMember_005142e0@@YIXPAX@Z`). They stand in the plan of reader R3.
- The six plain rows of ED1's DEL_1 that were planned for this kit (0x005ED420 0x00637830 0x0074DD90 0x007EEF60 0x008ECE80 0x0091A570) are not in it: the copy in each constructor's object has the bytes of Fable.exe, but calls another destructor.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: 19 rows are thin rows of files that already hold their function (C_THIN3_1)`
- Body: `Members of standard containers, ten deleting destructors and two inline destructors had files of their own with made-up names. They include the landed file that makes them now and take the names of the compiler and the PDBs. No function changes a byte.`
""")
print(one,none)
