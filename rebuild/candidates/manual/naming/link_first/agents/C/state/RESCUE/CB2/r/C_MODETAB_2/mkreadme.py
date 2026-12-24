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
SD='| Row | Name |\n|---|---|\n'+'\n'.join('| 0x%s | `%s` |'%(a.upper(),b) for a,b in sorted(sd.items()))
HD=[('engine/CAnimFilterOf2Groups.h','FABLE_RETAIL_CANIMFILTEROF2GROUPS_INLINE_CTOR','the constructor 0x0073E9D0 with its body'),
('engine/CAnimFilterOfGroup.h','FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR_CALLS_GETCRC','the inline constructor calls GetCRC of CCharString in place of holding its body'),
('engine/CTCWillResponse.h','FABLE_RETAIL_CTCWILLRESPONSE_EPICSPELLABLE_SET','declares SetThingIsEpicSpellable 0x007E4330'),
('engine/CThingCreatureBase.h','FABLE_RETAIL_CTHINGCREATUREBASE_GETSTUNNEDPARTICLEINDEX','declares GetStunnedParticleIndex 0x00662020'),
('engine/NCreatureMode_CModeBriarRoseTeleportIntangible.h','FABLE_RETAIL_NCREATUREMODE_CMODEBRIARROSETELEPORTINTANGIBLE_VTABLE','declares slots 4 to 6'),
('engine/NCreatureMode_CModeDragonHover.h','FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_FILTER_PROTECTED','Filter protected in place of private (the derived class assigns it)'),
('engine/NCreatureMode_CModeGuildmasterPowerUpHeal.h','FABLE_RETAIL_CMODEGUILDMASTERPOWERUPHEAL_MEMBERS','slot 4, and the members of Ego_r.pdb (the class had none)'),
('engine/NCreatureMode_CModeGuildmasterPowerUpShield.h','FABLE_RETAIL_CMODEGUILDMASTERPOWERUPSPEED_IMPLICIT_DTOR','CModeGuildmasterPowerUpSpeed: slot 4, no written destructor'),
('engine/NCreatureMode_CModeIceTrollGroundSmashIcicleAssault.h','FABLE_RETAIL_ICICLE_ASSAULT_VTABLE','declares slots 2, 4, 5, 11 and the constructor with two arguments'),
('engine/NCreatureMode_CModeScreamerAggressive.h','FABLE_RETAIL_NCREATUREMODE_CMODESCREAMERAGGRESSIVE_TARGET_CTOR','declares the constructor with two arguments'),
('engine/NCreatureMode_CModeSitFloor.h','FABLE_RETAIL_NCREATUREMODE_CMODESITTAVERNSTOOL_CTOR','CModeSitTavernStool: slot 4, Filter with its type, no written destructor')]
ht='| Header | Switch | What it does | Rows that set it |\n|---|---|---|---|\n'
for h,s,w in HD:
    R=[r for r in sorted(rows) if re.search(r'#define %s\b'%s,open(M+'e/%s.cpp'%r,errors='replace').read())]; assert R,s; assert s in open(M+'inc/'+h,errors='replace').read(),s; ht+='| %s | %s | %s | %s |\n'%(h,s,w,' '.join('0x'+r.upper() for r in R))
