import re,os,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; M=L+'r/C_NYMPH_1/'
rows=open(M+'in.txt').read().split(); u=lambda a:'0x'+a.upper()
HN=[q for q in (l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv') if l.strip()) if q[1]!=q[2]]
def tabs(k):
    D={}
    for a in rows:
        cur=None
        for l in open(M+'vt6/%s_%s.txt'%(k,a)):
            m=re.match(r'\S+\.obj (\?\?_7\S+) retail (\w+) slots (\d+) (\w+)',l)
            if m: cur=(a,m[2].lower()); D[cur]=[m[1],int(m[3]),m[4],0]
            elif cur and re.match(r'\s+\d+ BAD',l): D[cur][3]+=1
    return D
H,W=tabs('head'),tabs('now'); out=''
bad=[(k,v) for k,v in W.items() if v[2]!='OK']; print('tables not OK now',bad,'other tables',sorted({(k[1],v[0]) for k,v in W.items()}))
for t in sorted({k[1] for k in W}):
    n={W[k][1] for k in W if k[1]==t}; nm=[W[k][0] for k in W if k[1]==t][0][4:-5]; hr=[k[0] for k in H if k[1]==t]; j=lambda x:', '.join(map(str,sorted(x))) or 'not written'
    out+='| %s | %s | %s | %s | %s | %s |\n'%(u(t),nm,j({H[a,t][1] for a in hr}),j({H[a,t][3] for a in hr}) if hr else '-',j(n),' '.join(map(u,hr)) or 'none')
ren=''.join('| %s | `%s` | `%s` |\n'%(u(q[0]),q[1],q[2]) for q in HN)
lc=[l.rstrip('\n').split('\t') for l in open(M+'lcl.tsv')]; npl=''.join('| %s | %s | %s |\n'%(u(q[0]),' '.join(q[1].split()),q[2] if q[2]!='-' else 'none') for q in lc if q[1]!='-')
open(M+'readme.txt','w').write(f'''[title]
the class tables of the Nymph's three teleport actions are whole
[intro]
Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** The rows wrote the class tables of three actions of the Nymph with too few slots, because each row had its own small copy of the class. The kit writes each table whole, with the length read in Fable.exe.

**Tables, slots before and after.** "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots at HEAD | Wrong slots at HEAD | Slots now, as in Fable.exe | Rows that wrote it at HEAD |
|---|---|---|---|---|---|
{out}
**One file for the constructors.** Ego_r.pdb and FableWin.pdb have the four constructors in one object file, combat_action_nymph.obj, and the first one stands before its users in the order of functions written out of line. So the row 0x008CA780 holds all four, and the compiler expands the first one in 0x008CA800 and 0x008CA860, as in Fable.exe. 0x008CA7C0, 0x008CA800, 0x008CA860 and the three deleting destructors include that file and add no code. The homes of the four constructors stay strong.

**One home goes from strong to pick-any** (HOME_CHANGE.tsv, on A's list): 0x008CAAD0, the copy constructor of CCreatureAction_NymphTeleportOutOfLimbo. Both PDBs mark it as made by the compiler, which is the reason; the row wrote it by hand. The body calls the copy constructor of CCombatActionBase, 0x0062F3B0, stores the class table 0x01282A04 and copies NewPos at +0x114. Its one call in Fable.exe is at 0x008CAAB7 in Clone 0x008CAAA0. In the class now, CCreatureAction_NymphTeleportLimboBase stands between it and CCombatActionBase, and its last member is the C3DVector NewPos, as in both PDBs; the row at HEAD had neither.

**Renamed homes.** All new names are in the PDBs:

| Row | Name before | Name now |
|---|---|---|
{ren}
**Local classes replaced by shared headers:**

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
{npl}
**Headers.** New: engine/CCreatureAction_NymphTeleportIntoLimbo.h and engine/CCreatureAction_NymphTeleportOutOfLimbo.h. Edited: engine/CCreatureAction_NymphTeleportLimboBase.h declares the two constructors of the class behind the new switch FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_CONSTRUCTORS, off by default, so no other row changes.

**Right name against the old home name.** 0x008CA7C0 calls the constructor 0x00857F30 of CCombatActionBase by its PDB name, `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z`. That home has an old name until C_SIG_4.

**Tests.** No test changes. Every row's test was run with the new text and passes.
[open]
- The home 0x00857F30 keeps its old name until C_SIG_4.
- The other tables of the group ACTION are in the C_ACTION kits, C_SUMMONER_1, C_KRAKEN_1 and in the kits of the other builders.
[subject]
land: the Nymph's teleport actions have whole class tables and one file for their constructors
[body]
The rows of these three actions wrote class tables with a few slots of 81 or more, each with its own copy of the class. The classes come from shared headers now, and the four constructors stand in one file as in the game. {len(HN)} functions get their PDB names. No function changes.
''')
