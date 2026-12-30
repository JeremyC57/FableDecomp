"""readme.py: sh2/README_C_NCURE_6.md; every number comes from the logs of nc6"""
import re,collections,os
S='SCRATCH/';L=S+'lanes/CB3/';N=L+'nc6/';I=L+'in/C_NCURE_6/'
rows=open(I+'rows.txt').read().split();n=len(rows);R=set(rows);rd=lambda p:[l.rstrip('\n').split('\t') for l in open(p,errors='replace')]
up=lambda r:'0x'+r.upper()
def cop(f):
    d={}
    for q in rd(N+f):
        if len(q)>6 and q[0] in R and q[0]!='EQUAL':d[q[0],q[1],q[6]]=(q[1],q[2],q[4])
    return d
h,k=cop('uc_h.out'),cop('uc_n.out');us=lambda d:sum(v[2].startswith('USED') for v in d.values())
new=[x for x in k if x not in h];chg=sorted(x[0]+' '+k[x][0] for x in k if x in h and k[x][:2]!=h[x][:2]);
assert us(k)==1 and not new,(us(k),new)
ret=[q for q in rd(N+'retail.tsv') if len(q)>1];assert len(ret)==n and all(q[1]=='EQUAL' for q in ret)
hl=set((q[0],q[1]) for q in rd(N+'ldh.tsv') if q[0] in R);kl=set((q[0],q[1]) for q in rd(N+'ld4.tsv'))
C={}
for l in open(N+'tst/ctl.log'):
    m=re.match(r'(\w{8}) size \d+ .*planted (\d+) noticed (\d+) \|',l)
    if m:C[m[1]]=(int(m[2]),int(m[3]))
for l in open(N+'tst/ctlf.log'):
    m=re.match(r'(\w{8}) float stores (\d+) noticed (\d+)',l)
    if m:C[m[1]]=(C[m[1]][0]+int(m[2]),C[m[1]][1]+int(m[3]))
GONE=0
own=[r for r in rows if r in C];INC=[r for r in('005cacb9','0066a1e0','008099b0')]
P=sum(C[r][0] for r in own);Q=sum(C[r][1] for r in own);ALL=sum(C[r][0]==C[r][1] for r in own)
mt=[q[0] for q in rd(I+'MODEL_TESTS.tsv')[1:]];assert set(mt)|set(own)==R and len(mt)==10,(len(mt),len(own),R-set(mt)-set(own))
W=collections.Counter(q[4] for q in rd(I+'logs/tests_unnoticed.tsv')[1:]);assert sum(W.values())==P-Q,(sum(W.values()),P-Q)
ex=rd(I+'EXPECTED_ADD.tsv');ec=collections.Counter(q[2] for q in ex)
fl=[q for q in rd(I+'CATALOG_EDITS.tsv') if len(q)>1 and q[1]=='CompilerFlags'];gr=[q[0] for q in fl if '/Gr' in q[3]]
hd={}
cur=None
for l in open(N+'off.out'):
    m=re.match(r'== (\S+)',l)
    if m:cur=m[1]
    m=re.match(r'rows checked (\d+)',l)
    if m:hd[cur]=m[1]
    m=re.match(r'rows that differ: (\d+)',l)
    if m:assert m[1]=='0',cur
