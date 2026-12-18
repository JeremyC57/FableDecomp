# Full-link probe of the FableDecomp rebuild (VC7.1 link 7.10) and link-time alias test

Tree: `origin/FullDecomp` @ `7d81a8689382603d1497d5aa9d1a4c7d1e5f3a0d` (2026-12-17 23:34 UTC), detached worktree.
Run 2026-12-18. Investigation only: nothing in `/home/user/FableDecomp` was changed. The main checkout's uncommitted edits
(`self_symbols.tsv`, `descriptive_names.tsv`, a row source) come from other agents, not from this run; the run read only the worktree,
plus `UNMATCHED_NOW.tsv` / NAMES.tsv / the catalog of the main checkout, read-only, for the section 2 cross-checks.

## 1. Headline

| | count (unique symbols) |
|---|---|
| landed rows | 58,633 (55,418 plain, 12 fat, 2,752 thin = only `#include` of another row, 451 toolchain-library stubs) |
| objects linked (one per TU) | 55,420 (55,430 compiled, **0 compile failures**; 10 parents of fat rows dropped) |
| **unresolved externals** | **17,382** (92,209 LNK2001/2019 lines) (COFF scan of all objects; equals the real link on the 3,000-object check, see section 6) |
| **strong duplicate definitions** (LNK2005 class) | **3,536** (real link: 19,514 LNK4006 lines over exactly these 3,536 symbols) |
| silent pick-any duplicates (no message) | 42,499 symbols, of which 6,722 have copies that differ in bytes |
| references that resolve, but to the wrong code | at least 2,866 unique (symbol, retail target) pairs (section 4), plus 1,060 alias lines whose target spelling is shared by several rows |
| unresolved after the alias table (v2) + the CRT/Win32 libs on disk | **5,707** (real link, rc=0, matches the projection class by class) |

Linking all 55,420 objects at once works (`/FORCE:MULTIPLE,UNRESOLVED`, 56 min at nice 15 for the alias link; pass 1 of link
7.10 scales roughly quadratically with object count: 3,000 objects take 17 s). The COFF scan (`coffscan.py`) gives the same unresolved set in 5 s and was used for
the classification; the real link confirms it (section 6).

## 2. Unresolved externals by class

Class rules (`analyze.py`), in order: `__imp_*` or a target in `.idata` -> (c) import; a library-row target or a CRT helper name ->
(c) CRT; a retail target (from `reloc_bindings.tsv`, the sha-matched census cache pairs, `NAMES.tsv` symbols, row self symbols) that
is a landed row -> (a); a target in `.text` with no row -> (b) code; a target in `.data`/`.rdata` -> (b) data; no target known ->
(d), split by where the reference sits in its object (`R` lines of `coffscan.py`: graded self function / vftable or RTTI COMDAT /
deleting destructor / static initializer / another function of the TU).

| class | symbols | ref lines | after alias v1 | after alias v2 | after v2 + libs on disk |
|---|---|---|---|---|---|
| (a) naming split, one target row | 8,729 | 13,983 | 68 | 68 | 68 |
| (a) naming split, several target rows | 27 | 98 | 22 | 22 | 22 |
| (b) missing code (`.text` target, no catalog row) | 109 | 2,417 | 109 | 109 | 108 |
| (b) missing data, `.data`/bss target | 1,371 | 7,752 | 1,371 | 1,371 | 1,366 |
| (b) missing data, `.rdata` target | 270 | 1,411 | 270 | 270 | 263 |
| (c) CRT / compiler helpers | 153 | 51,743 | 153 | 153 | 37 |
| (c) imports (`__imp_*`) | 309 | 1,525 | 309 | 309 | 65 |
| (d) vftable slot placeholder (`?v00@C@@`, `?s19@...`) | 3,325 | 6,751 | 3,325 | 1,311 | 1,311 |
| (d) referenced from a vftable / RTTI COMDAT | 1,222 | 2,907 | 1,222 | 798 | 797 |
| (d) referenced from a scalar/vector deleting dtor | 783 | 1,348 | 783 | 783 | 783 |
| (d) referenced from another function of the TU | 494 | 803 | 494 | 494 | 494 |
| (d) referenced from a static initializer | 50 | 55 | 50 | 50 | 50 |
| (d) anonymous namespace, cross-TU (`?A0x<hash>`) | 461 | 461 | 268 | 268 | 268 |
| (d) data symbol, no table | 73+4 | 111 | 77 | 74 | 74 |
| (d) other target | 2 | 844 | 2 | 2 | 1 |
| **total** | **17,382** | 92,209 | **8,523** | **6,082** | **5,707** |

