import os,re as _re
TITLE='the copy constructors of the three-, four- and five-term script predicate, 3 rows'
SUBJECT='the copy constructors of the nested script predicates store the real class tables (3 rows)'
BODY='The implicit copy constructors of NScript::CPredicate_And with three, four and five CIsThingAlive terms each had a class template of their own with one empty virtual function, so that every table had one slot instead of three. They stand on engine/CPredicate_And.h now; the three-term one is no explicit specialisation any more, and the two helpers named CopyPredicate are gone.'
PROBLEM='Each row wrote CPredicate_And (and 0x00EF6FE0 also CIsThingAlive) as a class of its own with one virtual function. The tables 0x012F6628, 0x012F6780 and 0x012F678C had one slot of three, and it had no home.'
_T='sweeps of `/d2inlT` and `/d2inlS`; `/Og-` with `/d2vol1` to `/d2vol20`; forced and noinline destructors; explicit specialisation of the nested destructors in optimize and inline_depth regions of their own; extern template; ~CScriptThing in sight; 19 orders and sets of the helpers (copy, End, delete, explicit instantiation of the three-term class)'
_A='; ~CIsThingAlive as an inline body by FABLE_RETAIL_CISTHINGALIVE_DTOR_OWNER_P50 and by FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30, with and without ~CScriptThing in sight, each also with 11 values of `/d2inlT` (1 to 150) and 4 of `/d2inlS` (10 to 150). The rule behind it: the copy has its 45 bytes only when ~CIsThingAlive is expanded, and then every And destructor expands it too and is wrong'
_G='. The rule behind it: the copy has 53 bytes only in an object without a function ~CPredicate_And of the three-term class, and the deleting destructor 0x00EF6E40 (90 bytes) needs that function'
ITEMS=['''**The two helpers.** The copy constructor is implicit, so only a use makes VC7.1 write it: `MakeCopy` (scaffolding, never called) copies one object with new. In 0x00EF6FE0 and 0x00EF7060 a second helper, `End` (scaffolding, never called), names the complete destructor. Fable.exe has it as a function of its own (0x00EF6D90, 0x00EF6DE0), and only with such a reference VC7.1 writes the deleting destructors in the tables as Fable.exe has them (0x00EF6E40 with 90 bytes, 0x00EF6EA0 with 30; without it 53 each). No flag and no pragma. HEAD had a helper `CopyPredicate` in 0x00EF6F40 and in 0x00EF7060; no other file names it.''',
'''**Selection.** 0x00EF6F40 and 0x00EF7060 were explicit specialisations (strong) at HEAD and are pick-any now, as members of a class template always are.''',
'''**Copies that differ from their home: open work.** Three used copies are new in the two larger rows. Each home stands first in link_order.txt, so the link takes the function of Fable.exe, and the emulator finds the same behaviour (DIFFCOPY_OK.txt, `logs/control/emu.txt`). `inretail.py` finds neither form in Fable.exe as this function: the 75-byte form stands nowhere, the 30-byte form only as functions of other classes. By the owner's rule on used copies they are therefore not settled.

| Home | Line in link_order.txt | Row of the copy | Line | Function | Bytes, home and copy |
|---|---|---|---|---|---|
| 0x00CDF160 | LO[00cdf160] | 0x00EF6FE0 | LO[00ef6fe0] | deleting destructor of CIsThingAlive | 45, 30 |
| 0x00EF5B80 | LO[00ef5b80] | 0x00EF6FE0 | LO[00ef6fe0] | deleting destructor of the three-term CPredicate_And | 53, 75 |
| 0x00EF5B80 | LO[00ef5b80] | 0x00EF7060 | LO[00ef7060] | the same | 53, 75 |

0x00EF6F40 and 0x00EF7060 have the 30-byte copy of 0x00CDF160 at HEAD already. The landed rows 0x00EF6E40 and 0x00EF6D50 write the same 75 bytes.''',
'Cures tried for 0x00EF6FE0 0x00CDF160: '+_T+_A+'.','Cures tried for 0x00EF6FE0 0x00EF5B80: '+_T+_G+'.','Cures tried for 0x00EF7060 0x00EF5B80: '+_T+_G+'.']
_lo={l.strip():i for i,l in enumerate(open('/tmp/claude-0/s/912842151751/scratchpad/wt_coord/rebuild/oracles/link_order.txt'),1)}
ITEMS=[_re.sub(r'LO\[(\w+)\]',lambda m:str(_lo[m[1]]),x) for x in ITEMS]
TESTS='All three tests are written anew and link their row; the old ones ran a copy of the body. A filled predicate is copied: every thing is copied once, from its own place to its own place and in order; every level and every term has the table of its class (slots 0 and 1 are called and answer for the class); slot 2 of each table, with and without the free, ends exactly the terms below it from right to left, leaves the table of the base and frees its own object once; the source and the memory on both sides stay as they are. 30 controls, each with one error in the shared classes the row is compiled from, all fail.'
COMMENTS='The heads said that the class names come from an operator&& at 0x00C1C810. That address is the constructor of PKCCriticalSection; the names are those of FableWin.pdb and Ego_d.pdb, which have the three constructors and their tables. The note on a class of their own and on the rejected label is gone.'
TOP='''**On top: what needs reading**

- **Three used copies differ from their homes and are OPEN WORK, not accepted** (DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt): 0x00CDF160 in 0x00EF6FE0, 0x00EF5B80 in 0x00EF6FE0 and in 0x00EF7060. Nobody could cure them yet; the cures that were tried are below.
- **No flag, no pragma, no header change.** Two rows have the helper `End` beside `MakeCopy`.

'''
OPEN='''- The three used copies above.
'''
FROM=', from the open tables'
SLOTLINE=''
