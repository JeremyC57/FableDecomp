import re,sys,collections,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; M=L+'r/C_ACTION_6/'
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
T=[l.rstrip('\n').split('\t') for l in open(M+'tabs.tsv')]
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
sw,new=swlist.swl('C_ACTION_6'); g=collections.OrderedDict()
def what(h,s):
    if '_VT_' in s: return 'the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only'
    if s.endswith('COPYCTOR') or s.endswith('COPY_CTOR'): return 'declares the copy constructor'
    if s.endswith('_CTOR_BODY'): return 'the constructor with its body in the class'
    if s.endswith('INLINE_CTOR'): return 'the constructor with its body in the class'
    if s.endswith('_CTOR'): return 'declares the constructor'
    if s.endswith('_CONSTRUCTORS'): return 'declares the constructors of the class (and Clone where the class had none)'
    if s.endswith('_IMPLICIT_DTOR'): return 'no written destructor: the compiler writes it, as in Fable.exe'
    if s.endswith('_TYPED_MEMBERS'): return 'the members with the types of Ego_r.pdb in place of byte arrays'
    if s.endswith('_CLONE_INITIALISE'): return 'declares Clone and Initialise'
    print('WHAT?',h,s); return 'WHAT?'
ht='| Header | Switch | What it does | Rows that set it |\n|---|---|---|---|\n'
for h,s,r in sw:
    if not r and '_VT_' not in s: raise SystemExit('no row sets '+s)
    ht+='| %s | %s | %s | %s |\n'%(h,s,what(h,s),(' '.join(map(u,r)) if len(r)<9 else '%d rows'%len(r)) if r else 'none by itself: the switch of a derived class sets it')