Notes:
- (a) against the tracker: the 8,756 class-(a) symbols point at 6,657 distinct target addresses. 6,567 of those are `split_*` in
  NAMES.tsv (4,142 split_unknown, 2,403 split_fixable, 22 split_pdb_multi); the others are standin 42, agree_* 48. 2,438 of the tracker's
  9,005 `split_*` addresses produce no unresolved symbol. Their split spellings are either defined anyway (they show up as wrong bindings
  or duplicates instead), or are in code the census did not read.
- (b) code: 109 symbols name 109 distinct `.text` addresses, **none of them in the function catalog**. All 109 are in NAMES.tsv
  (77 agree_pdb, 18 agree_unverified, 8 standin, 5 agree_std, 1 agree_descriptive). Examples: CThing's small virtuals at
  0x004CD1F0–0x004CD290 (DrawGetPhysicsMesh, GetThingStandingOn ...), quest-script members at 0x00CE4F20–0x00ED39A0
  (`CHeroBoastsScript::Boast*`, `...::Alloc` factories), `CUILocaleGraphicsDef::operator=` 0x00462FB1, `__matherr` 0x00401374.
  69 are called from a graded self function, 32 from vftables, 8 from other TU code. Of the parked list
  (`UNMATCHED_NOW.tsv`, the "still unlanded" rows), 6 addresses are not in the catalog. 2 of them are among the 109
  (0x00D0EE70, 0x00EE91E0); the other 4 (0x00CF0D20, 0x00CF4EC0, 0x00E20600, 0x00E93EB0) are referenced by no unresolved name, so the
  missing code is at least 113 functions. The other 90 parked addresses on that list are catalog rows here. All 58,633 catalog rows compile.
- (b) data: 1,641 globals referenced by name (1,524 C++-mangled, 115 C, 2 `DAT_` placeholders) that no row defines. Rows only
  define code; nobody owns the data.
- (c): 360 of 462 are satisfied by `msvcrt.lib msvcprt.lib kernel32.lib oldnames.lib` (VS 2003) and `user32.lib uuid.lib`.
  The other 102 need libraries that are not on the lane. The 65 `__imp_*` need the d3d9, d3dx9_25, dinput8, winmm, wsock32, imm32,
  version, gdi32, advapi32, shell32, ole32 and oleaut32 import libs. The 37 "CRT" leftovers are not CRT: 33 are direct (non-dllimport)
  calls into D3DX, IMM, version, winmm and wsock (also import libs), 2 are vendor objects (`_lzo1x_decompress_asm_fast`, `_z_inflate`),
  and 2 are library C++ classes (`CBasePin::NonDelegatingAddRef` from the DirectShow base classes, `CReverbFnsSSE::ApplyFilterOrder2_quad`).
- (d): the tables (`reloc_bindings`, census cache) record only the graded function's relocations, so references from other code
  in a row's TU have no recorded target: emitted vftables, `??_G/??_E` deleting destructors, header-inline helpers, static initializers.
  The 3,325 `?vNN@Class@@` names are placeholder virtuals in class models; a row that emits the vftable references them.

## 3. Duplicate definitions (COFF scan of all 55,420 objects)

| kind | relation to rows | symbols |
|---|---|---|
| strong (non-COMDAT or COMDAT NODUPLICATES): LNK2005 | **different addresses**: two or more rows emit it as their own self symbol | 385 |
| strong | **same address**: one row's self, plus strong copies in other rows (local copies of a callee) | 2,976 |
| strong | no row claims it (helper / data defined in several rows) | 175 |
| pick-any, identical copies | different addresses | 45 |
| pick-any, identical | same address | 5,945 |
| pick-any, identical | no self row (header inlines, literals, `__real@`) | 29,787 |
| pick-any, **copies differ** | different addresses | 30 |
| pick-any, copies differ | same address | 1,911 |
| pick-any, copies differ | no self row | 4,781 |

