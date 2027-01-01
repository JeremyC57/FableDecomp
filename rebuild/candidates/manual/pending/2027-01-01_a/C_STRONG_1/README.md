# C_STRONG_1: four functions give up stand-in bodies and a made-up name

Seven rows, all proven by the builder: 0x0040EC50 0x0053E880 0x008A86C0 0x00C1A370, and 0x012122F1 0x012122F9 0x01212301. The last three are exception funclets that include the source of 0x00C1A370, so their objects change with it. In their own texts the builder added the line `// Flags: /O2 /Oy /W3 /EHsc`, nothing else. **They joined with the header proof and are not claimed yet.** Every function keeps its bytes and its call targets. Two shared headers get a switch each. No new row, no catalog line, no asm, no volatile.

**Still open after this kit: 0x00C1A370 defines `Find` and `Remove` of the map a second time.** Both are strong, and so are their homes 0x00C1AE50 and 0x00C1B7D0. The bodies are now the same as those of the homes, so no wrong code is left, but a plain link still refuses the two names. The three funclet rows bring the same text and with it the same two names, as at the head. At the head it was the same, with a wrong `Remove`. With both functions only declared, the row's own function differs from Fable.exe. My first build had them pick-any; step 6b refused that, rightly, and I changed the source. The real end is one unit with the rows of the map class. It goes to the top of C_STRONG_2:

- the map: 0x00C1AE20 0x00C1AE50 0x00C1B1E0 0x00C1B200 0x00C1B250 0x00C1B320 0x00C1B330 0x00C1B470 0x00C1B560 0x00C1B720 0x00C1B7D0 (0x00C1B1E0 is a thin row of 0x00C1B7D0 already)
- the rows that hold a strong `Find` of their own (read from the older lp5 object set and from step 6b, to be read again at the head then): 0x00C1A070 0x00C1A110 0x00C1A370 0x00C1A870, and the thin row 0x0121234D

**Three real faults of the head, cured here**

- **0x008A86C0** held its own strong bodies of the two searches `GetAllThingsInRoughArea` 0x008AD710 and 0x008AD950. They were cut down, called stand-ins that exist nowhere (`FindThings_None`, `FindThings_HasScriptName`), and stand before the homes in the link order. Now both are the real bodies of the shared headers, as in the landed 0x008A8570. They are pick-any like their homes, and equal to Fable.exe.
- **0x00C1A370** held a strong, cut-down `PKCTRRedblackMap::Remove` (home 0x00C1B7D0) that called a `DeleteNode` which exists nowhere, and it stands before the home too. Now the file has the landed body.
- **0x0040EC50 and 0x0053E880** both defined `?VecDel@T@@QAEPAXI@Z`, a made-up name, each for another function. Now each is the deleting destructor the compiler itself writes:
  - 0x0040EC50 `??_GCWideString@@QAEPAXI@Z` (FableWin.pdb). The tables had this name already, only the source had the other one.
  - 0x0053E880 `??_G?$list@JV?$allocator@J@std@@@std@@QAEPAXI@Z` (FableWin.pdb 02287680). It stands there directly behind the one of `list<CActionParam*>` 02287640, as 0x0053E880 stands behind 0x0053E860 in Fable.exe. One PDB, so no descriptive line.

**What needs reading**

- **Two new header switches, off by default, declarations only** (agreed by account A):
  - FABLE_RETAIL_PKCTRREDBLACKMAP_REMOVE in libpk/PKCTRRedblackMap.h: `Find`, `Remove` and `DeleteFixup` of the map, `Release` of the allocator.
  - FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CLOSEFILE in libpk/PKCDefaultFileManager.h: `CloseFile`.
  - The spellings are those of the `// Leaf:` lines and of reloc_bindings.tsv. self_symbols.tsv has no line for these five addresses.
  - `--headers` read 46 rows that include one of the two headers. A search of my own through all includes finds the same number: 42 rows at the head, and the four of this kit. Only 0x00C1A370 and its three funclets differ.
  - Sizes, member offsets and virtual calls are the same with the head's headers, with the switches off and with them on (logs/layout).
- **Shared headers in 0x00C1A370.** The row and its test use engine/CString.h, libpk/PKCTRRedblackMap.h and libpk/PKCDefaultFileManager.h, as the landed 0x00C1A510 does. No class of its own is left, and the builder gives no SHARED_HEADER_AVAILABLE note for the kit. The trace line numbers are `65L` and `68L` now, because the shared class has several number overloads and Fable.exe calls the one for `long`. The test reads the manager's private map and turns `private` into `public` for that.
- **0x0053E4E0 keeps a copy of `??_G list<long>`, a name that gets its home in this kit.** That row is not in the kit and its text does not change.
  - Copy and home have the same 30 bytes. The one difference is the list destructor they call: `~list<long>` in the copy, `~_List_base<long>` 0x0042AB73 in the home and in Fable.exe.
  - No code and no data in the object compiled from the head's text refers to the copy. The one relocation with its name is its own frame record in .debug$F, which the compiler writes for every function.
  - 60 runs (empty list, one to four nodes, six values of the delete flag) give the same result. Every block ran in both, and all 4 planted mistakes are found (logs/control/emu.txt). To run it again: `bash logs/control/run.sh REPO FABLE_EXE PYEMU`; it compiles the row from REPO, counts the references and ends with SAME OUTPUT. I ran it at 456c9d9095.
  - The home stands first: 0x0053E880 is before 0x0053E4E0 in link_order.txt at the head (logs/link_order_first_add.tsv is the pair line).
  - DIFFCOPY_OK.txt (written by account A, 2027-01-01) names the copy, because step 6b of the landing finds a definer of the new self that is not identical. There is no DIFFCOPY_REF.tsv: the kit gains no copy, and harmless_copy.py check() is for gained ones (pk_all.py blanks the call fields and reads this copy as equal, "EQ EQ 0053e880").
  - The copy's own `~list<long>` against 0x0042AB73: 60 runs the same, 8 of 8 mistakes found. Not every block ran: +0x15 of the home and +0x3B of the copy free a null head node. Before them `clear()` would already have read through that null pointer.
