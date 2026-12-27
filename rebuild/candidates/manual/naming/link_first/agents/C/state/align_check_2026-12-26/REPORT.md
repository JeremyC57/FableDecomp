# Section alignment 16 -> 1 at an address that is a multiple of 16 (leafeq.py): independent check, 2026-12-26

Marks: **[M]** measured here, **[I]** inferred. All scripts, logs and trial objects are in this folder; nothing outside it was changed.
Set up with `. ./env.sh` (FABLE_ROOT = wt_coord, own LANDVERIFY_WORK). Compiles go through the lane's cc.py, or clx.py for exact flags.

## Recommendation
**Yes, with conditions.** Accept 16 -> 1 at a multiple of 16 only when all three hold (exact text in section 6):
A. no filler byte stands directly before the function;
B. at least 10 function starts that are NOT on a multiple of 16 lie on EACH side of it, with no filler byte anywhere between;
C. the function's own section has alignment 1 in FableWin.pdb or Ego_r.pdb, and 16 in neither.
The proposal as worded ("at least 100 functions around it, none with a padding byte") is right in substance. It lacks the "each side" and the second source.
All fifteen rows meet A, B and C. Their original alignment is 1.

## 1. When cl 13.10.3077 writes 16 and when 1  [M] (t1/a.cpp, t1/p.cpp, logs t1/a.log, t1/p.log; 20 flag sets)
| state at the function | section alignment |
|---|---|
| favour speed: /O2, /Ox, /Ot, /Od, `optimize("t", on)`, `optimize("", off)` | 16 |
| favour size: /O1, /Os (also without /Og, also /O2 /Os in either order), `optimize("s", on)` | 1 |
- It goes function by function and holds for plain, static, inline, template, implicit constructor/destructor, `??_G`, thunks, EH funclets (`.text$x`), dynamic initialisers and atexit stubs. /G5, /G7, /Ob0, /Gy make no difference.
- No other value was seen: `__asm align 16`, `align 4`, `__declspec(align(16))` locals and `naked` do not raise a size-mode section above 1.
- `optimize("", on)` returns to the command line's setting. Without /Gy the functions that are no COMDAT share one section (16 with inner padding, or 1 without).

## 2. The linker, and Fable.exe
- **[M]** link 7.10 (lk/, pe.py): each section goes to the next address its alignment allows; the gap is filled with 0xCC; an object's start is not aligned by itself; sections of alignment 1 follow without a gap.
- **[M]** The whole .text (whole.py: control flow with capstone from functions.tsv, closed over the functions the list does not have; 108,857 starts):
  - 83,278 starts have filler before them. **Every one is a multiple of 16**, the filler is 1 to 15 bytes (three large blank areas apart). 14 one-byte "fillers" stand before other addresses: 0x90 before a table of addresses, or 0xCC before import thunks and library code.
  - So a filler byte proves 16, and an address that is no multiple of 16 proves "not 16".
- **[M]** The three stretches, all bytes accounted for, no filler, no jump into a body, no undecodable byte (full.log):

| stretch | object (names, Ego_r.pdb) | functions | in functions.tsv | on 16 | by chance | filler |
|---|---|---|---|---|---|---|
| 0x008FD21F..0x009034EF | ai_brain_tables.obj | 1,048 | 1,031 | 78 | 65.5 | 0 |
| 0x004664FF..0x0047A70D | definition_manager.obj | 541 | 540 | 37 | 33.8 | 0 |
| 0x004D2F13..0x004FA538 | tc_register.obj | 3,669 | 2,760 | 237 | 229 | 0 |

