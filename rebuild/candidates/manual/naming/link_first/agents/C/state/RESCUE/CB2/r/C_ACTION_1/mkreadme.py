import re,sys,collections,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; M=L+'r/C_ACTION_1/'
sys.path.insert(0,L+'tools'); import swlist,pdbset
rows=open(M+'in.txt').read().split(); u=lambda a:'0x'+a.upper()
def tabs(k):
    D={}
    for a in rows:
        f=M+'vt6/%s_%s.txt'%(k,a)
        if not os.path.exists(f): continue
        cur=None
        for l in open(f):
            m=re.match(r'\S+\.obj (\?\?_7\S+) retail (\w+) slots (\d+) (\w+)',l)
            if m: cur=(a,m[2].lower()); D[cur]=[m[1],int(m[3]),m[4],0]
            elif cur and re.match(r'\s+\d+ BAD',l): D[cur][3]+=1
    return D
H,N=tabs('head'),tabs('now')
T=[l.rstrip('\n').split('\t') for l in open(L+'tt/act1.tsv')]+[['01264214','??_7CCreatureAction_SummonerFlameSlice@@6B@','81',''],['012753e4','??_7CCreatureAction_PickUpThingAtTable@@6B@','70',''],['0129007c','??_7CCreatureAction_RemoveFoodFromTable@@6B@','70',''],['01292d6c','??_7CCreatureAction_PickUpTankard@@6B@','70',''],['01296c9c','??_7CCreatureAction_StartEatingAtTable@@6B@','70','']]
out='| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows |\n|---|---|---|---|---|---|---|\n'; n=0; bad=[]
F=set(open(M+'out_of_kit.txt').read().split()) if os.path.exists(M+'out_of_kit.txt') else set()
for ad,nm,w,rs in T:
    R=[r for r in rows if (r,ad) in N]; assert R,(ad,nm)
    ns={N[r,ad][1] for r in R}; 
    if ns!={int(w)} or any(N[r,ad][2]!='OK' for r in R): bad.append((ad,nm,ns,[N[r,ad] for r in R]))
    hs=sorted({H[r,ad][1] for r in R if (r,ad) in H}); hb=sorted({H[r,ad][3] for r in R if (r,ad) in H}); n+=1
    fm=lambda x:', '.join(map(str,x)) if len(x)<4 else '%d to %d'%(x[0],x[-1])
    out+='| %s | %s | %s | %s | %s | %s | %s |\n'%(u(ad),nm[4:-5],w,fm(hs) or '-',fm(hb) or '-',w,' '.join(map(u,R)))