- New pick-any copies in the object of 0x00C1A370: `Release` 0x00C1B1E0, equal to Fable.exe and pick-any in its home unit as well; and the inline `CString()` and `CString::Init` of engine/CString.h, which no code of the object calls and which have no address. They stand in place of the local `CString(char*)` of the head, and are the same as in the object of 0x00C1A510 compiled at the head.
- 0x008A86C0 uses two switches of shared headers that exist already: FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL and FABLE_RETAIL_C2DBOXI_EXTEND.
- Both deleting destructors need something that makes the compiler write them: a helper `EmitDeletingDestructor` in an unnamed namespace, the form of the landed 0x0053E860. It is no function of Fable.exe.

Cures tried for 0x0053E4E0 0x0053E880: 25 spellings of 0x0053E4E0 beside the head's own text (logs/cures_0053e4e0.txt; I had said 26, which counted the head's text). In 23 the copy still calls its own ~list<long> or free, or ~CMenuEntry 0x0053E4E0 is no longer equal, or both. In the other two (the specialised ~_List_base<long> left out, or compiled for speed) this copy becomes equal, but the object gets a new copy of 0x0042AB73 that differs. Tried were ~list<long> specialised for size and for speed, forced inline, declared first, the base destructor without inline or behind its use, inline depth 0, 1 and 255, auto_inline off, other optimize settings, the same at the end of the file, and a helper before or behind the destructor.

## Tests

Four rows have new tests; the three funclet rows keep theirs. Those of 0x008A86C0 and 0x00C1A370 run the row's own object. Those of 0x0040EC50 and 0x0053E880 include the row's source, because the compiler writes the function itself.

Wrong variants (logs/variants.txt): 0x008A86C0 9 of 9 rejected, 0x00C1A370 19 of 19, 0x0053E880 1 of 1. **0x0040EC50 has no wrong variant:** its source has no statement of its own to change. The one I tried was not a real change of the function, and I dropped it. Its test is made by the same script as that of 0x0053E880.

## Results

- builder, at 456c9d9095: 7 rows proven, 1 self respelling (0x0053E880), 1 table line, 0 lines left
- strict leaf and headers: 10 of 10 MATCH or RELOCATION_MATCH with PASS
- tests: 7 of 7 PASS
- 3d: orphan_check rc 0
- 6: 62 references, 0 bad; the 3 funclet rows are left out by the tool
- 6b: 0 clashes; 8 debts of the head (`Find` and `Remove`, in 0x00C1A370 and its three funclets); 2 names go from strong to pick-any, both equal to their homes; 1 older copy outside the kit (0x0053E4E0, above)
- 7b with one object per unit, as the gate links: 0 duplicate lines, 11 at the head; gained 0 (logs/ownlink_unit.log). With every row as its own object 10 lines stay, 11 at the head, because each funclet brings the whole text of 0x00C1A370; gained 0 there too.
- package gate PASS, class tables 0 bad, pre-check PASS

Name moves: 0x0053E880 standin to agree_pdb. FINDINGS.tsv says catalog_standin, because the builder's tracker runs without MANIFEST_RELABEL.tsv; the pre-check, which applies it, reads "moves 1 expected 1".

Hand-written files: LABELS.tsv, MANIFEST_RELABEL.tsv, one line each for 0x0053E880. No local commit was needed.

## For the coordinator

- for_main/strong_doubles.py and for_main/test_strong_doubles.py belong into `coordinator/`. Read-only, no gate step calls it. It lists every function that two objects define when at least one definition is strong, also a pick-any copy against a strong home. A unit and its thin rows count once. 18 tests, with planted doubles of each kind and clean pairs; four deliberately broken versions of the tool fail them.
- On the lp5 object set (52,018 objects, about 7 seconds) it lists 4,288 doubles. That set is older than today's head, so the number is a first overview and no finding about the head.
- Its limit: it knows a home only by self_symbols.tsv and reloc_bindings.tsv. A home that has nothing but a `// Leaf:` line is listed under "no home", so that kind is counted too high.

## Not checked

- No full link and no run of the game.
- The behaviour of 0x008A86C0 and 0x00C1A370 is tested with stand-ins for what they call, not against Fable.exe in the emulator.

## Landing

- Queue subject: `land: four functions give up stand-in bodies and a made-up name`
- Body: `The area search by script name and the file manager's CloseFile held cut-down bodies of functions that have rows of their own, with calls to helpers that exist nowhere. They hold the landed bodies now. Two deleting destructors shared one made-up name; they are those of CWideString and list<long>, by FableWin.pdb. All functions keep their bytes and call targets.`