- **Chance:** a function of alignment 16 stands without filler in 1 of 16 cases (**[M]** in the speed-mode part 2,630 of 46,587 = 5.6%). k such functions without any filler: 16^-k. So a start on 16 without filler says nothing by itself in either direction; only the neighbourhood and other sources decide.
- **Against a too simple rule [M]:** size-mode objects DO hold single functions of alignment 16. definition_manager.obj has nine (0x0044F620, 0x0044F6E0, 0x0044F700, 0x0044FC00, 0x00450BA0, 0x00463950, 0x00463AE0, 0x00463B30, 0x004664E0), tc_register.obj has 0x004D2EF0, and 0x004FA540 at its end (which may already be the next object). They cut the stretches, so "no filler in the stretch" is partly true by construction. Where both could be read (0x0044FC00, 0x00450BA0, 0x00485C90), FableWin.pdb and Ego_r.pdb give 16 for the same functions. 0x004664E0 is written in speed form (`add esp,4`). Expected number of hidden ones (visible / 15): 0.6 of 171 starts on 16 in definition_manager.obj, 0.1 of 238 in tc_register.obj, 0 of 78 in ai_brain_tables.obj.
- **Code form [M]** (idiom.log, form.log): size marks (`and [m],0`, `or [m],-1`, `push imm8`/`pop`), speed marks (`add esp,4` behind a call, `mov [m],0`, `mov [m],-1`):

| functions of functions.tsv | speed marks | size marks | none |
|---|---|---|---|
| filler before it (alignment 16) | 16,098 | **0** | 27,868 |
| not on 16, at least 10 such neighbours on each side | 1 (0x00BFEEA9, library area) | 1,563 | 7,180 |
| on 16, no filler, at least 10 such neighbours on each side | **0** | 135 | 506 |
| on 16, no filler, fewer neighbours | 855 | 6 | 1,769 |

  In the three stretches: 0 functions with a speed mark, 1,537 with a size mark. No function in them clearly has alignment 16.

### stretch.py
Its answer is right for these rows, its method has gaps [M]: (a) functions.tsv lacks 17 + 1 + 909 functions of the three stretches; a filler before an unlisted function would not be seen (there is none, checked by control flow). (b) It takes any last byte 0xCC / 0x90 as filler; 104 starts of the exe have such a byte by accident, which ends a stretch too early (harmless). (c) It gives no distance to the ends, where the next object may begin. (d) The first address it prints is itself a padded function. There are no jump tables in the three stretches.

## 3. The second source: section alignment in the PDBs of the other builds  [M]
The DBI section contributions of FableWin.pdb and Ego_r.pdb (VS2010, 2012, same sources) keep the characteristics of each function's section (pdbsc.py). The bits are real: all 193,072 contributions marked 16 stand on 16; those marked 1 do not.
- Only 27 of 1,415 objects of FableWin.pdb are mostly alignment 1, although it is a debug build. Leaving out the C runtime, the objects of Ego_r.pdb that hold any code of alignment 1 are the same 27. **ai_brain_tables.obj, definition_manager.obj and tc_register.obj are in it in both.** It is a property of the source file or its project settings [I].
- How well they predict Fable.exe (functions with a proven state, by decorated name; trial/eval2.py; the filler before the function itself was not used):

| neighbours (condition B) | PDBs (condition C) | not on 16 (proven 1) | filler (proven 16) | on 16, open |
|---|---|---|---|---|
| yes | 1 | **2,501** | **0** | 163 |
| yes | name in neither | 4,826 | 2 | 374 |
| yes | 16, or they differ | 53 | 4 | 3 |
| no | 1 | 738 | 43 | 50 |
| no | 16, or they differ | 28 | 15,546 | 922 |

  0 of 2,501: at most 3 at 95%, and only 1/15 of those could hide, so a wrong accept under A+B+C is below about 0.1 to 0.2% per row. PDB alone would not do (43 wrong: the linker took the copy of another object there).

## 4. The fifteen rows
Bytes at HEAD equal Fable.exe in both modes for all fifteen, so HEAD's match says nothing on the mode [M] (rows.log, natural.log). "Same shape": functions with the same body, addresses masked, in the same stretch: not on 16 / with filler (shape.py). "Natural form": the text without HEAD's helpers against the original inlining.

