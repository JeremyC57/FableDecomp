import re,collections,os
M='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_2/'
def rd(f):
    T=collections.defaultdict(dict)
    for l in open(M+f):
        q=l.split()
        if len(q)>4 and q[1].startswith('??_7') and q[0] in rows: T[(q[1],q[2])][q[0]]=(int(q[3]),l)
    return T
rows=set(open(M+'in.txt').read().split()); new=rd('tab.txt')
G={}
for l in open('/tmp/claude-0/s/912842151751/scratchpad/research/sweep/GROUPS2.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[2:3]==['MODE'] or (q[5:6]==['012673cc']): G.setdefault(q[5],[]).append(q)
out=['| Table | Class | Slots in Fable.exe | Slots at HEAD | Slots now | Wrong slots now | Rows |','|---|---|---|---|---|---|---|']
n=0; sd={}
for (nm,ad),R in sorted(new.items(),key=lambda x:x[0][1]):
    if ad not in G: continue
    want=int(G[ad][0][7]); assert all(v[0]==want for v in R.values()),(nm,want,[(r,v[0]) for r,v in R.items()]); assert not any(re.search(r'\bBAD\b',v[1]) for v in R.values()),nm
    left=set(sum([g[9].split(',') for g in G[ad]],[]))-rows-{'008d8620'}; assert not left,(nm,left)
    n+=1; out.append('| 0x%s | %s | %d | %s | %d | 0 | %s |'%(ad.upper(),re.sub(r'\?\?_7|@NCreatureMode@@6B@|@@6B@','',nm).replace('CModeBase@CTCCreatureModeManager','CModeBase'),want,', '.join(sorted({g[8] for g in G[ad]})),want,' '.join('0x'+r.upper() for r in sorted(R))))
    for v in R.values():
        for m in re.finditer(r'0:(0[0-9a-f]{7}):(\?\?_E\S+) \[own',v[1]): sd[m[1]]=m[2].replace('??_E','??_G')
have=set(l.split()[2] for l in open(M+'tab.txt') if len(l.split())>4); miss=[a for a in G if a not in have and a!='012856e4' and not set(G[a][0][9].split(','))-rows]; assert not miss,miss
open(M+'sdd.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(sd.items())))
print(n,'tables',len(rows),'rows',len(sd),'slot-0 rows'); T='\n'.join(out)
SDR=[l.split() for l in open(M+'../C_MODEDEL_1/src2.tsv') if l[:8]!='0073ff40']
_nm=dict(l.split() for l in open(M+'../C_MODEDEL_1/sdd2.tsv')); assert {r[0] for r in SDR}<=rows
_X4=dict(l.split() for l in open(M+'../C_MODEDEL_1/sdd4.tsv')); _S4=[l.split() for l in open(M+'../C_MODEDEL_1/src4.tsv')]
EX='007409c0 008d9530 00742a80 00740a60'.split(); assert set(EX)<=rows
H0=[l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv').read().split('\n')[1:] if l]
XT='| Row | Name before | Name now |\n|---|---|---|\n'+'\n'.join('| 0x%s | `%s` | `%s` |'%(a.upper(),next(q[1] for q in H0 if q[0]==a),next(q[2] for q in H0 if q[0]==a)) for a in EX)
OUT=[a for a in open(M+'../MT2OUT/in.txt').read().split() if a!='00743600']; assert len(OUT)==11
KT={l.split('\t')[5] for l in open(M+'tables.tsv')}; B31=[]
for a in OUT:
    s=[re.search(r' (\?\?_7\S+) retail (\w+) slots (\d+) (\w+)',l) for l in open(M+'../MT2OUT/vt6/now_%s.txt'%a) if ' retail ' in l]; s=[m for m in s if m]
    assert any(m[2] in KT and m[4]=='OK' for m in s),a; bad=[m[2] for m in s if m[4]!='OK']; assert bad in ([],['0122ffcc']),(a,bad)
    if bad: B31.append(a)
OT=' '.join('0x'+a.upper() for a in OUT); B3=' '.join('0x'+a.upper() for a in B31)
SD='| Row | Name | Included row |\n|---|---|---|\n'+'\n'.join('| 0x%s | `%s` | 0x%s |'%(a.upper(),_nm[a],b.upper()) for a,b in SDR)
HD=[('engine/CAnimFilterOf2Groups.h','FABLE_RETAIL_CANIMFILTEROF2GROUPS_INLINE_CTOR','the constructor 0x0073E9D0 with its body in the class'),
('engine/CAnimFilterOfGroup.h','FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR_CALLS_GETCRC','the inline constructor calls GetCRC of CCharString in place of holding its body'),
('engine/CAnimFilterOfGroup.h','FABLE_RETAIL_CANIMFILTEROFGROUP_IMPLICIT_DTOR','no written destructor beside the constructor that is called out of line'),
('engine/CTCWillResponse.h','FABLE_RETAIL_CTCWILLRESPONSE_EPICSPELLABLE_SET','declares SetThingIsEpicSpellable 0x007E4330'),
('engine/CThingCreatureBase.h','FABLE_RETAIL_CTHINGCREATUREBASE_GETSTUNNEDPARTICLEINDEX','declares GetStunnedParticleIndex 0x00662020'),
('engine/NCreatureMode_CModeBriarRoseTeleportIntangible.h','FABLE_RETAIL_NCREATUREMODE_CMODEBRIARROSETELEPORTINTANGIBLE_VTABLE','declares slots 4 to 6'),
('engine/NCreatureMode_CModeGuildmasterPowerUpHeal.h','FABLE_RETAIL_CMODEGUILDMASTERPOWERUPHEAL_MEMBERS','slot 4, and the members of Ego_r.pdb (the class had none)'),
('engine/NCreatureMode_CModeGuildmasterPowerUpShield.h','FABLE_RETAIL_CMODEGUILDMASTERPOWERUPSPEED_IMPLICIT_DTOR','CModeGuildmasterPowerUpSpeed: slot 4, no written destructor'),
('engine/NCreatureMode_CModeIceTrollGroundSmashIcicleAssault.h','FABLE_RETAIL_ICICLE_ASSAULT_VTABLE','declares slots 2, 4, 5, 11 and the constructor with two arguments'),
('engine/NCreatureMode_CModeScreamerAggressive.h','FABLE_RETAIL_NCREATUREMODE_CMODESCREAMERAGGRESSIVE_TARGET_CTOR','declares the constructor with two arguments'),
('engine/NCreatureMode_CModeSitFloor.h','FABLE_RETAIL_NCREATUREMODE_CMODESITTAVERNSTOOL_CTOR','CModeSitTavernStool: slot 4, Filter with its type, no written destructor')]
ht='| Header | Switch | What it does | Rows that set it |\n|---|---|---|---|\n'
for h,s,w in HD:
    R=[r for r in sorted(rows) if re.search(r'#define %s\b'%s,open(M+'e/%s.cpp'%r,errors='replace').read())]; assert R,s; assert s in open(M+'inc/'+h,errors='replace').read(),s; ht+='| %s | %s | %s | %s |\n'%(h,s,w,' '.join('0x'+r.upper() for r in R))
NH='3Groups OutOfActionBase DragonGetHit DragonRearUp JackOfBladesScream ScorpionKingTailPlunge SleepBed Berserk'
TP=sorted({tuple(l.rstrip('\n').split('\t')) for g in ('b_pairs.tsv','pairs.tsv') if __import__('os').path.exists(M+g) for l in open(M+g) if '\t??_7' in l and l.split('\t')[1]!=l.split('\t')[2]})
TN='| Row | Table | Name before | Name now |\n|---|---|---|---|\n'+'\n'.join('| 0x%s | 0x%s | `%s` | `%s` |'%(q[0].upper(),q[3].upper(),q[1],q[2]) for q in TP) if TP else 'PAIRS?'
open(M+'readme.txt','w').write(f'''[title]
{n} class tables of the creature modes get their whole list of functions, second part
[intro]
Account C link-first kit, from A's list of wrong and short class tables (group MODE). No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** The rows below wrote class tables that were too short: the local class, or the switches of the shared headers, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. C_MODETAB_1 has the other 33 tables of the group.

**The kit has three parts:**

1. the class tables of the modes and the functions that stand in them under a wrong name,
2. the {len(SDR)} deleting destructors in slot 0 of these tables,
3. one more mode, CModeBerserk, with its four rows.

**No row outside the kit holds one of these {n} tables short.** Twenty rows outside the kit hold one. They were compiled with the headers of this kit; the mode's table there has all slots of Fable.exe, with the right functions. Twelve hold the table of a single mode: {OT} 0x008D8620. Eight, landed with C_MODETAB_1 or before, hold the table of CModeBase (0x012673CC): 0x00739E20 0x0073A5D0 0x0073EAC0 0x00741D60 0x00742FD0 0x00743000 0x00743780 0x00743D40. The list comes from a search for the 43 addresses in the code of Fable.exe, and from the objects that make a table without storing it.

**Part 1: tables, slots before and after** (the table of part 3 is in the list too). The length was read in Fable.exe, up to the next word that is no code address: 12 slots, and 16 for the modes that put a creature out of action.

{T}

0x012673CC is the table of the base class CTCCreatureModeManager::CModeBase. 0x008D71D0 wrote it as `CModeBase@NCreatureMode`, a scope that none of the three PDBs has. Its deleting destructor 0x00739EE0 keeps its landed name `??_GCModeBase@CTCCreatureModeManager@@UAEPAXI@Z` (FableWin.pdb).

**Part 2: {len(SDR)} deleting destructors in slot 0 become thin rows.** Slot 0 of the other tables is the class's deleting destructor. These rows were landed as free functions with a made-up name (`..._CompositeScalarDeletingDestructor` or similar). The compiler writes such a function by itself beside the class table, so each row is now one `#include` of the file named below and has no code of its own. Each copy was compared with Fable.exe: same bytes, same callees. In Fable.exe slot 0 of the class table is the only reference to each of them, so no caller changes. C_MODEDEL_1 does the same for the tables of C_MODETAB_1.

{SD}

**Part 3: one more mode.** CModeBerserk (table 0x01267F00) stood in another group of A's list, because its landed names lack the namespace NCreatureMode. The constructor comes with its only caller (the Alloc function), with the deleting destructor, and with the function of the table that had a name without the namespace:

{XT}

All four names are in the PDBs; for the deleting destructor that is Ego_r.pdb and FableWin.pdb. It is a thin row of the constructor, as in part 2. 0x008D9530 had local copies of the thing, its component map, the weapon and the mode; it uses the shared headers now. Its calls through slots 6 and 5 of the table are OnDeactivate() and OnActivate().

The made-up callee `DestructMember_00739db0` has one landed user left, 0x008E3610. It goes with C_MODETAB_3 (see the open points).

**The table of CModeSitChair** (0x01267B74, in 0x0073FEA0). At HEAD the row has a short table with a wrong slot 0, and the class table check skipped it, because it could not place the table. The check places it since 45d227843b: the table of the kit has the 12 slots of Fable.exe.

**Part 1: renamed homes.** Ten functions stand in these tables, or are called from them, under a wrong or made-up name. All ten new names are in all three PDBs.

| Row | Name before | Name now |
|---|---|---|
'''+''.join('| 0x%s | `%s` | `%s` |\n'%(q[0].upper(),q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv').read().split('\n')[1:-1]) if q[0] not in _nm and q[0] not in EX)+f'''
- Slots 13 and 14 of the out-of-action modes were GetOutOfActionRecoveryFrames and GetOutOfActionTimeSeconds, names that none of the three PDBs has. OnActivate 0x008D7270 hands the result of slot 13 to CTCDParticleEmitter::Create as the effect index, and multiplies the result of slot 14 with the frame rate.
- 0x00662020 returns StunnedParticle of the creature definition. In the PDBs it stands right before GetStunnedHealthThreshold and GetStunnedTimeSeconds, which are 0x00662030 and 0x00662040 in Fable.exe. The PDBs also have GetDazedParticleIndex. The definition has one index only, so the two functions have the same bytes, and Fable.exe keeps one of them for both callers.

**Local classes replaced by shared headers.** The function rows 0x008D6620, 0x008D6A10, 0x008D6A30, 0x008D7370, 0x008D7430, 0x008D7510, 0x008D7580, 0x008D8330, 0x00662020 and the destructors 0x008D71D0, 0x007420E0 and 0x0084B840 wrote their own copies of CThing, the smart pointers and the mode classes. They use the shared ones now. The constructors do the same, except 0x008D82B0, 0x008D7D60 and 0x008C35D0: each is the only row that needs its class, which stays in the file with the whole list of functions.

**Destructors.** 0x007420E0 and 0x0084B840 had a written destructor and `__declspec(novtable)`. Fable.exe stores no table of the class itself there, as an implicit destructor does, so both classes have the implicit one now. A small unused function in each file makes the compiler emit it, as in the landed 0x0073EAC0. 0x00739EE0 and 0x008C37C0 come from the file of their class's constructor, whose object emits them.

In 0x008D7580 the compiler put the destructor into the deleting destructor of the class (93 bytes, as at HEAD). Fable.exe calls it there (0x0073DA30, 30 bytes); `#pragma auto_inline(off)` around the destructor gives that.

**Three homes change from strong to pick-any (HOME_CHANGE.tsv).** Account A agreed; the three are on their MAY list.

0x0073E9D0 `??0CAnimFilterOf2Groups@@QAE@ABVCCharString@@0@Z`. It is inline in the class. The constructors 0x0073FEA0, 0x009380E0 and 0x009381B0 have it expanded in place in Fable.exe, and nothing there calls the separate copy. FableWin.pdb has it in tc_creature_mode_manager.obj, while 0x009380E0 and 0x009381B0 stand in ai_state_group_uses_seat.obj (Ego_r.pdb and FableWin.pdb), so its body was visible in another object. The name is in FableWin.pdb and Ego_d.pdb. The three constructors held a pick-any copy at HEAD already. Its sister 0x0073E8F0 (CAnimFilterOfGroup) changed in the same way before.

The destructors 0x007420E0 `??1CModeStrafe@NCreatureMode@@UAE@XZ` and 0x0084B840 `??1CModeSleepBed@NCreatureMode@@UAE@XZ` are compiler-generated in Ego_r.pdb and FableWin.pdb and store only the table of the base class. They have the implicit form now, which the compiler makes pick-any, as 0x00742FD0, 0x00743000 and 0x0073A5D0 before.

**0x00743600, the destructor of CModeGuildmasterPowerUpShield,** wrote the constructor 0x00742DA0 out in its own file. With the constructor's PDB name there would be two strong definitions. The destructor is written by the compiler, and the constructor's object makes it (121 bytes, equal to Fable.exe), so the row is a thin row of 0x00742DA0 now.

**The deleting destructor of CAnimFilterBase** (0x0041CCE4, 29 bytes) is a size-optimised function in Fable.exe. The rows of this kit made a copy of 31 bytes, and their table 0x0122FFCC used it. They set FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27 of engine/CAnimFilterBase.h now, as C_MODETAB_1 does. The copies are equal to 0x0041CCE4 now.

The same holds for the deleting destructor of CIntelligentPointer<CThingCreatureBase> (0x004D6915, 28 bytes). Eight rows made a copy of 30 bytes for the table 0x0123E7D8; they set the landed switch FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 of engine/CIntelligentPointer.h, and the copies are equal now.

**Five lines in `rebuild/oracles/nohome_copies.tsv` are not needed any more:** 0x00743510, 0x007435E0, 0x007436B0 (booked by E1_MODESTAND_1), 0x0084B820 and 0x008E3570 (booked by E2_MODES_1), because these rows are the homes now. A kit can only add lines to that list; they do no harm and can be deleted by hand after the landing.

**New headers** (one class each, used by more than one row): engine/CAnimFilterOf3Groups.h and engine/NCreatureMode_CMode….h for '''+', '.join(NH.split()[1:])+f'''.

**Edited headers** (switches off by default, no change for a row that does not set them):

{ht}
**Tests.** Two tests change, because each called the stand-in that its row had before. The test of 0x00662020 called `Getter_FieldE0_FC` on overlay types; it calls GetStunnedParticleIndex now and checks the same two values. The test of 0x008D6A30 called `FableDestValV_008d6a30`; it calls CModeDragonHover::OnActivate now and checks the same: one call of the stand mode's OnActivate, then one of SetThingIsEpicSpellable with `false` and the creature at +0x04. The other tests are unchanged.

**Table names that change in a row** (the rows named them otherwise before; the address is the same):

{TN}
[open]
- Left out: CModeCarryingWeaponStand (table 0x012856E4, 13 slots; 0x008D7C20 writes one) with its rows 0x008D7C20, 0x0073A0A0, 0x008E35F0 and 0x008E3610, and slot 0 of the table 0x01267400 of its base, 0x0073E5F0. In 0x008D7C20 the landed object has one symbol, the empty string, for two addresses of Fable.exe: 0x0122D70E at +0x11 and `?NullChar@CCharString@@1DB` 0x0129AAF4 at +0x4C. The owner allowed such a change on 2026-12-25 (TEXT_SITE.tsv); the five rows are the kit C_MODETAB_3.
- Left out: 0x0073D980, the constructor of NCreatureMode::CModeCarryingStandBase, is not landed. It stores the table 0x01267400 (at 0x0073D98D) and nothing calls it directly: 0x008D7C20 has it expanded in place. The table has 13 slots, slot 12 is _purecall.
- {len(B31)} rows outside the kit still make the 31-byte copy of the deleting destructor of CAnimFilterBase (0x0041CCE4 has 29 bytes) for slot 2 of the table 0x0122FFCC, as at HEAD: {B3}. The table itself has its three slots there. These rows belong to the work on that table.
- Left out: 0x0073FF40, the deleting destructor of CModeSitChair (slot 0 of 0x01267B74), keeps its landed text and name. The class table check could not place its table when this kit was built. It follows as a thin row in C_MODETAB_3.
- 0x00740420, 0x00743FE0 and 0x008E37C0, destructors outside the kit, each write out the constructor of their class a second time (0x00740340, 0x00743BE0 and 0x008D81F0), as at HEAD. They become thin rows like 0x00743600 in C_MODETAB_3.
- 0x008DE650 names slots 13 and 14 with the old names in one comment line. The row holds the table 0x0127851C, and its own kit changes the line.
- 0x008DB460, 0x008E1670 and 0x0080E400 call by the scope `CModeBase@NCreatureMode`. They follow in a later naming kit.
[subject]
land: {n} more creature-mode class tables have their whole list of functions
[body]
The constructors of these modes wrote class tables with one to eleven functions where Fable.exe has twelve or sixteen. The shared mode headers now declare the whole list, and every row that holds one of the tables uses them. Ten functions of the tables, the deleting destructors and the rows of one more mode take their names from the PDBs. No function changes.
[checks]
- Each row was compiled at HEAD and with the kit. 110 rows change; the row's own function is byte-equal in all of them.
- Behaviour tests (`logs/kit_tests.log`): 113 of 113 pass, among them the three rows outside the kit whose bindings change. Two tests change, see "Tests".
- Class tables (gate step 6, run ahead on the built objects, with the check of 45d227843b): all 113 rows pass, 0 stop.
- Call targets: 851 references, 0 wrong. Row data: 113 rows, 0 differ.
- All 110 stage files were compiled again on the newer head a42286236a and each copy was read against Fable.exe: 369 used copies equal, 0 used copies different, 0 new copies different.
- Callers: 71 homes get a new name; all 30 calls of them in Fable.exe were looked up. No landed row outside the kit calls one by an old name.
- One copy has no home yet, so NOHOME_BOOK.tsv has a line for it: `??_GCModeSitChair@NCreatureMode@@UAEPAXI@Z` in 0x0073FEA0, equal to 0x0073FF40. The row 0x0073FF40 takes this name in C_MODETAB_3.
- Names against the PDB signatures (`pdb_sig_check.py`): 135 names, 0 with another signature. Each name was also compared with the function record of its PDB: 0 differences.
- Local classes (`local_models.py`): OK, 0 new models.
- Step 6b, run ahead of the gate: 113 row objects, 0 clashes, 0 outside copies that differ. Three homes go from strong to pick-any, all in HOME_CHANGE.tsv: 0x0073E9D0 and the implicit destructors 0x007420E0 and 0x0084B840.
- Three landed rows outside the kit include an edited header whose asserts moved by some lines: 0x0073EA00, 0x00739DD0 and 0x008C1F70. Compiled with the new headers, all three stay byte-equal.
- Three pairs stand at HEAD already and stay: 0x00743FC0 with 0x00743FE0, 0x00740400 with 0x00740420 and 0x008E37A0 with 0x008E37C0. In each the destructor's row writes the constructor a second time (see the open points).
- Pre-check with LAND_PRE=1 and the owner link of step 7b: passed (`logs/precheck.log`). Full gate: not run yet.
''')
