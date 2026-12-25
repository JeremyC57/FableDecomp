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
thin=' '.join(map(u,md)); eq={l.split('\t')[0] for l in open(L+'w_C_ACTION_1/C_ACTION_1/_work/EQUIV.tsv') if re.match('[0-9a-f]{8}\t',l)}; assert eq<=set(rows)|set(md),eq-set(rows)-set(md); neq=len(eq); nh=len({h for h,_,_ in sw}|set(new))
open(M+'readme.txt','w').write(f'''[title]
{n} class tables of the creature actions get their whole list of functions, first part
[intro]
Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** The rows below wrote class tables that were too short or named functions that no landed row has: the local class, or the shared header, left out functions that Fable.exe has in the table. A call through a missing slot would read the bytes behind the table. The kit has {len(rows)} rows: the constructors, copy functions (`Clone`) and other rows that hold one of the {n} tables, and the homes of functions that stand in them under a wrong name.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. An action of CCreatureActionBase has 70 slots, one of CCombatActionBase 81. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

{out}
**Tables that stay wrong in a row of the kit:** the table of CBaseIntelligentPointer (0x0129C95C, one slot) in 0x006DF7C0. The home of its deleting destructor, 0x00A01C50, has the destructor expanded (54 bytes), because it stands in the file that defines the destructor 0x00A01C10. This row's file only has the declaration, so its copy calls the destructor (30 bytes), as at HEAD. All other tables of the row are right now.

**Renamed homes.** {len(HN)} functions stand in these tables, or are called from the rows, under a wrong or made-up name. {pdbset.sentence(HN)}

{ren}
**Seven constructors change from strong to pick-any (HOME_CHANGE.tsv), with the agreement of account A (their MAY list, 4c60e79468):**

{chr(10).join('- %s %s'%(u(a),hn[a]) for a in hc)}

In Fable.exe the factory of the creature actions 0x006F5C10 has all seven expanded in place, so their bodies were visible in its file. Ego_d.pdb has all seven in creature_action_register.obj, the object of the factory. Nothing in Fable.exe calls the separate copies. The class in the shared header has the constructor with its body behind a switch; the row and the factory set it. 0x008BBB10 (CCreatureAction_CastWillDrainLifeSpell) is not one of them: it stays a strong function, declared in the header and defined in its own row only.

{pdbset.slot0('C_ACTION_1')}The three Clone rows 0x00923BB0, 0x0094B6A0 and 0x0096D4D0 also write a copy of such a function. At HEAD the copy has other bytes than Fable.exe; on the shared headers it is equal. 0x006F5B50, the constructor of CCreatureAction_SummonerFlameSlice, wrote a table with one function; it stays a strong function: the shared header declares it behind a switch that only this row sets, and the factory goes on expanding the inline form.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs. A small unused function in some files makes the compiler write a copy of a constructor that is inline in the class.

{npl}
**New headers** (one class each, used by more than one row):

{ne}

**Edited headers and new switches** (off by default, no change for a row that does not set them):

{ht}
**Right name against the old home name.** The rows call the constructor of CCreatureActionBase 0x00693B30 by its PDB name `??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z`, as at HEAD. The home still has an old name; C_SIG_3 gives it this one.

**0x008440C0 changes together with its callers.** The constructor of CCreatureAction_PickUpThingAtTable gets its PDB name, with references, the animation name and the creature mode in place of two numbers. Fable.exe calls it six times; the four calls in landed rows (0x00922EE0, 0x00947B70, 0x00967930 and 0x0096C9A0) all use the new name now, and the other two (0x00966867, 0x0096C7D7) are in functions that are not landed. In 0x0096C9A0 the table 0x01296C9C belongs to CCreatureAction_StartEatingAtTable (its RTTI name); the row had a made-up class name for it, and a wrong base class for CCreatureAction_StopEatingAtTable (0x0096C820 calls the constructor of CCreatureAction_PutDownThingAtTable). The modes 39 and 40 are MODE_DRINKING_FROM_TANKARD and MODE_EATING_AT_TABLE in engine/NCreatureMode.h.

**Twenty rows outside the plan of the kit join it.** They are thin rows: comments and the `#include` of one file, no code. 17 include 0x006F5C10 (the factory), and one each includes 0x0074ACE0 (0x0074DE10), 0x008BEB40 (0x008BE170) and 0x00967930 (0x00968040), four parents in all, and all four are rows of the kit. The parent's object has the longer tables now, so the object of the thin row has them too. Their files do not change and their own function is proven equal to Fable.exe (LEAFEQ.tsv). The rows: {thin}. No switch reaches a row outside the kit: of the rows that include one of the {nh} changed headers, {neq} have a different text after the preprocessor, and each of them is a row of the kit or one of these twenty. Two of the twenty, 0x008BE170 and 0x00968040, are not among the {neq}: only the text of their parent changes, and with the parent's text of HEAD the changed headers read the same.

**Tests.** Two tests change. 0x00718710 and 0x008BEB40 link the row's class table against stand-ins for its functions; the table has one more function now, so each test gets one more stand-in. They check the same as before.

**Comments.** Comment lines in the rows of the kit that described the old local class, or said that the rest of the table is missing, are corrected.
[open]
- 0x012781FC (CCreatureAction_SitDown, rows 0x008AB9D0 and 0x008AE2A0) stays short. On the shared header the two rows are byte-equal and their table is right, but the copy of the deleting destructor has 43 bytes and the home 0x008AC330 has 95. The compiler does not expand the destructor of a member in our copy. The kit leaves the two rows as they are at HEAD, because a new copy that differs is not allowed.
- 0x012906F4 (CCreatureAction_Kraken…, rows 0x00924C70, 0x009253C0 and 0x00925CB0) and the summoner actions: the PDBs have these classes in an anonymous namespace. They need one shared file per family and follow in a kit of their own.
- The other tables of the group ACTION follow in C_ACTION_2 to C_ACTION_7 and in the kits of the other builders.
[subject]
land: {n} creature-action class tables have their whole list of functions
[body]
The constructors, copy functions and the factory of these creature actions wrote class tables that were too short or named functions without a home. The shared action headers now declare the whole list, and every row that holds one of the tables uses them. {len(HN)} functions of the tables get their real names. No function changes.
[checks]
CHECKS?
''')