| row | function | FableWin | Ego_r | neighbours proven 1, before/behind | same shape 1 / 16 | natural form | alignment | certainty |
|---|---|---|---|---|---|---|---|---|
| 008FE7F0 | ??0 BanditPlot | 1 | - (Alloc, ??_G: 1) | 305/665 | 112/0 | both fit | 1 | very high |
| 008FE8F0 | ??0 AvoidRegionExit | 1 | - (Alloc, ??_G: 1) | 318/652 | 112/0 | both fit | 1 | very high |
| 008FF720 | ??0 EnemyCreatureBase | 1 | 1 | 437/533 | 48/0 | both fit | 1 | very high |
| 009003A0 | ??0 EarthTroll | 1 | - (Alloc, ??_G: 1) | 529/441 | 112/0 | **size only** (speed: 42 bytes, not 18) | 1 | practically certain |
| 00900720 | ??0 MazeBase | 1 | 1 | 552/418 | 48/0 | both fit | 1 | very high |
| 00900760 | ??0 MazeRangedCombat | 1 | - (Alloc, ??_G: 1) | 553/417 | 112/0 | **size only** (42, not 18) | 1 | practically certain |
| 008FFAD0 | ??0 VillageTaskPickCrops | 1 | 1 | 462/508 | 48/0 | both fit | 1 | very high |
| 00901310 | ??0 IceTrollIcicleAttack | 1 | 1 | 671/299 | 48/0 | both fit | 1 | very high |
| 004799A0 | ??0 CEngineLocalDetailLayerDef | 1 | 1 | 485/19 | none | both fit | 1 | high to very high (end of the stretch is near, object has nine 16s) |
| 004E0860 | ??0 CExperienceDef | 1 | 1 | 2514/918 | none | **size only** (133, not 42) | 1 | practically certain |
| 004E0900 | ??0 CHeroSuitDef | 1 | 1 | 2519/913 | 1/0 | **size only** (70, not 26) | 1 | practically certain |
| 004EA1F0 | ??0 CAnimatingObjectDef | 1 | 1 | 3236/196 | 1/0 | both fit | 1 | very high |
| 004E27E0 | ??1 CExperienceDef | 1 | 1 | 2740/692 | none | **size only** (191, not 41) | 1 | practically certain |
| 004D33B0 | ??0 CKickableDef | 1 | - (Alloc, ??_G: 1) | 49/3383 | 63/0 | both fit | 1 | very high |
| 004D50A0 | ??0 CCrateStackDef | 1 | - (Alloc, ??_G: 1) | 409/3023 | 63/0 | both fit | 1 | very high |

- FableWin and Ego_r columns, neighbours, shapes and bytes are [M]; the alignment itself is [I]: Fable.exe keeps no trace of it, and no original object exists.
- "size only" for 004E0860, 004E27E0, 004E0900 means: without HEAD's switches FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE / TREE_CTOR_DTOR_OUTOFLINE the size build gives Fable.exe's bytes and the speed build inlines the map members. For 009003A0 and 00900760 it is the compiler's own constructor in the unit of the Alloc. This rests on the reconstructed headers.
- C's claim that the rest of the object differs under speed holds [M]: Alloc 38 instead of 36 bytes (24 instead of 22), ??_G 30 instead of 28 (36 instead of 34).

## 5. What the alignment changes
- Bytes of the function: nothing [M].
- Finished link [M] (lk/A.dll, B.dll, C.dll; setal.py changes only the bits): a function on 16 with no filler before it gives the same .text with 16 and with 1. One with filler before it does not (everything behind it moves). So on these fifteen rows 16 is harmless for the final image, and a wrong 1 would be too, once everything before them has its right length.
- Unfinished link [I]: with 16 up to 15 bytes of filler go in wherever something before the row does not have its final length yet.
- In itself 16 is wrong: it stands for the wrong optimise mode, and it needs text that is not the game's. [M] 004D33B0, 004D50A0, 008FF720, 009003A0, 00900720 write a 24-byte helper function into the object. 008FE7F0, 008FE8F0, 00900760 define the constructor strongly, and a link with their own Alloc unit gives LNK2005.
- The gate compares only before and after; nothing checks a landed row's alignment. About 1,009 landed rows in the three stretches, at addresses that rule 16 out, have no size setting in their text (text search); 12 of 12 compiled samples have 16 [M]. This matters more for a full link than the fifteen rows do, because those addresses do shift.