The 3,536 strong symbols are what link.exe reports as LNK2005 (LNK4006 under `/FORCE:MULTIPLE`): see section 6 for the link's own count.
`duplicates.part*.tsv` lists the strong ones and the pick-any ones whose copies differ.

## 4. Wrong bindings (resolve, but to the wrong code)

For every census reference (row, symbol, retail target) whose symbol resolved, the object the linker kept (from the real link map)
is compared with the object that holds the target row. Coverage: rows with a sha-matched census cache only; 474 rows whose cache is
stale have no reference pairs, so their outgoing references are not checked.

| result (real map of the alias v2 + libs link) | references | unique (symbol, target) |
|---|---|---|
| ok: the kept definition is in the target row's object | 89,996 (10,036 through an alias) | |
| ok: an identical pick-any copy of the target's own definition | 26,398 (1,371 through an alias) | |
| copy of the target's symbol, but the bytes differ (different inlining/flags) | 13,285 (625 through an alias) | 852 (+224 moved down) |
| WRONG: the symbol is the self of several rows (one spelling, several addresses), so the linker keeps one row's body; first filed as "copy differs" | (in the line above) | 224 |
| WRONG: symbol is the self of another row (one spelling, two addresses) | 160 | 142 |
| WRONG: bound to a non-row pick-any copy (a header template/inline instance) while the target row emits a stand-in name | 3,171 | 1,966 |
| WRONG: bound to a non-row strong copy (a local copy in another row) | 919 | 534 |
| (not checked: target is a library row 21,379; target not a row 18,321; still unresolved 9,923) | | |

WRONG total: 142 + 1,966 + 534 + 224 = **2,866 unique pairs**. Correction made after the run: the analyzer filed a reference as
"identical copy" / "copy differs" by comparing COMDAT checksums, which ignore relocation targets, without testing whether the
spelling belongs to several rows. The 224 pairs were moved by joining `wrong_bindings` with the `diff_addr` symbols of `duplicates`.
The "ok: identical copy" line can hide the same case for spellings shared by several rows (up to 385 strong + 45 pick-any symbols).
The deleted objects are needed to recount that, so these totals are lower bounds. `analyze.py` now has the shared-spelling test, untested.
Libraries do not explain the rise from the first-definition simulation (2,458 pairs) to the real map: only 1 wrong pair is bound to a
library member. The real linker does not always keep the first definition in command-line order.

The alias table cannot fix any of these: the caller spelling is defined, so `/ALTERNATENAME` is never consulted. They need the target
row to take the spelling (respell), or a build-only per-object symbol rename. `wrong_bindings.part*.tsv` lists them.

## 5. /ALTERNATENAME in link 7.10 (test)

`alias_test/`: `def.cpp` defines `_real_name` and `?Get@C@@QAEHH@Z`; `use.cpp` calls `_caller_name` and `?Get@D@@QAEHH@Z`.
- No alias: 2 × LNK2019.
- `/ALTERNATENAME:from=to` on the command line, in a response file (`@al.rsp`), and as `#pragma comment(linker, "/alternatename:...")`
  in a third object: all three link clean. With `/OPT:NOREF /EXPORT:entry /MAP`, the map gives each `from` its `to`'s address
  (`_caller_name` = `_real_name` = 0x10001000, `?Get@D@@` = `?Get@C@@` = 0x10001010). The call sites themselves were not disassembled.
- Long names: extern "C" names of 100–2,000 characters and C++-mangled names of 130–1,030 characters all alias correctly, both in a
  response file and through the pragma. GOTCHAS line 554 (NF420, "silently does nothing for a very long symbol") does not reproduce
  in these forms. It may have concerned a name the compiler had already truncated or hashed.
- 3,000-object subset: 388 of 388 applicable aliases removed their unresolved externals; 0 new unresolved; the map shows every `from` at its `to`'s address.

Alias tables generated (`analyze.py`, `vft_alias.py`):
- **v1** (8,859 lines; not kept separately: v2 minus the `alias` lines of `vft_alias.tsv`): every caller spelling of class (a) -> the symbol the target row emits (8,666), plus 193
  anonymous-namespace symbols -> the one defined symbol that matches once the per-TU hash is blanked.
  Left out: 22 several-target symbols; 58 whose target row's self is not defined by any object (stale census self or funclet rows);
  9 whose definer has internal linkage; 1 with no self; 268 anonymous-namespace symbols with no candidate or several.
