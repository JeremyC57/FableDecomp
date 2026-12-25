import re,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; D=S+'lanes/CB2/r/C_MODEDEL_1/'
src=dict(l.split()[:2] for f in ('src1.tsv','src3.tsv') for l in open(D+f))
rows=open(D+'in.txt').read().split(); n=len(rows); u=lambda a:'0x'+a.upper()
R=[]
for a in rows:
    t=open(D+'e/%s.cpp'%a).read(); R.append('| %s | %s | %s | %s |'%(u(a),re.search(r'::(CMode\w+)::`',t)[1],'0x'+re.search(r'class table 0x(\w+)',t)[1],u(src[a])))
booked=[a for a in ('00741490','00740010','007417d0') if a in rows]
sb=' and that of CModeSitBench (0x01267BFC), which was right before' if '007400e0' in rows else ''
open(D+'readme.txt','w').write(f'''[title]
the deleting destructors of {n} creature modes take their name
[intro]
Account C link-first kit, asked for by A. No function changes: every row's own bytes are Fable.exe's before and after. No shared header is edited.
[more]
**What was wrong.** Slot 0 of a class table is the class's deleting destructor, `??_G<class>@NCreatureMode@@UAEPAXI@Z`. C_MODETAB_1 made the tables of 33 modes whole, but the rows of these functions still stood under a free function with a made-up name (`CModeStandHappy_CompositeScalarDeletingDestructor` and the like), so slot 0 named a function without a home. This kit gives the home its name for those 33 tables{sb}.

**Not a plain rename: all {n} rows become thin rows.** The compiler writes a deleting destructor by itself, beside the class table, in the file of the constructor. Each row is now one `#include` of that file and has no code of its own; the function is the copy that the compiler makes there. Each copy was compared with Fable.exe: same bytes, same callees.

| Row | Class | Class table | Constructor's file |
|---|---|---|---|
'''+'\n'.join(R)+f'''

In Fable.exe the only reference to each of these functions is slot 0 of its class table. Nothing calls one of them directly, so no caller outside the kit changes.

**Made-up callees that go away.** The old texts called the destructor of their CAnimFilterOfGroup member as `DestructMember_00739db0` or `DestructSecondMember`, and the base class's destructor in three rows as `CModeForcePushed_Destruct`, `CModeKnockedDown_Destruct` and `CModeSitFloor_Destruct`. The compiler's own copies call `??1CAnimFilterOfGroup@@UAE@XZ` (0x00739DB0) and the destructors of the base classes by their landed names.

**0x007408C0** (CModeKnockedDown): a draft of ED2 (`MODES_1`) had left this row under its old name and booked the copy. The constructor 0x00740820 stores the table 0x01267E78 and makes the function; it is equal to Fable.exe.

**Three lines in `rebuild/oracles/nohome_copies.tsv` are not needed any more:** '''+', '.join(u(a) for a in booked)+f''' (booked by C_MODETAB_1, because the rows had no home name then). A kit can only add lines to that list. They do no harm, because each names the address that is now the home; they can be deleted by hand after the landing.

**Tests.** No test changes. The tests of these rows hold the function's steps in their own file and check the order of the destructors and the flag. They pass.
[open]
- The deleting destructors of the other mode classes follow with C_MODETAB_2, among them 0x00740A60 (CModeBerserk) and 0x008E3610 (CModeCarryingWeaponStand); after that kit no landed row calls `DestructMember_00739db0`.
[subject]
land: the deleting destructors of {n} creature modes have their real names
[body]
Slot 0 of these class tables named a function without a home, because the rows of the deleting destructors stood under made-up names. The rows are now the compiler's own copies in the files of the constructors, under the names of the PDBs. No function changes.
[checks]
CHECKS?
'''); print(n)
