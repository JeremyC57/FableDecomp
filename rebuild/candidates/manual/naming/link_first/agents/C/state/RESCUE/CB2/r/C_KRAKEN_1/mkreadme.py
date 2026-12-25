import re,sys,collections,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; M=L+'r/C_KRAKEN_1/'
rows=open(M+'in.txt').read().split(); u=lambda a:'0x'+a.upper(); h8=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
def tabs(k):
    D={}
    for a in rows:
        f=M+'vt6/%s_%s.txt'%(k,a); cur=None
        if not os.path.exists(f): continue
        for l in open(f):
            m=re.match(r'\S+\.obj (\?\?_7\S+) retail (\w+) slots (\d+) (\w+)',l)
            if m: cur=(a,m[2].lower()); D[cur]=[m[1],int(m[3]),m[4],0]
            elif cur and re.match(r'\s+\d+ BAD',l): D[cur][3]+=1
    return D
H,N=tabs('head'),tabs('now')
T=[(q.split()[1][2:].lower(),q.split()[0]) for q in open(M+'tables.txt') if q.strip()]
out='| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Rows that wrote it at HEAD |\n|---|---|---|---|---|---|---|\n'
for ad,nm in T:
    r=[a for a in rows if (a,ad) in H]; assert all(N[a,ad][1]==81 and N[a,ad][2]=='OK' for a in rows if (a,ad) in N) and any((a,ad) in N for a in rows),ad
    out+='| %s | %s | 81 | %s | %s | 81 | %s |\n'%(u(ad),nm,', '.join(map(str,sorted({H[a,ad][1] for a in r}))),', '.join(map(str,sorted({H[a,ad][3] for a in r}))),' '.join(map(u,r)))