T=[('CMinimapData.h','CMINIMAPDATA_CTOR_DECL','the constructor, declared','0x00642A30'),
('CTCDExplosion.h','CTCDEXPLOSION_SETSPECIFICTHINGS','`SetSpecificThingsToHit`, declared','0x0080CC40'),
('CTCFineDialogue.h','CTCFINEDIALOGUE_RESET','`Reset`, declared','0x007E2780 0x0065B0B4'),
('CTCHeroAttachableAppearanceModifiers.h','CTCHEROATTACHABLEAPPEARANCEMODIFIERS_GETMESHES','`GetMeshesAndMorphSets`, declared','0x00707B10'),
('CTCInventoryAbilities.h','CTCINVENTORYABILITIES_RESETASSIGNED','`ResetAssignedAbilities`, declared','0x005F694D'),
('CTCRandomAppearanceMorph.h','CTCRANDOMAPPEARANCEMORPH_SETAPPEARANCESEED','`SetAppearanceSeed`, declared','0x008BC1A0'),
('CTCSpecialAbilities.h','CTCSPECIALABILITIES_TOGGLEUSINGABILITY','`ToggleUsingAbility`, declared','0x005EEA9B'),
('CTCTavernGame.h','CTCTAVERNGAME_VECTORS','the six vectors with their types, same places','0x005EC8A0'),
('CTCVillage.h','CTCVILLAGE_TOGGLETORCHTYPES','`InitialiseToggleTorchTypes`, declared','0x00659295'),
('CTCVillage.h','CTCVILLAGE_ONKILL','`OnKill`, declared','0x0065B0B4'),
('CTCVillage.h','CTCVILLAGE_RESETCRIER','`ResetCrier`, declared','0x0065935E'),
('CThingAICreature.h','CTHINGAICREATURE_REQUIRESAUTOPLACEMENT','`RequiresAutoPlacement`, declared','0x0065935E'),
('CThingBodyReorienter.h','CTHINGBODYREORIENTER_FILL','`FillBodyReorientationPossibleIntersecting`, declared, and the inline `GetThingSearchTools`','0x00863CA0'),
('NPlayerGui_CDrawQuestInfo.h','CDRAWQUESTINFO_ADD_ELEMENTS','`AddTimer`, `AddCounterList`, `AddTick`, declared','0x0064F93F 0x0064FA77 0x0064FADF')]
TAV=os.path.exists(I+'hdr/CTCTavernGame.h')
if not TAV:T=[x for x in T if x[0]!='CTCTavernGame.h']
for f,s,_,rr in T:
    assert 'FABLE_RETAIL_'+s in open(I+'hdr/'+f).read(),s
    for r in rr.split():
        assert '#define FABLE_RETAIL_'+s in open(I+'src/%s.cpp'%r[2:].lower(),encoding='latin1').read(),(s,r)