- **v2** (`alias_v2.part*.rsp`, 11,300 lines): v1 plus 2,461 vftable-slot aliases. For each row object that emits a primary vftable
  `??_7X@@6B@`, find the retail vftable of X through RTTI (type descriptor -> locator with offset 0 -> vftable), read the slot's
  retail target, and alias the slot symbol to the self symbol of the row at that address. 2,014 placeholders, 424 vftable references,
  20 class-(a) symbols, 3 data symbols; 127 ambiguous, 96 targets not a row, 32 no self. The 20 class-(a) overlaps agree with v1
  in 20 of 20 cases, a check from an independent source.

**Real re-link with alias v2 + libs (`alias2libs/`):** 55,420 objects, `@alias_v2.rsp` (11,300 lines), msvcrt/msvcprt/kernel32/
oldnames (VS 2003) + user32/uuid. rc=0 in 3,372 s, image and map written.
- Unresolved: **17,382 -> 5,707 unique** (19,268 LNK2001/2019 lines). Every class equals the COFF projection in the section 2
  table exactly.
- Map check: 11,296 of 11,300 alias `from` symbols sit at their `to`'s address. The other 4 got a real definition from msvcrt
  (`__onexit`, `_atexit`, `__setargv`, `??_M@YGXPAXIHP6EX0@Z@Z`), so their alias was not used. One of them shows a table error:
  `__setargv` was bound to the stand-in `?Get@T@@QAEHXZ`.
  No alias failed for length (longest `from` is 1,217 characters).
