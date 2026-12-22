# B_SHADERSTATS_1: `anonymous namespace'::CShaderStats as one compile unit, with its file-static object

Account B link-first kit (B4, strong-copy rows; sheet SHADERSTATS). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_SHADERSTATS_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 5d829ed97b. Gated at 633c4a61b2.

**Problem.** The class is local to one source file, so its constructor, its generated functions and the object `ShaderStats` must come from one object. Those five landed rows are separate files, each with its own model of the class,
and a link could not join them.

**Fix.** An Option S unit: the constructor's row owns the source, and four other rows are a comment block and one include. Opt-ins that already exist; no header edit.

| Unit | Owner | Thin rows | Evidence for one object |
|---|---|---|---|
| `anonymous namespace'::CShaderStats | 0x0098DD10 constructor | 0x0098DD90 destructor, 0x0098DE70 scalar deleting destructor, 0x01223CE0 dynamic initializer, 0x0122A4B0 atexit destructor | the class is local to one file; both PDBs hold the file-static object `ShaderStats` |

**Names.** Ego_r.pdb has the constructor; the destructor and the deleting destructor are compiler-generated. The dynamic initializers of `ShaderStats` and `NoneStr` are in both PDBs.

**0x01223CC0, the initializer of `CShaderStats::NoneStr`.** It defined the string without const; Ego_r.pdb has it const, and the constructor 0x0098DD10 uses it so. Both rows are in this kit, so the text census finds no other row with the name.
The row keeps its own source file.

**0x0098DD90 lands in its compiler-generated form.** The four conditions of the owner decision of 2026-12-19:
1. PDB flag: Ego_r.pdb and FableWin.pdb both mark the destructor of CShaderStats compiler-generated.
2. Retail bytes: 0x0098DD90 destroys the two maps and the two names in reverse member order, then jumps to ~CBaseClass. It stores no vftable, which a destructor written in source would do.
3. Match: it grades as at HEAD, 145 bytes, leaf equal. The object ShaderStats is retail's own; nothing is added to make the compiler emit it.
4. Name: `~CShaderStats` is the row's own name at HEAD already.

**0x0098DE70, the one thin `??_G` row that A allowed (2026-12-22), and its conditions.**
(a) The unit emits `??_G` by itself: 30 bytes, RELOCATION_MATCH, and its calls go to 0x0098DD90 and operator delete.
(b) The row only includes the unit. There is no helper for `??_G`.
(c) No other landed object defines the new self. Gate step 6b does not show this: it leaves out anonymous-namespace names (`logs/strongdef.log`: "1 anonymous-namespace", 0 objects read). The symbol index of all landed objects does, with the hash
masked: only the object of 0x0098DD10, the owner of this unit, defines `??_GCShaderStats` (index of 2026-12-22 05:42; since then no other landed source or shared header names the class).
(d) The `?A0x` hash comes from the path of the compiled file, so the row's own object and the owner's object spell it differently, and names are compared with it stripped. A link takes the owner's object only, so the vftable
0x0129A078 binds the `??_G` of the owner's object, `??_GCShaderStats@?A0x...` with the owner's hash; the spelling of the thin row's object is not in the linked game.
(e) See "Home changes".

**Home changes.** 0x0098DD90 and 0x0098DE70 go from strong to pick-any, as a compiler-generated member is. No landed row outside the unit emits a copy of either (same index).

**No-home bookings.** NOHOME_BOOK.tsv has two `addr:` lines: `??_G` at 0x0098DE70 and `??1` at 0x0098DD90. The unit's other objects reach these copies through the vftable, where the `?A0x` hash keeps the self lines
from matching. Gate step 5 grades each copy against retail at that address.

**Link order.** 0x0098DD10 and 0x0098DD90 are listed in LINK_BREAKING_OPEN. The other rows are the callers, the generated functions and the initializers of the same file.

**For A to look at.** 0x0098DE70 is the single thin `??_G` row allowed; its five conditions are above.

**Not done here.**
- 0x01223CE0 (the dynamic initializer, `_$E1`) stays standin in the tracker. The object `ShaderStats` gets one table line, and its witness is the atexit row 0x0122A4B0. A line in DATUM_WITNESSES.tsv for the other row is
  not possible: `kit/datum_witness.py` compares the names with the `?A0x` hash, and the hash is each file's own.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail
(NEQ) at HEAD and now. Every row grades as at HEAD.
**Copies.** `logs/copies.txt`: comdat_cmp of every copy of a home's symbol in another row of this kit against the home's own object.

**Tests.** `logs/kit_tests.log`. The test texts are the landed ones.
**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SHADERSTATS_1, the shader statistics class of one file as one compile unit
- Body: 6 rows. The constructor, the generated destructors, the initializer and the atexit function of the file-static ShaderStats come from one source, so a link can join them. The string NoneStr is const, as its user has it.