print(out); print('others now',sorted({k[1] for k in N}-{t[0] for t in T}),'others head',sorted({(k[1],H[k][0]) for k in H if k[1] not in [t[0] for t in T]}))
HN=[l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv') if l.strip()]
A=[q for q in HN if h8(q[1])!=h8(q[2])]; B=[q for q in HN if h8(q[1])==h8(q[2])]; assert len(A)+len(B)==len(HN)
ren='| Row | Name before | Name now |\n|---|---|---|\n'+''.join('| %s | `%s` | `%s` |\n'%(u(q[0]),q[1],q[2]) for q in A)
hs='| Row | Hash before | Name now |\n|---|---|---|\n'+''.join('| %s | %s | `%s` |\n'%(u(q[0]),re.search(r'\?A0x\w{8}',q[1])[0],q[2]) for q in B)
lc=[l.rstrip('\n').split('\t') for l in open(M+'lcl.tsv')]
npl='| Row | Local classes at HEAD that are gone |\n|---|---|\n'+''.join('| %s | %s |\n'%(u(q[0]),q[1]) for q in lc if q[1]!='-')
assert [q[0] for q in lc if q[2]!='-']==['00924c70']
same=[a for a in rows if a not in {q[0] for q in HN}]
print('own names',len(A),'hash only',len(B))
TT=len(T); SM=', '.join(map(u,same))
open(M+'readme.txt','w').write(f"""[title]
the class tables of the thirteen Kraken actions are whole, and the actions share one source file
[intro]
Account C link-first kit, from A's list of wrong and short class tables (group ACTION). No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** The rows wrote the class tables of thirteen actions of the Kraken with too few slots or with wrong functions in them, because each row had its own small copy of the class. The kit writes each table whole, 81 slots as in Fable.exe.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

{out}
**The classes are private to one source file.** Ego_r.pdb, FableWin.pdb and Ego_d.pdb have the action classes in an unnamed namespace, and their functions in one object file, ai_state_group_kraken_attack.obj. So the unit is that file: the row 0x00923CD0 now holds every landed function of the namespace that is written in source, in the order of Fable.exe. The other rows of the actions include it and add no code. The deleting destructors 0x00925A70 to 0x00925BF0 are written by the compiler beside the class tables.

**How the caller reaches these functions.** 0x00924C70 (CAIStateGroup_KrakenAttack::Update) constructs the actions. A name of an unnamed namespace holds a hash of the file it is compiled in, so a caller in another file could not be linked to these constructors. The row includes the file of 0x00923CD0, as in the game, where all of this is one object. The calls between the actions themselves are inside that file. No call depends on the table line alone.

**NOHOME_BOOK.tsv.** Every row of the unit makes the thirteen deleting destructors of the namespace again, each under the hash of its own object, so step 5 finds no home for the copy that a row reaches. The thirteen lines give the address of each home, as for CShaderStats in B_SHADERSTATS_1. The gate then compares each copy with Fable.exe at that address, and the row at the address has the same name.

**The hash in the names.** Names of this namespace take `?A0x29922355`, the one in Fable.exe's own RTTI names of the thirteen classes; the PDBs have `?A0xe2035276`, of their own builds. The rule is A's, log entry of 2026-12-25 13:55 UTC, now in EXTRA_RULES.md. {len(B)} rows had another hash. Only the hash changes there, and in two lines of reloc_bindings.tsv (the constructors 0x009255E0 and 0x00925680 as called by 0x00924520):

{hs}
{len(same)} rows have the right name at HEAD and keep it: {SM}. In all of them but 0x00924C70, whose class is not in the namespace, the hash in the `// Leaf:` line changes; it came from the folder the row was built in. LEAFEQ.tsv holds the names without the digits.

**Renamed homes.** {len(A)} functions take the name that the PDBs have; the class scope, the parameter types or the kind of function were wrong or made up:

{ren}
**Local classes replaced by shared headers.** 0x00924C70 keeps a declaration of its own class, CAIStateGroup_KrakenAttack, for which there is no shared header. All other local classes go:

{npl}
**Edited headers.** Both edits stand behind a new switch that is off by default, so no other row changes:

| Header | Switch | What it does | Row |
|---|---|---|---|
| engine/CCreatureAction_KrakenRoar.h | FABLE_RETAIL_KRAKEN_IMPLICIT_COPY | leaves the copy members to the compiler, as in both PDBs, so that Clone has them expanded as in Fable.exe | 0x00923CD0 |
| engine/CTCKraken.h | FABLE_RETAIL_CTCKRAKEN_PHASE_ACCESSORS_INLINE | bodies of the small accessors that Fable.exe has expanded in the actions | 0x00923CD0 |

**Right name against the old home name.** The rows call two constructors of CCombatActionBase by their PDB names, 0x00857F30 `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z` and 0x00858030 `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z`. The home of the first still has an old name, which C_SIG_4 corrects; the second is right at HEAD.

**Taken over from another list.** 0x00925D90 and 0x00925E40 also stood in ED1's draft TABDTOR_2, and six constructors in its list SIG_4. This kit has them now.

**One accessor written out.** In 0x00923CF0 and 0x00923E10 the body of `CThing::GetTC<CTCCreatureModeManager>` stands in the function in place of a call. With the call the compiler also writes the accessor out of line, a copy that nothing uses, and that copy would differ from the home 0x005CC447, which Fable.exe has compiled for size. The own bytes of both functions are equal to Fable.exe's.

**RESIDUAL_OK.tsv.** Step 3b looks for the old names in the landed text by `Class::function`, without the namespace. It has 26 lines, and the only hits are tests of the kit's own rows, which have classes of their own with these names and do not include the row; no landed row outside the kit binds one of the old names. Two of the lines are written by hand in the same form: the constructors 0x009255E0 and 0x00925680 with the PDBs' hash, whose lines for 0x00924520 go (hit: the test of 0x00924670).

**Tests.** No test changes. Every row's test was run with the new text and passes.
[open]
- The home 0x00857F30 keeps its old name until C_SIG_4.
- 0x00924C70 keeps a declaration of its own class, as at HEAD.
- The other tables of the group ACTION are in the C_ACTION kits, C_NYMPH_1 and in the kits of the other builders.
[subject]
land: the thirteen Kraken actions have whole class tables and one source file
[body]
Seventy-eight rows wrote or used the tables of the Kraken's actions, each with its own copy of the class, so that the tables were short or named wrong functions. The classes are private to one source file in the game, so one row now holds that file's functions and the others include it. {len(A)} functions get their PDB names, {len(B)} more the hash of Fable.exe. No function changes.
""")
