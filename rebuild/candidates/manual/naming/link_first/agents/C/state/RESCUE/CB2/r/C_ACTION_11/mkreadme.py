import re,sys,collections,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; M=L+'r/C_ACTION_11/'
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
sw,new=swlist.swl('C_ACTION_11'); g=collections.OrderedDict()
def what(h,s):
    if '_VT_' in s: return 'the whole list of virtual functions, in the order of the FableWin.pdb class record; declarations only'
    if s.endswith('COPYCTOR') or s.endswith('COPY_CTOR'): return 'declares the copy constructor'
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
{n} class tables of the creature actions get their whole list of functions: Kraken tentacle, Summoner and SitDown actions
[intro]
Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has {len(rows)} rows: the constructors, copy functions (`Clone`) and other rows that hold one of the {n} tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81 or more. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

{out}
**Renamed homes.** {len(HN)} functions stand in these tables, or are called from the rows, under a wrong or made-up name. {pdbset.sentence(HN)}

{ren}
{pdbset.slot0('C_ACTION_11')}**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

{npl}
**Eight homes change from strong to pick-any (HOME_CHANGE.tsv), on account A's list since 2026-12-25 15:55 UTC:**

| Address | Function | Its object in FableWin.pdb | Object of the class's own functions | Expanded in |
|---|---|---|---|---|
| 0x00925250 | constructor of CCreatureAction_TentacleRise | ai_state_group_kraken_attack | combat_action_kraken_tentacle | 0x00925170 |
| 0x009252C0 | constructor of CCreatureAction_TentacleStrikeInto | ai_state_group_kraken_attack | combat_action_kraken_tentacle | 0x009251E0 |
| 0x008E4B80 | constructor of CCreatureAction_SummonerDead | creature_modes | combat_action_summoner | 0x008DFEF0 |
| 0x008CC370 | constructor of CCreatureAction_SheatheWeapons | combat_action_summoner (both PDBs) | combat_action | 0x008CBF00 |
| 0x008CF920 | constructor of CCreatureAction_TentacleIdle | combat_action_kraken_tentacle | the same | 0x009250F0, another source file |
| 0x008ABAA0 | destructor of CCreatureAction_SitDown | attribute 0x107 (made by the compiler) in both PDBs | | |
| 0x008CF990 | constructor of CCreatureAction_TentacleStrikeLoop | combat_action_kraken_tentacle | the same | 0x008CF700 |
| 0x008CFA10 | constructor of CCreatureAction_TentacleStrikeOutOf | combat_action_kraken_tentacle | the same | 0x008CF7D0 |

The first four stand in the object of the code that uses them, so they were written in the class. For 0x008CF920 the constructor and the class's own functions are in the same object, so its proof is the expansion in 0x009250F0 alone, a function of another source file. For 0x008CF990 and 0x008CFA10 the proof is the order in Fable.exe: the file's own functions are 0x008CF2A0 to 0x008CF8F0, and the last one is the constructor of CCreatureAction_TentacleStrikeGetHit. Behind them stand only functions made on demand: 0x008CF920, 0x008CF990 and 0x008CFA10, each with the small virtual functions of its class, then those of TentacleStrikeGetHit without a constructor. Ego_r.pdb agrees for CCreatureAction_TentacleStrikeLoop: the constructor of TentacleStrikeGetHit is number 11 there, directly behind the own functions, and the one of TentacleStrikeLoop number 14, between the small virtual functions of two classes. The order in FableWin.pdb proves nothing and is not used. 0x008CF8F0 is an ordinary function of the file and stays strong.

**CCreatureAction_SummonerSheatheWeapon.** 0x008CBF00 is its constructor (RTTI of the table 0x0128360C). Its base is CCreatureAction_SheatheWeapons, whose constructor (home 0x008CC370) is expanded there: the store of 0 at +0x114 in 0x008CBF00 is that constructor's PlayedSound(false). engine/CCreatureAction_SummonerSheatheWeapon.h shows that base.

**New headers** (one class each, used by more than one row):

{ne}

**Edited headers and new switches** (off by default, no change for a row that does not set them):

{ht}
**0x008CF8F0 keeps its size mode.** At HEAD the whole file of this constructor is size-mode code, so its deleting destructor was not the one of Fable.exe (0x008CFB20, speed mode). Now only the constructor is in size mode, and an unused inline function in front of it (`Fidelity: scaffolding, not retail`) gives the deleting destructor speed mode. The copy equals its home.

**Right name against the old home name.** 0x008CBD90 calls the constructor of CCombatActionBase 0x00857F30 by its PDB name `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z`. The home still has an old name; C_SIG_4 gives it this one.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.
[open]
- 0x0090F830 calls the constructor of CCreatureAction_SitDown under its old spelling; the row is in C_SIG_5.
- The other tables of the group ACTION are in C_ACTION_1 to C_ACTION_10, C_NYMPH_1, C_KRAKEN_1, C_SUMMONER_1 and in the kits of the other builders.
[subject]
land: {n} creature-action class tables have their whole list of functions
[body]
The constructors and copy functions of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. {len(HN)} functions of the tables get their real names. No function changes.
[checks]
''')