lc=[l.rstrip('\n').split('\t') for l in open(M+'lcl.tsv')]; hdr={os.path.basename(h)[:-2] for h in new}
def cl(x): return ' '.join(x.split())
npl='| Row | Local classes at HEAD that are gone | Local classes that stay |\n|---|---|---|\n'+''.join('| %s | %s | %s |\n'%(u(q[0]),cl(q[1]),q[2] if q[2]!='-' else 'none') for q in lc if q[1]!='-')
ne='\n'.join('- %s'%h for h in new)
one=[q[0] for q in HN]
open(M+'readme.txt','w').write(f'''[title]
{n} class tables of the creature actions get their whole list of functions, third part
[intro]
Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has {len(rows)} rows: the constructors, copy functions (`Clone`) and other rows that hold one of the {n} tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81 or more. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

{out}
**Renamed homes.** {len(HN)} functions stand in these tables, or are called from the rows, under a wrong or made-up name. {pdbset.sentence(HN)}

{ren}
{pdbset.slot0('C_ACTION_6')}**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

{npl}
**Five constructors and one destructor change from strong to pick-any (HOME_CHANGE.tsv), with the agreement of account A (their MAY list: 1c90ef17bf; f50f7fdc38 for 0x008C38B0; 221e99fb7c for 0x007ED420; 38e3487f63 for 0x00982210):**

| Address | Constructor of | Its object in FableWin.pdb | Object of the class's Initialise | File that includes it now |
|---|---|---|---|---|
| 0x008E4800 | CCreatureAction_ForcePushOutOf | creature_modes | creature_action_will | 0x008DFF50, CModeChargeForcePush::FrameUpdate, a row of this kit |
| 0x00953750 | CCreatureAction_DragonFireBlastForward | ai_state_group_dragon | combat_action_dragon | 0x00953A00, the deleting destructor of the class |
| 0x0074DD20 | CCreatureAction_UndeadIdleUnderground | tc_creature_generator (Ego_r.pdb too) | combat_action_undead | 0x008EC700, CCreatureAction_UndeadReturnToEarth::FinishAction, a row of this kit |
| 0x00982210 | CCreatureAction_SendMessage | ai_state_group_actions (Ego_r.pdb too: class table and Clone) | creature_action (its PerformAction) | its own file, with the body in the class |
| 0x008C38B0 | CCombatAction_WillForcePushInto | combat_action_rival_heroes (Ego_r.pdb too) | combat_action_rival_heroes | 0x00974110, CAIStateGroup_JackOfBladesBase::Summon, a row of this kit |

The constructor, the copy constructor, the deleting destructor and Clone of the first three classes stand in the object of the code that uses them, and Initialise in the object of the class. So the constructor was written in the class, not in the class's own source file. 0x008EC700 stands in another object, combat_action_undead.obj, than the separate copy of 0x0074DD20, and has the body expanded in place. The same holds for 0x008C38B0: 0x00974110 stands in ai_state_group_jack_of_blades_stage1.obj and has the body expanded in place. That class has a second user constructor, with two creatures. The expansion (0x009745FE to 0x00974654) is the one with one creature: it calls the base constructor 0x00858030 with the owner and 150, and the other one would call 0x00857F30. The file of 0x00974110 sets `FABLE_RETAIL_WHISPER_JUMP_FILTERS_PASS30` now, so that its copies of 0x008AABC0 and 0x008AB710 (the distance filter) are equal to Fable.exe; at HEAD they differed. At HEAD each name was defined twice: strongly by its own row, and as a pick-any copy by the rows that expand it. Now each is a thin row of a file whose object makes the function with Fable.exe's bytes.

0x00982210 has one call in Fable.exe, 0x00981213 in 0x009810B0 (CAIStateGroupBase::AIAction_FindAGuardAndGiveMessage), and is not expanded there. At HEAD there are two strong definitions of it: its own row and a copy with `__declspec(noinline)` in 0x009810B0, whose register use needs the body in the same file. With the body in the class both rows stay equal without `noinline`.

0x007ED420 is the implicit destructor of CCreatureAction_GiveMoneyToThing (both PDBs mark it as compiler-made). Its caller 0x007ED560 (CTCCarriedActionUseGoldBag::OnActionUse) builds the action with 0x007ED450, gives it to SetCurrentAction 0x006644F0 and destroys it with the call at 0x007ED677. The row is a thin row of 0x007ED560 now, whose object writes the function. The deleting destructor 0x007ED4E0 does not call it.

**New headers** (one class each, used by more than one row):

{ne}

**Edited headers and new switches** (off by default, no change for a row that does not set them):

{ht}
**Two constructors become thin rows.** 0x008BD220 (CCreatureAction_ReleaseAndLoopDivineWrathSpell) and 0x008BD390 (CCreatureAction_ReleaseAndLoopUnholyPowerSpell) hold the constructor of their base class expanded in place. Ego_r.pdb and FableWin.pdb have base and derived constructor in one object, creature_action_will.obj. So the files of the base constructors 0x008BD170 and 0x008BD2E0 hold both functions now, in the order of Fable.exe, and the two rows include them. No constructor is inline in a header, and no home changes its kind.

**Right name against the old home name.** The rows call two constructors of CCombatActionBase by their PDB names: 0x00857F30 `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z` and 0x00857E40 `??0CCombatActionBase@@IAE@J@Z`. The homes still have old names; C_SIG_4 gives them these.

**Three callers join because they used the name of another class.** 0x007ED0A0 (CTCCarriedActionUseDrop::OnActionUse) calls 0x007ECFD0 and 0x00933BB0 (CAIStateGroup_MinionMotherProtectFamily::Update) calls 0x00933CC0; both named it the constructor of CCreatureAction_AlertToPlayer. 0x00967B40 (CAIStateGroup_TavernServer::FillTankard) calls 0x00842A80 and 0x00842AF0 as FillTankardFromJug and PutDownJug. C_ACTION_5 has the class tables that these constructors store; they belong to CCreatureAction_DropWeapon, CCreatureAction_CallSpouseHome, CCreatureAction_StartFillingTankard and CCreatureAction_StopFillingTankard. The three rows take the classes from the shared headers now.

**Tests.** Two tests change, because each called the stand-in that its row had before. The test of 0x0085BAF0 calls CCreatureActionHeroJump::FinishAction now and checks the same: one call of GetPItem, then one of the base's FinishAction. The test of 0x0085B8A0 had a copy of the function in itself; it calls the row's IsPreventingNormalMovement now and checks the same two cases. The other tests are unchanged. Every row's test was run with the new text and passes.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.
[open]
- 0x009810B0 also writes two one-slot tables whose function has its real name in the row but an old name at its home, as at HEAD: 0x0128FD20 (home 0x00916A50, renamed in C_ACTION_9) and 0x01299350 (home 0x009825F0, `??RCAIFilter_NoOtherYellForHelp@@UBE_NXZ` in the PDBs; claimed for another kit).
- The other tables of the group ACTION are in C_ACTION_1, C_ACTION_2, C_ACTION_3, C_ACTION_5, C_ACTION_7, C_NYMPH_1, C_KRAKEN_1, C_SUMMONER_1 and in the kits of the other builders.
[subject]
land: {n} creature-action class tables have their whole list of functions
[body]
The constructors and copy functions of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. {len(HN)} functions of the tables get their real names. No function changes.
[checks]
CHECKS?
''')