## 6. The gate
**Present rule (R1c) is right where it accepts [M]:** an address that is no multiple of 16 rules 16 out. It is right to refuse with filler before the function (83,278 of 83,278), and outside size stretches (855 speed marks against 6 size marks). It is wrong only for a start on 16 inside a size stretch.

**Wrong-mode cases that match by their bytes [M]** (trial/wrong.log): 0x00953880 (3 bytes) and 0x00676A50 (5 bytes) are speed-mode functions (both PDBs 16) that stand on 16 without filler. With `optimize("s", on)` they give the same bytes with alignment 1. Alignment is the only thing that shows the mistake. A rule "no filler directly before" would pass them; the present rule and A+B+C refuse them. Three functions of alignment 16 inside size stretches were tried as well (0x00450BA0, 0x00485C90, 0x0044FC00): their bytes differ in size mode.
No real function was found that the proposal as worded would accept wrongly. Four starts on 16 in long runs have 16 in FableWin.pdb (0x005C1390, 0x005C1E30, 0x006565E0, 0x006606F0), but their code is size form, so there the PDB is the one that misleads (copy of another object). Condition C refuses them; that is a false alarm for a person to settle.

**Condition for the tool.** After the present test has refused, HEAD's alignment is 16, the new one 1, and size, raw bytes, relocations under the map and every other characteristic bit are equal, accept if:
- A. the byte at address - 1 in Fable.exe is neither 0xCC nor 0x90;
- B. walking from the row over the starts of functions.tsv, down and up separately, 10 starts with address % 16 != 0 are reached on each side before the first start (the row's own included) with 0xCC or 0x90 directly before it. A multiple of 16 that is not in the list, has 0xCC directly before it and no 0xCC on it also ends the walk;
- C. a table made from the PDBs' section contributions gives alignment 1 for the row's new leaf name in FableWin.pdb or Ego_r.pdb, and 16 or a mixed value in neither. Name in neither: refuse.
- D. the step-4 grade equals HEAD's, as for R1c.
- Print the two reached addresses, the counts and both PDB values.
Trial: trial/align_where.py, trial/leafeq_size_stretch.patch, table trial/PDB_CODE_ALIGN_1.tsv (names with a 1 in either PDB). Result: 15 of 15 rows PASS (today 15 of 15 FAIL), both wrong-mode cases FAIL (trial/run15.sh, trial/wrong.py).
**Take care:** land_check.sh applies the grade guard only to lines that begin `LEAFEQ_R1C ALIGN_ACCEPT`. A new verdict word must be added there, or D is not checked.

**For the rows:** the eight become thin rows of the unit of their Alloc (or a derived class's), as C plans. The seven lose helpers, pragmas and NOINLINE switches in a later kit; there is no hurry, the image is the same.

## 7. Not settled
- The alignment in the original object cannot be read anywhere. It is inferred from two independent sources.
- Why definition_manager.obj and tc_register.obj hold a few 16s (a pragma behind the includes, or something else).
- Six rows have their own name in only one PDB (FableWin); Ego_r.pdb has only their Alloc and ??_G.
- The real kit C_AISTATE_1 and the full gate were not run with the trial tool. The new objects of the trial were the Alloc units for 008FE7F0, 008FE8F0, 009003A0, 00900760, 004D33B0, 004D50A0, and HEAD's text under `optimize("s", on)` for the other nine.
- The number 1,009 is a text search with 12 compiled samples.

## What would change this answer
A filler byte or a speed-form function inside one of the stretches; a function that meets B and C and has filler before it (0 of 2,501 now); a cl option that gives 1 in speed mode; an original object or PDB of Fable.exe that says 16.