NH='3Groups OutOfActionBase DragonFireBeam DragonGetHit DragonRearUp JackOfBladesScream ScorpionKingTailPlunge SleepBed'
TP=sorted({tuple(l.rstrip('\n').split('\t')) for g in ('b_pairs.tsv','pairs.tsv') if __import__('os').path.exists(M+g) for l in open(M+g) if '\t??_7' in l and l.split('\t')[1]!=l.split('\t')[2]})
TN='| Row | Table | Name before | Name now |\n|---|---|---|---|\n'+'\n'.join('| 0x%s | 0x%s | `%s` | `%s` |'%(q[0].upper(),q[3].upper(),q[1],q[2]) for q in TP) if TP else 'PAIRS?'
open(M+'readme.txt','w').write(f'''[title]
{n} class tables of the creature modes get their whole list of functions, second part
[intro]
Account C link-first kit, from A's list of wrong and short class tables (group MODE). No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** The rows below wrote class tables that were too short: the local class, or the switches of the shared headers, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. All rows that hold one of these {n} tables are in this kit. C_MODETAB_1 has the other 33 tables of the group.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address: 12 slots, and 16 for the modes that put a creature out of action.

{T}

0x012673CC is the table of the base class CTCCreatureModeManager::CModeBase. 0x008D71D0 wrote it as `CModeBase@NCreatureMode`, a scope that neither PDB has. Its deleting destructor 0x00739EE0 keeps its landed name `??_GCModeBase@CTCCreatureModeManager@@UAEPAXI@Z` (FableWin.pdb).

Slot 0 of the other tables is the class's deleting destructor. These rows are landed under a stand-in name (`..._CompositeScalarDeletingDestructor` or similar), so the name of the slot has no home yet; the address and the body are right. They take their names in the kits for all deleting destructors:

{SD}

**Names.** Ten functions stand in these tables, or are called from them, under a wrong or made-up name. All ten new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
'''+''.join('| 0x%s | `%s` | `%s` |\n'%(q[0].upper(),q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv').read().split('\n')[1:-1]))+f'''
- Slots 13 and 14 of the out-of-action modes were GetOutOfActionRecoveryFrames and GetOutOfActionTimeSeconds, names that no source has. OnActivate 0x008D7270 hands the result of slot 13 to CTCDParticleEmitter::Create as the effect index, and multiplies the result of slot 14 with the frame rate.
- 0x00662020 returns StunnedParticle of the creature definition. In both PDBs it stands right before GetStunnedHealthThreshold and GetStunnedTimeSeconds, which are 0x00662030 and 0x00662040 in Fable.exe. The PDBs also have GetDazedParticleIndex. The definition has one index only, so the two functions have the same bytes, and Fable.exe keeps one of them for both callers.

**Local classes replaced by shared headers.** The function rows 0x008D6620, 0x008D6A10, 0x008D6A30, 0x008D7370, 0x008D7430, 0x008D7510, 0x008D7580, 0x008D8330, 0x00662020 and the destructors 0x008D71D0, 0x007420E0 and 0x0084B840 wrote their own copies of CThing, the smart pointers and the mode classes. They use the shared ones now. The constructors do the same, except 0x008D82B0, 0x008D7D60 and 0x008C35D0: each is the only row that needs its class, which stays in the file with the whole list of functions.

**Destructors.** 0x007420E0 and 0x0084B840 had a written destructor and `__declspec(novtable)`. Fable.exe stores no table of the class itself there, as an implicit destructor does, so both classes have the implicit one now. A small unused function in each file makes the compiler emit it, as in the landed 0x0073EAC0. 0x00739EE0 and 0x008C37C0 come from the file of their class's constructor, whose object emits them.

**The deleting destructor of CAnimFilterBase** (0x0041CCE4, 29 bytes) is a size-optimised function in Fable.exe. The rows of this kit made a copy of 31 bytes, and their table 0x0122FFCC used it. They set FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27 of engine/CAnimFilterBase.h now, as C_MODETAB_1 does. The copies are equal to 0x0041CCE4 now.

**New headers** (one class each, used by more than one row): engine/CAnimFilterOf3Groups.h and engine/NCreatureMode_CMode….h for '''+', '.join(NH.split()[1:])+f'''.

**Edited headers** (switches off by default, no change for a row that does not set them):

{ht}
**Tests.** Eight tests change. 0x00662020 and 0x008D6A30 are written new, because they called the old stand-in functions; they check the same as before (the value that comes back; one call each, in this order, with `false` and the thing). 0x008D6620, 0x008D6650, 0x008D6660, 0x008D6670, 0x008D6680 and 0x008D6A10 only take the new names.
**Table names that change in a row** (the rows named them otherwise before; the address is the same):

{TN}
[open]
- 0x008DE650 names slots 13 and 14 with the old names in one comment line. The row holds the table 0x0127851C, and its own kit changes the line.
- 0x008DB460, 0x008E1670 and 0x0080E400 call by the scope `CModeBase@NCreatureMode`. They follow in a later naming kit.
[subject]
land: {n} more creature-mode class tables have their whole list of functions
[body]
The constructors of these modes wrote class tables with one to eleven functions where Fable.exe has twelve or sixteen. The shared mode headers now declare the whole list, and every row that holds one of the tables uses them. Ten functions take their names from the PDBs. No function changes.
[checks]
CHECKS?
''')