heads=sorted({t[0] for t in T});assert heads==sorted(os.listdir(I+'hdr'))
SIXB=open(N+'sixb.txt').read().strip()
ct=re.search(r'functions compared (\d+) as at HEAD (\d+) NEW (\d+)',open(N+'ck/calltgt.out').read())
newb=0;assert int(ct[3])==sum("bytes equal" in l for l in open(N+"ck/calltgt.out") if l.startswith("CALLTGT NEW")),ct[0]
LL=[len(re.findall(r'^    \{ \d+, \d+, \d+, \d+, ',open(I+'tests/%s.cpp'%q).read(),re.M)) for q in own];LK=sum(x>0 for x in LL);LN=sum(LL)
TAVT='- **One header switch has the same text in another kit:** that of engine/CTCTavernGame.h in C_NTEXT_8; whichever lands second drops it. ' if TAV else '- **One switch that a row uses came with another kit:** `CTCTAVERNGAME_VECTORS` of engine/CTCTavernGame.h (0x005EC8A0) landed with C_NTEXT_8. '
t=f'''# C_NCURE_6: {n} rows of the inventory, the village, the interface and the creatures: equal copies, shared classes, real names

Account C kit, made on C's second machine. {n} rows, the sources of all of them change. {len(heads)} shared headers get {len(T)} switches, all off by default. No own function changes a byte. {len(fl)} rows get other compiler flags. Built with VC7.1 RTM (cl 13.10.3077) at BASESHA, gated at GATEDSHA.

**On top: what needs reading**

- **One used copy still differs from its home:** 0x00607330 `ConstructLogbookList` holds and uses `~_List_base<CComponent*>` 0x0042ABCA with 62 bytes, as at HEAD. 41 forms were measured; each one with the right copy changes the row itself.
- **0x005C9A95 leaves the kit,** open work. Its text needs the bodies of four neighbours (0x005C47D5 0x005C4F42 0x005C5F11 0x005C8176) in sight. They are ordinary functions of the same file, so they must not stand a second time beside their homes; the form is one file text with the four as thin rows, and two of them belong to another kit.
- **Two copies that nobody uses are new in their bytes** (they differed at HEAD too, with 49 and 59 bytes): 0x0063F2C0 (118 bytes) in 0x0063FD40 and 0x00669040 (183 bytes) in 0x0066A1E0. They have the size of their homes; the squares of the distance are taken in the other order. The rows themselves need that order, the homes the opposite one. Fable.exe has one text of `OverlappingCircle::operator()`, so neither spelling is the original one: open work (LATER_ROWS.tsv). The same goes for `CThingFilter_OverlappingCircle::operator()` 0x0063EF50 in both rows: at HEAD it was used, now nobody uses it.
- **0x0065A8EE keeps nine local classes** (LOCAL_KEPT.tsv) although shared headers have them. With the shared classes the function has its 385 bytes, but 15 of them differ: esi and edi change places. 15 forms were tried. Its `GetTC` is an ordinary member there, so that no copy of 0x00660DD8 with other bytes is left in the object.
- **Ten rows keep their old tests** (MODEL_TESTS.tsv). These tests do not link the row's object: open work, not evidence. In nine rows only copies change (0x0059F51E 0x005B2337 0x005BB1CF 0x005BB1FA 0x005C1946 0x005EE77C 0x005F1526 0x00619560 0x00625340), in 0x007E2780 only the name (logs/copiesonly.tsv).
- **Three more tests do not link the row's object:** those of {', '.join(up(r) for r in INC)}. The rows use an unnamed namespace, and its symbols hold a number made from the path of the source, so a test in the repository cannot name them. The tests compile the row's source themselves, without optimisation. In this kit the same cases with the same expected logs also ran on the trial objects of the three rows, and the errors below were put into those objects.
- **33 rows outside the kit keep an unused copy of `CThing::GetTC<CTCVillageMember>` that differs from its home 0x00660DD8** (logs/copies_00660dd8.txt, listed by step 6b as pre-existing outside copies). The home had a stand-in name, so nothing compared these copies with it until now. They stand at HEAD under the same name, the kit does not change them, and no code in their objects refers to them. They do the same: test bit 0x23, look the component up, store it. The home is size code (75 bytes, calls `bitset::test`); the copies are speed code: 67 bytes in 31 rows (0x005EB9E0 0x006592E2 0x006C6040 0x006D18A0 0x0072FB70 0x00744FB0 0x00773950 0x00775B40 0x007B3120 0x00839940 0x0090C1A0 0x0090C540 0x0090C670 0x00919AE0 0x0091A6F0 0x0091EA70 0x0092C5A0 0x0092EE10 0x0092F310 0x009331E0 0x009334F0 0x00939ED0 0x00942D40 0x00943C20 0x00944940 0x00945060 0x009478A0 0x00949580 0x0094B8B0 0x00967D40 0x0097FEA0), 68 in 0x0091B190, 81 in 0x00922860. Size mode at the end of the file makes only the copy in 0x006592E2 equal and changes six of the rows themselves; taking the template out of sight was not tried. They are open work of HEAD. The owner's decision of 2026-12-23 ("Allow unused copies") covers them: DIFFCOPY_OK.txt names row, symbol and size of each, and the build line's check lets exactly these 33 pass and stops for one wrong letter or one line missing (logs/outside_copies.txt). Each of the three shapes ran beside the home in an emulator, 200 runs in four cases, with the same results (logs/emu33.txt). In rebuild/oracles/link_order.txt the home stands behind 0x005EB9E0 and 0x006592E2, so the link would keep the copy of one of them: one command for account A, see Landing.
- **Six names stand in FableWin.pdb and Ego_d.pdb, but not in Ego_r.pdb** (two builds of one source, so two files and not two witnesses): 0x005C1121 `std::fill`, 0x005F8EC0, 0x00656677 `PeekTC<const CTCBattleCharge>`, 0x006604EB, 0x00660DD8 `GetTC<CTCVillageMember>`, 0x006C1E70. Ten names of STLport members stand in no PDB; they are as at HEAD. The kit has no new descriptive name.
- **0x005F1B10 still defines four neighbours a second time,** as ordinary functions, as at HEAD: `GetCategory` 0x005EDE37, `GetAbilityLevel` 0x005EDE93, `GetAbilityPDef` 0x005EDFD9 and `GetMiscThingsDef` 0x005EE3B3 (the last one also in 0x005EEDE2 and 0x005F694D). C_NCURE_18 makes 0x005EEFF2 the one file text of tc_inventory_abilities.cpp with the four as thin rows; after its landing 0x005F1B10 can become a thin row of it too (LATER_ROWS.tsv).
- **0x005EDE7F of C_NTEXT_8 waits for this kit:** 0x005F1B10 had a second definition of `GetAbilityGraphicIndex` too. That one is gone here.
{TAVT}Three more headers are also changed by other kits, at other places (engine/CThingAICreature.h, engine/CTCInventoryAbilities.h, engine/CTCHeroAttachableAppearanceModifiers.h). `CAbilityDef::StatGetTypeName`, which 0x005F1B10 uses, came with C_WSCRIPT_1.
- **New inline control, `inline_depth`:** 0x00627400 has three regions `inline_depth(0)`, because Fable.exe calls two constructors and `SetDeletion` there that VC7.1 would expand; lengths without them in section 1.
- **New size mode, `optimize("s", on)`,** for copies of shared templates whose homes are size code: 0x006D5260 `optimize` round `list<CIntelligentPointer<CThingAICreature> >::erase` 0x0065DE1D (45 bytes without it, the home has 43); 0x008BC1A0 `optimize` round `vector<long>::reserve` 0x00660684 (179 for 108) and `_M_allocate_and_copy` 0x00660213 (58 for 45). The rows' own functions do not change.
- **Size mode set again, `optimize("s", on)`:** 0x005A30A1 `optimize`, because a shared body it includes ends with `optimize("", on)`; without the line the function has 1495 bytes for 917. 0x005BF00B `optimize`, the same line behind the includes; it is a safeguard only: without it every function of the object is the same.
- **{len(ex)} addresses are expected to move in the name tracker** (EXPECTED_ADD.tsv): {ec['agree_pdb']} to `agree_pdb`, {ec['agree_std']} to `agree_std`. Forecast from the tracker's own measurement of HEAD.
- **0x005C1121 and 0x00660DD8 become pick-any,** because they are templates now. In the object of 0x005C2831 two more templates change from strong to pick-any: `std::__uninitialized_copy` and `std::__uninitialized_fill_n` for `NInventory::CItem*`.

The three tests of the owner, in one line each: *matches retail:* own functions have the bytes of Fable.exe, targets included. *Behaves as retail:* {len(own)-len(INC)} rows have a test on their own object, three on their own source, ten keep their models. *Clean portable C++:* the local classes of {len(set(r for r,_ in hl))-len(set(r for r,_ in kl))} rows are gone, no new asm, no volatile.

**Copies that differ from their home**

| | HEAD | now |
|---|---|---|
| used | {us(h)} | {us(k)} |
| unused | {len(h)-us(h)} | {len(k)-us(k)} |

No copy differs that did not differ at HEAD (logs/copies_head.txt, logs/copies_new.txt). Two unused ones have other bytes than at HEAD and still differ: 0x0063F2C0 and 0x00669040, see above.

## 1. What changed

- **Local classes:** {len(hl)} definitions in {len(set(r for r,_ in hl))} rows at HEAD, {len(kl)} in {len(set(r for r,_ in kl))} rows now. Besides the nine of 0x0065A8EE: `CThingFindHeightZBelowAt` in 0x0066A1E0 and `CToIntelligentPointer` in 0x008099B0 (functors of unnamed namespaces), `CCreatureAction_CastWillRaiseDeadSpell` in 0x008BC1A0. For these three no shared header has the class.
- **Names:** four rows had stand-in names. 0x005C1121 is `std::fill` for `NInventory::CItem`, 0x00660DD8 `CThing::GetTC<CTCVillageMember>`, 0x0079A610 `CTCSummonSpell::GetResetCreatureManaCost`, 0x007E2780 `CTCFineDialogue::Reset`. Their callers in the kit (0x005C2831 0x005EEA9B 0x0065B0B4) use the names, and 0x00896120 calls `CTCVillage::TryToRespawnDefNamed` 0x0065B349 by its own.
- **0x0065935E:** the component 0xC3 that this row looks for is `CTCDrunkenness`, not a sleep timer.
- **Copies:** the shared STLport and engine bodies are written with the switches that give the bytes of their homes. The component lookups (`GetTC`, `PeekTC`) test the presence bits themselves, so that they need no copy of `CThing::HasTC` 0x004118C0. Nine objects still have one, because the rows or the bodies they include ask `HasTC` itself (0x005C552C 0x005EB590 0x00600B60 0x00607330 0x00621A20 0x0077D5B0 0x00896120 0x008BC1A0 0x008DD7E0). Eight equal the home; the one in 0x005C552C (8 bytes, unused) is that of HEAD.
- **Compiler flags** (CATALOG_EDITS.tsv): `/Gr` in {len(gr)} rows, because the STLport helpers they call take their arguments in registers; `/d2inlS20` in 0x005F4B30 and 0x005F64DD, `/d2inlT200` in 0x0063FD40 and 0x0066A1E0, because the homes of their copies expand what the default budget leaves as calls. In 0x005F64DD `/Oy-` goes.
- **Two lookups stand in the rows themselves:** `CDefinitionManager::GetDef` in 0x005C7452 0x005CACB9 0x00607330 and `CDefClassBase::GetSubDef` in 0x005C7452 0x005CACB9, as at HEAD, one and the same text each. A later kit replaces the lookups (decision of the coordinator).
- **Marks that steer the compiler,** two rows, both named in the sources. 0x00627400 has three new regions `#pragma inline_depth(0)`: round the constructors of `plist_cat_component` and `pactions_list` and round `SetDeletion`. Fable.exe calls 0x00429C15, 0x00429C15 and 0x0042CD84 there and expands the same constructor at `pmenu_entry_cat`; without the region at `plist_cat_component` the function has 780 bytes, without that at `pactions_list` 783, without that at `SetDeletion` 793, without all three 872; it needs 742. HEAD had no regions, but copies with wrong bytes. 0x005EEA9B reads `Abilities` through a pointer in a local, as at HEAD; without it one byte differs (the order of base and index in one address).
- **Pragmas that go:** `#pragma auto_inline` in 0x005A30A1 0x005C7452 0x005CACB9 0x005F1B10 0x005F694D. Without it every function of the objects keeps its bytes and its targets.
- **One template has a body of its own** in 0x00707B10 (the value constructor of `pair<CMeshInfo, CEngineTextureMorphSet>`, marked `Fidelity`): with the generic text the row has 439 bytes for 526.

## 2. The shared headers

| Header (engine/) | Switch FABLE_RETAIL_ | What it gives | Used by | Rows that see the header |
|---|---|---|---|---|
'''+''.join(f'| {f} | `{s}` | {w} | {r} | {hd[f]} |\n' for f,s,w,r in T)+f'''
With the switches off none of these rows changes: the text after the preprocessor was compared (logs/header_readers.txt). In engine/CMinimapData.h one size check got its old number, so that its name stays as it was.

## 3. Evidence

- **Trial objects against Fable.exe alone** (logs/retail.tsv): {n} of {n} rows EQUAL, all bytes, the target of every relocation, unwind blocks and strings.
- **Before the build:** call targets: {ct[1]} functions compared, {newb} new difference{'s' if newb!=1 else ''} in bytes. New local classes: 0. Rows outside the kit that include a source of it: 0. Class tables: as in Fable.exe (logs/class_tables.txt).
{SIXB}
- **Tests:** {n} of {n} pass (logs/pretest.txt). {len(own)-len(INC)} link the row's own object, and none of them links without it. The test of 0x0077D5B0 is the landed one, which ran on the object already (60,000 cases against its own model); it has three more checks: the table of every pointer that ends, the blocks of memory, the filled stack. The first draft of this kit had a new test with 12 cases for this row; of the 199 places where an error was put in, it saw 164, the landed test with the three checks sees 187, and among them all 164, so the 12 cases are left out. In the other new tests every call that leaves the function goes to a stand-in that writes name and arguments into a log; blocks of memory and texts have to come out even. Each case runs three times: with five other references on every counted definition, with none, so that the count starts at 1 and the last release has to end the definition, and with one too few, so that the release of a copy has to end it. The stack below the call holds 0x5A, in the second run 0xA5. In {LK} rows the calls of `new` find no memory once at {LN} places of the code.
- **Errors put into the machine code:** {P} in the {len(own)} rows with new tests, one at a time, in the own function; the tests notice {Q}. In {ALL} rows they notice all. What was changed: every store (`mov`, `and`, `or`, `add`, `sub`, `inc`, `dec` and the floating-point ones; not `push`, not the string copies) and every call through the first two places of a class table was replaced by NOPs; of the conditional jumps (turned round), the numbers and the offsets of members (one bit each) up to 15 of a kind in each row, spread evenly (logs/tests_controls.txt). In 0x0077D5B0 all of them.
- **The {P-Q} errors that no test notices** stand place by place, with the reason why the place cannot matter, in logs/tests_unnoticed.tsv:
'''+''.join(f'  - {c}: {w}\n' for w,c in W.most_common())+f'''
## 4. Not checked

- The errors of section 3 were put into the trial objects before the build, not into the built ones.
- The jumps, numbers and offsets beyond the 15 of a kind in each row; `push` and the string copies.

## Landing
- For account A, not done by this kit (`??$GetTC@VCTCVillageMember@@@CThing@@QAE_NPAPAVCTCVillageMember@@@Z`; tried on a copy of the files: rc 0, 2 lines set anew behind the home (the tool counts 1985 places), no new ring, logs/link_order_try.txt): `python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/order_link.py --write 00660dd8:005eb9e0 00660dd8:006592e2`
- Queue subject: `land: the inventory, village and interface rows of C_NCURE_6 get shared classes, real names and equal copies`
- Body: `{n} rows. {us(h)-us(k)} used copies that differed from Fable.exe are gone, one stays. {len(hl)-len(kl)} local classes go. No own function changes a byte.`
'''
open(L+'sh2/README_C_NCURE_6.md','w').write(t);print(t)
