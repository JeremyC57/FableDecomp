import re,collections,os
M='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_2/'
def rd(f):
    T=collections.defaultdict(dict)
    for l in open(M+f):
        q=l.split()
        if len(q)>4 and q[1].startswith('??_7'): T[(q[1],q[2])][q[0]]=(int(q[3]),l)
    return T
new=rd('tab.txt'); rows=set(open(M+'in.txt').read().split())
G={}
for l in open('/tmp/claude-0/s/912842151751/scratchpad/research/sweep/GROUPS2.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[2:3]==['MODE'] or (q[5:6]==['012673cc']): G.setdefault(q[5],[]).append(q)
out=['| Table | Class | Slots in Fable.exe | Slots at HEAD | Slots now | Wrong slots now | Rows |','|---|---|---|---|---|---|---|']
n=0; sd={}
for (nm,ad),R in sorted(new.items(),key=lambda x:x[0][1]):
    if ad not in G: continue
    want=int(G[ad][0][7]); assert all(v[0]==want for v in R.values()),(nm,want,[(r,v[0]) for r,v in R.items()]); assert not any(re.search(r'\bBAD\b',v[1]) for v in R.values()),nm
    left=set(sum([g[9].split(',') for g in G[ad]],[]))-rows; assert not left,(nm,left)
    n+=1; out.append('| 0x%s | %s | %d | %s | %d | 0 | %s |'%(ad.upper(),re.sub(r'\?\?_7|@NCreatureMode@@6B@|@@6B@','',nm).replace('CModeBase@CTCCreatureModeManager','CModeBase'),want,', '.join(sorted({g[8] for g in G[ad]})),want,' '.join('0x'+r.upper() for r in sorted(R))))
    for v in R.values():
        for m in re.finditer(r'0:(0[0-9a-f]{7}):(\?\?_E\S+) \[own',v[1]): sd[m[1]]=m[2].replace('??_E','??_G')
have=set(l.split()[2] for l in open(M+'tab.txt') if len(l.split())>4); miss=[a for a in G if a not in have and not set(G[a][0][9].split(','))-rows]; assert not miss,miss
open(M+'sdd.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(sd.items())))
print(n,'tables',len(rows),'rows',len(sd),'slot-0 rows'); T='\n'.join(out)
SDR=[l.split() for l in open(M+'../C_MODEDEL_1/src2.tsv')]
_nm=dict(l.split() for l in open(M+'../C_MODEDEL_1/sdd2.tsv')); assert {r[0] for r in SDR}<=rows
_X4=dict(l.split() for l in open(M+'../C_MODEDEL_1/sdd4.tsv')); _S4=[l.split() for l in open(M+'../C_MODEDEL_1/src4.tsv')]
EX='007409c0 008d7c20 008d9530 008e35f0 00742a80 0073a0a0 00740a60 008e3610'.split(); assert set(EX)<=rows
H0=[l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv').read().split('\n')[1:] if l]
XT='| Row | Name before | Name now |\n|---|---|---|\n'+'\n'.join('| 0x%s | `%s` | `%s` |'%(a.upper(),next(q[1] for q in H0 if q[0]==a),next(q[2] for q in H0 if q[0]==a)) for a in EX)
OUT=open(M+'../MT2OUT/in.txt').read().split(); assert len(OUT)==12
KT={l.split('\t')[5] for l in open(M+'tables.tsv')}; B31=[]
for a in OUT:
    s=[re.search(r' (\?\?_7\S+) retail (\w+) slots (\d+) (\w+)',l) for l in open(M+'../MT2OUT/vt6/now_%s.txt'%a) if ' retail ' in l]; s=[m for m in s if m]
    assert any(m[2] in KT and m[4]=='OK' for m in s),a; bad=[m[2] for m in s if m[4]!='OK']; assert bad in ([],['0122ffcc']),(a,bad)
    if bad: B31.append(a)
OT=' '.join('0x'+a.upper() for a in OUT); B3=' '.join('0x'+a.upper() for a in B31)
SD='| Row | Name | Included row |\n|---|---|---|\n'+'\n'.join('| 0x%s | `%s` | 0x%s |'%(a.upper(),_nm[a],b.upper()) for a,b in SDR)
HD=[('engine/CAnimFilterOf2Groups.h','FABLE_RETAIL_CANIMFILTEROF2GROUPS_INLINE_CTOR','the constructor 0x0073E9D0 with its body'),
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
NH='3Groups OutOfActionBase DragonGetHit DragonRearUp JackOfBladesScream ScorpionKingTailPlunge SleepBed Berserk CarryingWeaponStand'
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
3. two more modes, CModeBerserk and CModeCarryingWeaponStand, with their eight rows.

**No row outside the kit holds one of these {n} tables short.** Twelve rows outside the kit hold one: {OT}. They were compiled with the headers of this kit; the mode's table there has all slots of Fable.exe, with the right functions.

**Part 1: tables, slots before and after** (the two tables of part 3 are in the list too). The length was read in Fable.exe, up to the next word that is no code address: 12 slots, 13 for CModeCarryingWeaponStand, and 16 for the modes that put a creature out of action.

{T}

0x012673CC is the table of the base class CTCCreatureModeManager::CModeBase. 0x008D71D0 wrote it as `CModeBase@NCreatureMode`, a scope that none of the three PDBs has. Its deleting destructor 0x00739EE0 keeps its landed name `??_GCModeBase@CTCCreatureModeManager@@UAEPAXI@Z` (FableWin.pdb).

**Part 2: {len(SDR)} deleting destructors in slot 0 become thin rows.** Slot 0 of the other tables is the class's deleting destructor. These rows were landed as free functions with a made-up name (`..._CompositeScalarDeletingDestructor` or similar). The compiler writes such a function by itself beside the class table, so each row is now one `#include` of the file named below and has no code of its own. Each copy was compared with Fable.exe: same bytes, same callees. In Fable.exe slot 0 of the class table is the only reference to each of them, so no caller changes. C_MODEDEL_1 does the same for the tables of C_MODETAB_1.

{SD}

**Part 3: two more modes.** CModeBerserk (table 0x01267F00) and CModeCarryingWeaponStand (0x012856E4) stood in another group of A's list, because their landed names lack the namespace NCreatureMode. The constructors come with their only callers (the two Alloc functions), with the deleting destructors, and with the two functions of the tables that had a name without the namespace:

{XT}

All eight names are in the PDBs; for the deleting destructors that is Ego_r.pdb and FableWin.pdb. The deleting destructors are thin rows of the constructors, as in part 2. 0x008D9530 had local copies of the thing, its component map, the weapon and the mode; it uses the shared headers now. Its calls through slots 6 and 5 of the table are OnDeactivate() and OnActivate().

With them the made-up callee `DestructMember_00739db0` is gone from the landed rows; its other users are in part 2 and in C_MODEDEL_1.

**One table compared by hand.** `vtgate2.py` cannot place the table of CModeSitChair in 0x0073FEA0: it finds nine possible addresses in Fable.exe and calls that ambiguous, as at HEAD. The constructor stores 0x01267B74. All 12 slots of our table were compared with the 12 there; they are the same, and the next word is the text `SIT_`.

**Part 1: renamed homes.** Ten functions stand in these tables, or are called from them, under a wrong or made-up name. All ten new names are in all three PDBs.

| Row | Name before | Name now |
|---|---|---|
'''+''.join('| 0x%s | `%s` | `%s` |\n'%(q[0].upper(),q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv').read().split('\n')[1:-1]) if q[0] not in _nm and q[0] not in EX)+f'''
- Slots 13 and 14 of the out-of-action modes were GetOutOfActionRecoveryFrames and GetOutOfActionTimeSeconds, names that none of the three PDBs has. OnActivate 0x008D7270 hands the result of slot 13 to CTCDParticleEmitter::Create as the effect index, and multiplies the result of slot 14 with the frame rate.
- 0x00662020 returns StunnedParticle of the creature definition. In the PDBs it stands right before GetStunnedHealthThreshold and GetStunnedTimeSeconds, which are 0x00662030 and 0x00662040 in Fable.exe. The PDBs also have GetDazedParticleIndex. The definition has one index only, so the two functions have the same bytes, and Fable.exe keeps one of them for both callers.

**Local classes replaced by shared headers.** The function rows 0x008D6620, 0x008D6A10, 0x008D6A30, 0x008D7370, 0x008D7430, 0x008D7510, 0x008D7580, 0x008D8330, 0x00662020 and the destructors 0x008D71D0, 0x007420E0 and 0x0084B840 wrote their own copies of CThing, the smart pointers and the mode classes. They use the shared ones now. The constructors do the same, except 0x008D82B0, 0x008D7D60 and 0x008C35D0: each is the only row that needs its class, which stays in the file with the whole list of functions.

**Destructors.** 0x007420E0 and 0x0084B840 had a written destructor and `__declspec(novtable)`. Fable.exe stores no table of the class itself there, as an implicit destructor does, so both classes have the implicit one now. A small unused function in each file makes the compiler emit it, as in the landed 0x0073EAC0. 0x00739EE0 and 0x008C37C0 come from the file of their class's constructor, whose object emits them.

In 0x008D7580 the compiler put the destructor into the deleting destructor of the class (93 bytes, as at HEAD). Fable.exe calls it there (0x0073DA30, 30 bytes); `#pragma auto_inline(off)` around the destructor gives that.

**The deleting destructor of CAnimFilterBase** (0x0041CCE4, 29 bytes) is a size-optimised function in Fable.exe. The rows of this kit made a copy of 31 bytes, and their table 0x0122FFCC used it. They set FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27 of engine/CAnimFilterBase.h now, as C_MODETAB_1 does. The copies are equal to 0x0041CCE4 now.

The same holds for the deleting destructor of CIntelligentPointer<CThingCreatureBase> (0x004D6915, 28 bytes). Eight rows made a copy of 30 bytes for the table 0x0123E7D8; they set the landed switch FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 of engine/CIntelligentPointer.h, and the copies are equal now.

**Five lines in `rebuild/oracles/nohome_copies.tsv` are not needed any more:** 0x00743510, 0x007435E0, 0x007436B0 (booked by E1_MODESTAND_1), 0x0084B820 and 0x008E3570 (booked by E2_MODES_1), because these rows are the homes now. A kit can only add lines to that list; they do no harm and can be deleted by hand after the landing.

**NOHOME_BOOK.tsv has one line:** 0x0073E5F0 is the deleting destructor of CModeCarryingStandBase, slot 0 of the table 0x01267400 that 0x008D7C20 and 0x008E3610 write. The row still has a made-up name; the copy that these two write is equal to Fable.exe. The row takes its name with the other rows of this class, see Open work.

**New headers** (one class each, used by more than one row; the one of CModeCarryingWeaponStand also has its base CModeCarryingStandBase): engine/CAnimFilterOf3Groups.h and engine/NCreatureMode_CMode….h for '''+', '.join(NH.split()[1:])+f'''.

**Edited headers** (switches off by default, no change for a row that does not set them):

{ht}
**Tests.** Eight tests change. 0x00662020 and 0x008D6A30 are written new, because they called the old stand-in functions; they check the same as before (the value that comes back; one call each, in this order, with `false` and the thing). 0x008D6620, 0x008D6650, 0x008D6660, 0x008D6670, 0x008D6680 and 0x008D6A10 only take the new names.
**Table names that change in a row** (the rows named them otherwise before; the address is the same):

{TN}
[open]
- Left out: 0x0073D980, the constructor of NCreatureMode::CModeCarryingStandBase, is not landed. It stores the table 0x01267400 (at 0x0073D98D) and nothing calls it directly: 0x008D7C20 has it expanded in place. The table has 13 slots, slot 12 is _purecall; RTTI has the class as the base of CModeCarryingWeaponStand and CModeCarryingPlateStand. The new header engine/NCreatureMode_CModeCarryingWeaponStand.h declares the class.
- {len(B31)} rows outside the kit still make the 31-byte copy of the deleting destructor of CAnimFilterBase (0x0041CCE4 has 29 bytes) for slot 2 of the table 0x0122FFCC, as at HEAD: {B3}. The table itself has its three slots there. These rows belong to the work on that table.
- 0x008DE650 names slots 13 and 14 with the old names in one comment line. The row holds the table 0x0127851C, and its own kit changes the line.
- 0x008DB460, 0x008E1670 and 0x0080E400 call by the scope `CModeBase@NCreatureMode`. They follow in a later naming kit.
[subject]
land: {n} more creature-mode class tables have their whole list of functions
[body]
The constructors of these modes wrote class tables with one to eleven functions where Fable.exe has twelve or sixteen. The shared mode headers now declare the whole list, and every row that holds one of the tables uses them. Ten functions of the tables, the deleting destructors and the rows of two more modes take their names from the PDBs. No function changes.
[checks]
CHECKS?
''')