print('tables',n,'bad',bad)
extra=sorted({(k[1],v[0]) for k,v in N.items()}-{(t[0],t[1]) for t in T}); print('other tables in the rows:',[(e,sorted({N[k][2] for k in N if k[1]==e[0]}),[k[0] for k in N if k[1]==e[0]]) for e in extra])
HN=[l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv') if l.strip()]
ren='| Row | Name before | Name now |\n|---|---|---|\n'+''.join('| %s | `%s` | `%s` |\n'%(u(q[0]),q[1],q[2]) for q in HN)
sw,new=swlist.swl('C_ACTION_1'); g=collections.OrderedDict()
def what(h,s):
    if '_VT_' in s: return 'the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only'
    if s.endswith('COPYCTOR') or s.endswith('COPY_CTOR'): return 'declares the copy constructor'
    if s.endswith('CTOR_DECLARED'): return 'declares the constructor, which 0x006F5B50 defines'
    if s.endswith('INLINE_CTOR'): return 'the constructor with its body in the class'
    if s.endswith('_IMPLICIT_DTOR'): return 'leaves the destructor to the compiler, as Fable.exe has it (0x0066A4F0 is written by the compiler)'
    if s.endswith('_ADDFOODTOTABLE'): return 'the class CCreatureAction_AddFoodToTable with its constructor; declarations only'
    if s.endswith('_VIRTUALS'): return 'every virtual function of the class and the two other constructors'
    raise SystemExit(s)
ht='| Header | Switch | What it does | Rows that set it |\n|---|---|---|---|\n'
for h,s,r in sw:
    if not r: raise SystemExit('no row sets '+s)
    ht+='| %s | %s | %s | %s |\n'%(h,s,what(h,s),' '.join(map(u,r)) if len(r)<9 else '%d rows'%len(r))
lc=[l.rstrip('\n').split('\t') for l in open(M+'lcl.tsv')]; hdr={os.path.basename(h)[:-2] for h in new}
def cl(x): return ' '.join(x.split())
npl='| Row | Local classes at HEAD that are gone | Local classes that stay |\n|---|---|---|\n'+''.join('| %s | %s | %s |\n'%(u(q[0]),cl(q[1]),q[2] if q[2]!='-' else 'none') for q in lc if q[1]!='-')
ne='\n'.join('- %s'%h for h in new)
hc=['006f5530','006f5690','006f5790','006f5a40','006f5a70','006f5b00','006f5b20']; hn={'006f5530':'CCreatureAction_ScreamerDrainAttack','006f5690':'CCombatAction_StrikeResponseMazeDoForcePush','006f5790':'CCombatAction_StrikeResponseScorpionKing','006f5a40':'CCreatureAction_BanditKingGetHit','006f5a70':'CCreatureAction_HobbeSpellcasterAim','006f5b00':'CCreatureAction_NymphGetHit','006f5b20':'CCreatureAction_NymphGetHitDie'}
one=[q[0] for q in HN]
md=[l.split('\t')[0] for l in open(L+'extra/C_ACTION_1/MODEL.tsv').read().split('\n')[1:] if l]; assert len(md)==20
thin=' '.join(map(u,md)); eq={l.split('\t')[0] for l in open(L+'w_C_ACTION_1/C_ACTION_1/_work/EQUIV.tsv') if re.match('[0-9a-f]{8}\t',l)}; assert eq<=set(rows)|set(md),eq-set(rows)-set(md); neq=len(eq); assert set(md)-eq=={'008be170'},set(md)-eq; nh=len({h for h,_,_ in sw}|set(new))
open(M+'readme.txt','w').write(f'''[title]
{n} class tables of the creature actions get their whole list of functions, first part
[intro]
Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** Two destructor names change places: `??1CCombatAction_GenericStrikeResponseBase@@UAE@XZ` moves from 0x0066A510 to 0x0066A4F0, and 0x0066A510 becomes `??1CCombatAction_GenericStrikeResponse@@UAE@XZ` (reason below); after the kit no binding line has the old pair. The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has {len(rows)} rows: the constructors, copy functions (`Clone`) and other rows that hold one of the {n} tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

{out}
**Tables that stay wrong in a row of the kit:** the table of CBaseIntelligentPointer (0x0129C95C, one slot) in 0x006DF7C0. The home of its deleting destructor, 0x00A01C50, has the destructor expanded (54 bytes), because it stands in the file that defines the destructor 0x00A01C10. This row's file only has the declaration, so its copy calls the destructor (30 bytes), as at HEAD. All other tables of the row are right now.

**Renamed homes.** {len(HN)} functions stand in these tables, or are called from the rows, under a wrong or made-up name. {pdbset.sentence(HN)}

{ren}
**Seven constructors change from strong to pick-any (HOME_CHANGE.tsv), with the agreement of account A (their MAY list, 4c60e79468):**

{chr(10).join('- %s %s'%(u(a),hn[a]) for a in hc if a not in ('0066a4f0','0066a510'))}

In Fable.exe the factory of the creature actions 0x006F5C10 has all seven expanded in place, so their bodies were visible in its file. Ego_d.pdb has all seven in creature_action_register.obj, the object of the factory. Nothing in Fable.exe calls the separate copies. The class in the shared header has the constructor with its body behind a switch; the row and the factory set it. 0x008BBB10 (CCreatureAction_CastWillDrainLifeSpell) is not one of them: it stays a strong function, declared in the header and defined in its own row only.

**Three more constructors change from strong to pick-any (HOME_CHANGE.tsv), with the agreement of account A (their MAY list, 28f176b6f3):**

| Address | Constructor of | Source files that have the body expanded in place (objects of both PDBs for the function around each store of the class table) | File that includes it now |
|---|---|---|---|
| 0x00906AC0 | CCreatureAction_CombatIdle | combat_sequence_bandit, combat_sequence_whisper, ai_state_group_maze, ai_state_group_jack_of_blades_stage1 | 0x00906940, CCombatSequence_BanditIdleMiddle::OnCreate |
| 0x00906B00 | CCreatureAction_CombatBoast | combat_sequence_bandit (0x00906A25), combat_sequence_whisper (0x0090A0F5) | 0x009069E0, CCombatSequence_BanditBoast::OnCreate |
| 0x008AE160 | CCreatureAction_InterruptableMidAttack | combat_sequence_bandit, combat_sequence_villager, combat_sequence_whisper; its own copy stands in game_script_interface_actions | 0x0090A1F0, a row of this kit |

A body that several source files expand was written in the class. In FableWin.pdb the constructor of CombatBoast stands behind its first user, CCombatSequence_BanditBoast::OnCreate, and the Initialise functions of CombatIdle and CombatBoast stand in another object, combat_action.obj. The stores in creature_action_register belong to default and copy constructors and prove nothing. At HEAD each of the three names was defined twice: strongly by its own row, and as a pick-any copy by the rows that expand it. Now each is a thin row of a file whose object makes the function with Fable.exe's bytes.

**0x009537B0 becomes a thin row and stays strong.** At HEAD the constructor of CCreatureAction_DragonBurninateInto was defined strongly in two files, its own and that of 0x00951430, its one caller. It includes the file of 0x00951430 now. The copy of `vector<C3DVector>::_M_insert_overflow` (home 0x0066E370) in that file differed from Fable.exe at HEAD. The file sets the two STLport switches of its neighbour 0x00951070 (`FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26`, `FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE`), and the copy is equal now. Its own second definition of `CAIStateGroup_JackDragon::IsStillRunnable` (home 0x0094FDF0) is gone too: Fable.exe expands that function at both places in 0x00951430, and the file writes the two conditions out. An `inline` and a forced-inline body were tried first: the calls were expanded, but the object still held a copy of the function.

**Three rows declare the destructor of CCombatActionBase.** 0x008B8260, 0x008B8310 and 0x008F5740 keep a local class for it (reasons in the list of local classes). Without the declaration their objects would make a second, different copy of `??1CCombatActionBase@@UAE@XZ` (0x0062E900) or of a deleting destructor.

**Two tables leave the object of 0x006DF8C0 (VT_GONE.tsv).** It includes the file of 0x006DFCB0 now, which does not write the tables of CIntelligentPointer<CThing> (0x01238C6C) and CCreatureAction_ShowTrophy (0x0125F7B4). 0x006DF7C0, a row of this kit, writes both whole.

{pdbset.slot0('C_ACTION_1')}The three Clone rows 0x00923BB0, 0x0094B6A0 and 0x0096D4D0 also write a copy of such a function. At HEAD the copy has other bytes than Fable.exe; on the shared headers it is equal. 0x006F5B50, the constructor of CCreatureAction_SummonerFlameSlice, wrote a table with one function; it stays a strong function: the shared header declares it behind a switch that only this row sets, and the factory goes on expanding the inline form.

**Two destructors were bound the wrong way round.** 0x0066A4F0 and 0x0066A510 stand side by side and have the same 22 bytes. At HEAD the name `??1CCombatAction_GenericStrikeResponseBase@@UAE@XZ` was bound to 0x0066A510, through the call in CThingCreatureBase::ReactToGenericStrike (0x00667450). Fable.exe calls 0x0066A4F0 from seven places, all of them deleting destructors of classes that stand over GenericStrikeResponseBase, and all seven are rows of this kit: it is the destructor of that base class. 0x0066A510 has one caller, 0x00667450 (at 0x00667B19), where a local CCombatAction_GenericStrikeResponse ends: it is `??1CCombatAction_GenericStrikeResponse@@UAE@XZ`. FableWin.pdb has both names in the object of that file (thing_creature_base.obj). With the implicit destructor in the header the object of 0x00667450 writes both functions with the bytes of Fable.exe, but its copy of `?Release@?$CDefPointer@$$CBVCExplosionDef@@@@QAEXXZ` (0x004D6AD8) has other bytes than Fable.exe, at HEAD too. So 0x0066A4F0 stands on the shared headers with an unused helper that makes the compiler write both destructors, and 0x0066A510 is a thin row of that file. **Both change from strong to pick-any (HOME_CHANGE.tsv):** compiler-generated in Ego_r.pdb and FableWin.pdb (tpi_flags.py), implicit form, no store of a class table (owner rule 2026-12-19). 0x00868330 and 0x008C3B10 call 0x0066A4F0 under its own name now. They keep their own stand-in names: they are slot 0 of the tables 0x012771FC and 0x012808EC, which are not in this kit.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

{npl}
**New headers** (one class each, used by more than one row):

{ne}

**Edited headers and new switches** (off by default, no change for a row that does not set them):

{ht}
**Right name against the old home name.** The rows call the constructor of CCreatureActionBase 0x00693B30 by its PDB name `??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z`, as at HEAD. The home still has an old name; C_SIG_3 gives it this one.

**0x008440C0 changes together with its callers.** The constructor of CCreatureAction_PickUpThingAtTable gets its PDB name, with references, the animation name and the creature mode in place of two numbers. Fable.exe calls it six times; the four calls in landed rows (0x00922EE0, 0x00947B70, 0x00967930 and 0x0096C9A0) all use the new name now, and the other two (0x00966867, 0x0096C7D7) are in functions that are not landed. In 0x0096C9A0 the table 0x01296C9C belongs to CCreatureAction_StartEatingAtTable (its RTTI name); the row had a made-up class name for it, and a wrong base class for CCreatureAction_StopEatingAtTable (0x0096C820 calls the constructor of CCreatureAction_PutDownThingAtTable). The modes 39 and 40 are MODE_DRINKING_FROM_TANKARD and MODE_EATING_AT_TABLE in engine/NCreatureMode.h.

**Twenty rows outside the plan of the kit join it.** They are thin rows: comments and the `#include` of one file, no code. 17 include 0x006F5C10 (the factory), and one each includes 0x0074ACE0 (0x0074DE10), 0x008BEB40 (0x008BE170) and 0x00967930 (0x00968040), four parents in all, and all four are rows of the kit. The parent's object has the longer tables now, so the object of the thin row has them too. Their files do not change and their own function is proven equal to Fable.exe (LEAFEQ.tsv). The rows: {thin}. No switch reaches a row outside the kit: of the rows that include one of the {nh} changed headers, {neq} have a different text after the preprocessor, and each of them is a row of the kit or one of these twenty. One of the twenty, 0x008BE170, is not among the {neq}: it joined earlier in the build, because the kit changes the file that it includes.

**0x009236C0 joins because it calls two renamed constructors.** CAIStateGroup_ServeFood::Update called 0x00922EE0 (CCreatureAction_RemoveFoodFromTable) and 0x00922F50 by old names of local classes. 0x00922F50 stores the table 0x012901B4, whose RTTI name is CCreatureAction_AddFoodToTable, and FableWin.pdb has that constructor; the row called it by the name of another class. The two classes come from the shared headers now, CCreatureAction_AddFoodToTable behind a switch in engine/CCreatureAction_Tankard.h, declarations only. The row writes no class table of its own.

**One catalog name.** 0x0066A4F0 has the stand-in name `_global::Dtor_SharedBaseOf7_0066a4f0` in the catalog; ORACLE_EDITS.tsv gives it the name of the destructor above. The build's own tracker check does not read that file, so it reports one difference for this row (catalog stand-in in place of a PDB name).

**Tests.** Two tests change. 0x00718710 and 0x008BEB40 link the row's class table against stand-ins for its functions; the table has one more function now, so each test gets one more stand-in. They check the same as before.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.
[open]
- 0x0092A8A0 and 0x0092B3E0 call 0x00718710 by the name of another class, `??0CCreatureAction_AimMissileWeapon@@QAE@PAVCThingCreatureBase@@@Z`. Both rows belong to C_ACTION_5, which replaces it. The home keeps its name `??0CCreatureAction_ReloadMissileWeapon@@QAE@AAVCThingCreatureBase@@@Z`.
- 0x012781FC (CCreatureAction_SitDown, rows 0x008AB9D0 and 0x008AE2A0) stays short. On the shared header the two rows are byte-equal and their table is right, but the copy of the deleting destructor has 43 bytes and the home 0x008AC330 has 95. The compiler does not expand the destructor of a member in our copy. The kit leaves the two rows as they are at HEAD, because a new copy that differs is not allowed.
- 0x012906F4 (CCreatureAction_Kraken…, rows 0x00924C70, 0x009253C0 and 0x00925CB0) and the summoner actions: the PDBs have these classes in an anonymous namespace. They need one shared file per family and follow in a kit of their own.
- The other tables of the group ACTION follow in C_ACTION_2 to C_ACTION_10 and in the kits of the other builders.
[subject]
land: {n} creature-action class tables have their whole list of functions
[body]
The constructors, copy functions and the factory of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. {len(HN)} functions of the tables get their real names. No function changes.
[checks]
CHECKS?
''')