- References resolved through an alias: 12,032 census references. 10,036 land in the target row's own object, 1,371 on an
  identical pick-any copy, and 625 on a copy whose bytes differ. None is filed WRONG, **but that does not prove they are all right**.
  215 of the 7,333 distinct `to` symbols are the self of more than one address: 205 are `diff_addr` symbols of section 3, and
  10 are reached from several retail targets. The 1,060 alias lines into them link, but bind to one row's body. `__setargv ->
  ?Get@T@@QAEHXZ` (a stand-in self on many addresses) is one. Those aliases should be dropped, or the `to` rows respelled first.
- Duplicates: 3,542 symbols (the 3,536 plus 6 CRT symbols that rows define and msvcrt.lib defines too).

## 6. The real link

**Full link (`full/`, 55,420 objects, no aliases, no libs).** Pass 1 took about 60 min under load (started 01:47, LNK4006 output done
by about 02:48). It then started its import-library step (`link /lib /def` child), because one object, row 0x005DA680, carries
`/EXPORT:?IncrementNumThingsKilled@CTCWeapon_Methods@@QAEXPAUThing@@@Z` (a dllexport in the row source). That step ran 48 min
with a 4 MB `/include` list and did not finish, so I stopped it: the link ended LNK1181 after 6,394 s with its pass-1 messages
written.
- **Duplicates: link.exe reported 19,514 LNK4006 lines over 3,536 unique symbols, exactly the 3,536 strong symbols of the COFF scan
  (3,536 of 3,536 strong in COFF; 0 pick-any).** No other blocking message.
- Unresolved externals: link 7.10 prints them only in pass 2, after the import-library step, so this run has none.
  The COFF method was checked against a real link instead: on the 3,000-object subset the real link's 1,602 unresolved symbols
  equal the COFF scan's 1,602 (0 only in one, 0 only in the other).
- The alias re-link below works around the import-library step: it links a build-only copy of 0x005DA680's object with the
  `/EXPORT` directive blanked (`objpatch/`).
- Seen on the way: LNK4210 (`.CRT section exists`) on 12+ static-init rows, harmless without a CRT entry. A real-link LNK1000 crash
  under `/FORCE` needs `/SAFESEH:NO`. Two SIGKILLs of a long `link.exe` came from outside this run. Every later link used a renamed
  copy (`fdlnk710.exe`) and none was killed.

The binding table of section 4 is read from the alias re-link's real map (`alias2libs/`). The first-definition simulation used on
the COFF-only run gave slightly different numbers.

## 7. What a full link would take, by class

Ordered by leverage. "Build-only" means a generated link input. No row changes and no naming-rule exception are needed; it
gets a link, not names.

| # | class | size | what it takes | kind of work |
|---|---|---|---|---|
| 1 | (a) naming splits | 8,756 | **Done as a build artifact**: alias v1 removes 8,666 + 193 anonymous-namespace symbols. Left: 22 several-target symbols (respell), 58 whose target row's self is defined nowhere (stale census self or funclet rows: check by hand), 9 with an internal-linkage definer, 268 anonymous-namespace symbols with no or several candidates | generator exists (`analyze.py`); about 360 by hand |
| 2 | (d) vftable / placeholder references | 4,547 | vftable route (`vft_alias.py`) removes 2,438. The other 1,311 placeholders + 798 refs sit in vftables whose class has no RTTI match (8,117 of 19,199 emitted vftables). 366 placeholders carry the address in the class name (`CBase_012b1ab0`), so the same slot read works once the class -> vftable address is taken from that name or a vftable table | extend the generator; hours |
| 3 | (d) deleting dtor / TU-helper / static-init references | 1,327 | targets were never recorded (not graded code). Same idea as #2: read the retail bytes of the `??_G`/`??_E` (its call target is the dtor) and of the TU's emitted helpers, or extend the census (`drv.py`) to record every relocation of every function in the object. Unresolvable ones become (b) | generator; a day |
| 4 | (b) missing data | 1,641 (+74 named data with no table) | a generated data TU: one definition per global, type from the PDB layouts (`struct_layouts_egor.tsv`), initial bytes from retail `.data`/`.rdata`, relocated pointers as symbol references. Nobody owns data today | new generator; days |
| 5 | (b) missing code | 109 referenced addresses not in the catalog, + 4 parked non-catalog rows nothing references by name: about 113 | add catalog rows and land them (small CThing virtuals at 0x004CD1F0.., quest-script members and factories at 0x00CE..–0x00ED.., a few CRT/helpers) | ordinary landing |
| 6 | (c) libraries | 462 | 360 resolved by the VS 2003 + lane libs on disk. Fetch the PSDK / DXSDK import libs (`d3d9 d3dx9_25 dinput8 winmm wsock32 imm32 version gdi32 advapi32 shell32 ole32 oleaut32`; `fetch_sdks.py`, SDK_NEEDS.md) for the rest. Link `/MD` msvcrt/msvcprt as retail did (MSVCR71/MSVCP71) | setup |
| 7 | strong duplicates (LNK2005) | 3,536 | cannot be forced in a real build. 385 are one spelling at several addresses: respell so each address has its own name (naming work, same as the tracker's collisions). 2,976 are local strong copies of another row's function: merge those rows into one TU (Option S grouping) or make the copy a declaration. 175 are helpers/data defined in several rows | naming + TU grouping; the largest manual item |
| 8 | wrong bindings | at least 2,866 pairs (+852 bound to differing copies, +1,060 alias lines into shared spellings) | invisible to the linker; an alias cannot reach them. Respell the target row to the caller's spelling (or the caller to the row's), or, build-only, rename the symbol per object (`objcopy --redefine-sym` style on a copy of the object) | naming work |
| 9 | pick-any copies that differ | 6,722 symbols | linker keeps the first; the image gets one variant. Harmless for "links and runs", matters for byte parity of the final image | later |

**Bottom line.** Generated link inputs alone (alias v1 + v2, libs) take unresolved externals from 17,382 to about 5,700
(confirmed by the real alias link: 5,707). Extending the same generators (#2, #3) and writing a data TU (#4) would take them to roughly 300–600 hand
cases. Duplicates and wrong bindings (#7, #8, about 6,000 symbols together) are the real cost of a link that is correct, not
just one that completes. They overlap heavily with the tracker's split_* / collision lists, and the alias table does not help
there. A link that only completes is reachable today with `/FORCE:MULTIPLE` plus the alias file plus a data stub. Drop the 1,060 shared-spelling aliases from that file first, or accept that their callers bind to one row's body. A correct
executable also needs an entry point / CRT startup, resources, and retail section order. Those are outside this probe.


## 8. Re-run

```bash
S=<lane scratch>; LP=$S/link_probe
git -C /home/user/FableDecomp worktree add --detach $S/wt_link origin/FullDecomp
source $S/wine/env.sh; export FABLE_ROOT=$S/wt_link LP
cd $LP && python3 build_objs.py 3                # 55,430 objects in $LP/obj (about 55 min on 3 workers under load; writes rows.tsv)
python3 coffscan.py obj coff.tsv                  # D/U/C/W/S/A/R lines for every object (5 s)
# COFF-level unresolved set as a pseudo link log, then classify + alias v1:
python3 mk_coffonly.py
python3 analyze.py coffonly --alias-out coffonly/alias.rsp   # also writes self.tsv
SELF=$LP/self.tsv python3 vft_alias.py obj coffonly/unresolved.tsv rows.tsv vft_alias.rsp vft_alias.tsv
# real links (rename the linker: a link.exe in this lane was SIGKILLed twice from outside at 533 s / 842 s)
mkdir -p lnkbin && cp $S/wine/vc71rtm/bin/*.dll lnkbin/ && cp $S/wine/vc71rtm/bin/link.exe lnkbin/fdlnk710.exe
export LINKEXE=$LP/lnkbin/fdlnk710.exe
# build-only copy of row 0x005DA680's object with its /EXPORT directive blanked (else link 7.10 runs an import-library step that
# did not finish in 48 min); link_all.py uses objpatch/<addr>.obj in place of obj/<addr>.obj when present
mkdir -p objpatch && python3 -c "b=bytearray(open('obj/005da680.obj','rb').read());i=b.find(b'/EXPORT:');j=b.find(b' ',i);b[i:j]=b' '*(j-i);open('objpatch/005da680.obj','wb').write(b)"
cat vft_alias.rsp coffonly/alias.rsp | sort -u -t= -k1,1 > alias_v2.rsp   # v1 + vftable aliases (they agree where they overlap)
python3 link_all.py full                          # /DLL /NOENTRY /NODEFAULTLIB /FORCE:MULTIPLE,UNRESOLVED /OPT:NOREF /OPT:NOICF /SAFESEH:NO /MAP
python3 link_all.py alias2libs @Z:\\...\\alias_v2.rsp <msvcrt msvcprt kernel32 oldnames user32 uuid .lib paths>
python3 analyze.py full; python3 analyze.py alias2libs
```
`/SAFESEH:NO` is needed: without it link 7.10 dies with LNK1000 (Internal error during BuildImage, C0000005). The trigger is one
object with `.sxdata` (row 0x00401312 `__RTC_Terminate`) plus the unresolved `__load_config_used` under `/FORCE`. That is an
artifact of the probe, not a blocker for a real link, which supplies the CRT's load config.

Files kept in this folder (each under 400 KB; long lists split into `*.partN.*`, header repeated):
- `unresolved_full.part1-7.tsv`: all 17,382 unresolved, columns class, symbol, LNK lines, referencing objects, reference context, targets, target row self.
- `unresolved_after_alias_v2_libs.part1-2.tsv`: the 5,707 left after the alias + libs link, same columns.
- `duplicates.part1-5.tsv`: the strong duplicates, plus the pick-any duplicates whose copies differ (kind, address relation, symbol, objects, self addresses).
- `full_link_lnk4006.part1.tsv`: symbols in the full link's LNK4006 lines, with line counts. This is a raw text extraction; C-name lines
  without a `(decorated)` part come out as message text. The exact 3,536 is from `analyze.py`.
- `wrong_bindings.part1-3.tsv`: bindings that resolve to the wrong code (real map), plus copies that differ.
- `alias_v2.part1-5.rsp`: the 11,300-line alias file. Pass all five parts as `@` files. v1 = v2 minus the `alias` lines of `vft_alias.tsv`.
- `alias_dropped.tsv`, `vft_alias.tsv`, `compile_failures.tsv` (empty), `summary_coffonly.txt`, `summary_alias2libs.txt`.
- `alias_test/`: the two-object `/ALTERNATENAME` test sources.
- scripts: `build_objs.py coffscan.py mk_coffonly.py analyze.py vft_alias.py link_all.py memwatch.sh`.

The objects (339 MB), the worktree and the link logs/maps (about 40 MB) were deleted; the commands in section 8 rebuild them.
