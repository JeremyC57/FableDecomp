import re,sys,collections,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; M=L+'r/C_ACTION_5/'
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
sw,new=swlist.swl('C_ACTION_5'); g=collections.OrderedDict()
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
{n} class tables of the creature actions get their whole list of functions, second part
[intro]
Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has {len(rows)} rows: the constructors, copy functions (`Clone`) and other rows that hold one of the {n} tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81 or more. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

{out}
**Renamed homes.** {len(HN)} functions stand in these tables, or are called from the rows, under a wrong or made-up name. {pdbset.sentence(HN)}

{ren}
{pdbset.slot0('C_ACTION_5')}**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

{npl}
**A row becomes a thin row.** 0x006DF920, the implicit destructor of CCreatureAction_SheatheTrophy, had its own copy of three classes and an unused function that emits the destructor. It includes the file of 0x006DD980 (CCreatureAction_ShowToSheatheTrophy::FinishAction) now, whose object has the destructor and the whole class table 0x0125FB14, as the row of the deleting destructor 0x006DF9B0 already does.

**New headers** (one class each, used by more than one row):

{ne}

**Edited headers and new switches** (off by default, no change for a row that does not set them):

{ht}
**Right name against the old home name.** The rows call the constructor of CCreatureActionBase 0x00693B30 by its PDB name `??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z`, as at HEAD. The home still has an old name; C_SIG_3 gives it this one.

**Three callers join because they used an old name.** 0x007ED560 calls the constructor 0x007ED450, which gets its PDB name here. 0x0092A8A0 and 0x0092B3E0 call 0x00718710 and named it `??0CCreatureAction_AimMissileWeapon@@QAE@PAVCThingCreatureBase@@@Z`. AimMissileWeapon is a real class too, so the evidence for the other name: 0x00718710 stores the class table 0x012656A4, whose RTTI name is CCreatureAction_ReloadMissileWeapon, and `??0CCreatureAction_ReloadMissileWeapon@@QAE@AAVCThingCreatureBase@@@Z` is in Ego_r.pdb and FableWin.pdb. The home already has this name; the two rows take the class from the shared header now.

**0x0084B500 joins as a thin row.** It is the deleting destructor of CCreatureAction_ActivateQuest, slot 0 of the table 0x012752C4. At HEAD its own file makes it through a helper that copies an object, and so the object also holds a second copy of the copy constructor 0x0084C900, which its own row defines strongly. It includes the file of the constructor 0x00843F50 now, whose object writes the table and makes the deleting destructor with Fable.exe's bytes; the helper is gone.

The two rows also wrote the one-slot table of CIntelligentPointer<const CThing> (0x01237F1C) under the name of a local class, CIntelligentPointerConstThing. They take the pointer class from engine/CIntelligentPointer.h now; the bytes of both rows stay equal.

**0x0084C4E0, 0x006DF800 and 0x00843310 join because of a copy.** 0x0084C4E0 is CCreatureAction_PlayAnimationWithLookTurning::Clone; the other two are the ordinary constructors of CCreatureAction_UnsheatheToShowToSheatheTrophy and CCreatureAction_PerformExpressionExtended. Landed, each writes an unused copy of the deleting destructor of its class that differs from Fable.exe, because the destructor was declared as a written one or was not expanded. The homes of these functions (0x0084AC70, 0x006DF970, 0x0084B620) have their real names with this kit, so the copies would be outside copies that differ. One switch line, and in 0x00843310 the unused helper that 0x0084BE30 has too, make them equal.

**Two deleting destructors join as thin rows.** 0x006DF970 and 0x0084B620 are slot 0 of the tables of CCreatureAction_UnsheatheToShowToSheatheTrophy and CCreatureAction_PerformExpressionExtended. Each had a name of its own kind and its own body. Each includes the file of the copy constructor of its class (0x006DFC50, 0x0084BE30) now, whose object makes the function with Fable.exe's bytes.

**One line in VT_GONE.tsv.** 0x0084B500 wrote the table of CBaseIntelligentPointer, wrong at HEAD, and does not write it any more. 0x00A01C50, landed, writes it whole.

**One line in EXPECTED_MOVES.tsv written by hand.** 0x007ED420, the destructor of CCreatureAction_GiveMoneyToThing, keeps its stand-in name here, while the row 0x007ED560 calls it by its real name now. So the tracker shows it as a name with two spellings until C_ACTION_6, which renames the home.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.
[open]
- The other tables of the group ACTION are in C_ACTION_1, C_ACTION_2, C_ACTION_3, C_ACTION_6, C_ACTION_7 to C_ACTION_10, C_NYMPH_1, C_KRAKEN_1, C_SUMMONER_1 and in the kits of the other builders.
[subject]
land: {n} creature-action class tables have their whole list of functions
[body]
The constructors and copy functions of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. {len(HN)} functions of the tables get their real names. No function changes.
[checks]
CHECKS?
''')
