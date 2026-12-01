# V4 — adversarial verification of wfb1 pool 4, batch B4 (porter WFB1P4) — 2026-12-01

Result: 5 of the 6 ready rows are not refuted and may land (0047756c, 00af89f0, 00b564c0, 00c0c950, 00c5e480). 00788198 is blocked:
its table add does not reproduce and its basis needs a coordinator ruling. Four hand-back fixes. One slip of my own, first.

## My own slip: I wrote two stray paths into the repo (please remove them; I may not `rm`)
One census command ran with relative paths after `env.sh` had changed directory into the repo. It created:
- `/home/user/FableDecomp/evidence/` (new directory, 7 files `census_pk_<addr>.txt`, 668 bytes each, error text only)
- `/home/user/FableDecomp/work/addrs2.tsv` (70 bytes; `work/` is the repo's never-committed scratch dir)

Neither touches a source, header, oracle or catalog file. Every later write used absolute paths under V4/. Nothing else was written
outside V4/. The landing marker was absent before every compile; the six repo sources were cmp-equal to the porter's `orig/` at the
start and at the end.

## What I ran myself, and what I only read
- Ran (V4/work sandbox `rsroot`, the porter's toolkit copied to V4/tools with the folder path changed): purity; vland HEAD and new,
  non-strict and strict; relocation-masked leaf compare; `.drectve`; pk_all `--leaf` with `--addrs`; laymove r3; llvm-nm on all 12
  objects; my own vftable slot reader (V4/tools/vslots.py, a direct COFF read); a read of the retail dwords and the import directory
  from Fable.exe; the PDB / data_vas / table greps; a self census of 348 landed rows (below); the T3 scan in every column.
- Read only (porter's evidence): name_gate, the definer link, the tracker dry run, apply_table `--dry`, hash-keyed lists.

## The seven checks
1. **Purity** (classify + baked_data_addresses + baked_string_addresses + baked_symbols, the landed_metrics rule): HEAD
   `baked_address` x 6, new `genuine` x 6 with empty baked lists.
2. **vland** (stock, own payload): non-strict HEAD RELOCATION_MATCH PASS x 6, new RELOCATION_MATCH PASS x 6, graded symbol = each
   row's Leaf. Strict: HEAD HEADER_POLICY x 4 (0047756c, 00af89f0, 00b564c0, 00c5e480) and PASS x 2; new RELOCATION_MATCH PASS x 6.
   Logs: V4/evidence/vland_B4{h,n}.txt, strict_B4{h,n}.txt.
3. **The new relocation.** Masked leaf compare: MASKED_EQUAL x 6, 0 unmasked differing bytes, every HEAD relocation kept, one new DIR32
   per row with addend 0. The retail dword at each site (read from Fable.exe) is the baked address.

   | row | new DIR32 symbol | retail dword | identity of the symbol at that address |
   |---|---|---|---|
   | 0047756c | `??_7CEngineLocalDetailObjectDef@@6B@` | 0x0123634C | data_vas RTTI vftable; table line (witness 00477cd2); Ego_d carved set (one PDB) |
   | 00788198 | `?STrapCycle@?A0x99bf6e94@@3VCCharString@@A` (my object) | 0x013BAE00 | name and anonymous namespace from Ego_r + FableWin (`dynamic initializer for 'STrapCycle'`); retail 0x0121F074 constructs 0x013BAE00 from "TRAP_CONTINUOUS"; the `?A0x` hash differs per compile path (block B1) |
   | 00af89f0 | `??_7?$CDynamicObjectHeap@$0JM@$0IDE@@@6B@` | 0x0129F644 | data_vas RTTI vftable; table line (witness 00af87c0); no PDB set has the <156,2100> instance (Ego_d has other instances); the spelling is the template mangling of the RTTI arguments |
   | 00b564c0 | `??_7CVertexBufferWin32@@6B@` | 0x0129BA20 | data_vas RTTI vftable; table line (witness 00bb63a0); Ego_d carved set (one PDB) |
   | 00c0c950 | `__imp___strrev` | 0x014401B8 | Fable.exe import directory: MSVCR71.dll!_strrev (own read; 0x0144002C = _strupr, the 0x00C0C910 precedent) |
   | 00c5e480 | `??_7CSalThread@@6B@` | 0x012B90EC | table line (witness 00c5ed90); no PDB (GameCODA); CODAApi.lib of the SDK copy defines `??_7CSalThread@@6B@` and `??1CSalThread@@UAE@XZ` (llvm-nm); retail slot 0 = 0x00C5E4A0, the landed `??_GCSalThread` |

   New selves: `??0CEngineLocalDetailObjectDef@@QAE@ABV0@@Z` Ego_r + FableWin (unchanged); `??1CVertexBufferWin32@@UAE@XZ` FableWin only
   (one PDB); `??1CSalThread@@UAE@XZ` no PDB, SDK name (DESCRIPTIVE line present); the <156,2100> destructor in no set (DESCRIPTIVE
   line present; FableWin has four other `??1?$CDynamicObjectHeap@...@@UAE@XZ` instances, so the form is PDB style).
4. **What the new objects define.**
   - pk_all `--leaf --addrs`: 0 NEQ x 6. Gained copies EQ: `??_GCEngineLocalDetailObjectDef` 28/28 at 00477943, `??_G<156,2100>` 43/43
     at 00af8a70, `??_GCVertexBufferWin32` 43/43 at 009e2890, `??_GCSalThread` 52/52 at 00c5e4a0. NOADDR, leafref n / reach n: the three
     harness functions, the placement `operator new`, `??1CVertexBufferBase`, `?Close@CSalThread`.
   - Vftables (own COFF read): 4 emitted, 33 slots. Every slot symbol is either tabled at exactly the retail slot target or untabled;
     none is tabled at another address. Untabled: `??_E<156,2100>` (retail 00af8a70), `?DoLock@CVertexBufferWin32@@EAEPAEKKK@Z`
     (00a63240), `?DoSizeof@CVertexBufferWin32@@EBEKXZ` (00a63140), `??_ECSalThread` (retail slot 0 = 00c5e4a0, read from the exe).
     No NEQ vftable. This agrees with the porter's slot_summary.
   - Strong symbols: only the three harness functions and the unchanged selves of 00788198 / 00c0c950. No harness name occurs in
     rebuild/src or rebuild/include. No landed `// Leaf:` line equals a new self.
   - **Self census (own, 348 landed rows compiled at HEAD, all grading MATCH or RELOCATION_MATCH PASS: the 238 sources naming CVertexBufferWin32, the 64 naming CDynamicObjectHeap, and the 43 naming CEngineLocalDetailObjectDef, CSalThread, CSalOutputKS.h or its opt-in).**
     The porter's census covered opt-in users only and says no landed row defines `??1CVertexBufferWin32@@UAE@XZ`. That is wrong:
     19 landed row objects define it, all pick-any, none strong (V4/evidence/selfcensus_pk.tsv). 12 read EQ 22/22 at 0x00B564C0. 7 read
     NEQ (5 v 22): 00b52250, 00b8d780, 00babb50, 00bb63a0, 00bb6e00, 00bba480, 00bc4d90 (row-local models whose implicit destructor
     is the 5-byte base jump). The pair (`??1CVertexBufferWin32@@UAE@XZ`, 00b564c0) is a table line at HEAD (witness 00bb6520), so
     these copies are HEAD debt in rows B4 does not edit (R525-1); see fix F2. `??1CSalThread`: 00c5e4a0 / 00c5eca0 / 00c5ed90, pick-any,
     EQ 32/32. `??1<156,2100>`: 01224540, pick-any, EQ 22/22. No other definer of either in the census. The copy constructor of
     0047756c goes from strong to pick-any; its one other definer, 00478104, is pick-any and reads EQ 300/300 at 0x0047756C
     (V4/evidence/selfcensus_pk_e0.tsv). Test objects that define these names are not row objects and were not graded.
5. **Row-local class for a header class (R520-2).** The four vftable rows include the engine header and define no class. 00788198
   keeps HEAD's `CEngine3` and 00c0c950 keeps HEAD's `MsgEventList`; both models are byte-for-byte HEAD's, and the reason is checkable:
   engine/CTCMeleeTrap.h declares no InitialiseContinuousPlay and engine/CString.h declares only MakeUpper (F-B4-4, F-B4-5, T3 lines
   531 and 3166 stay open). 00af89f0 defines the template destructor body in the row: it is the row's own self, the header declares it,
   and landed 0x01224540 emits the same body EQ. Not a block.
6. **`__asm` / `naked` / `_emit` / `volatile`:** none in rows/ or the six tests.
7. **Hand-back shape.** RESULTS.tsv: one header + 6 lines, all ACCEPT, unchanged selves in both columns. UNITS.tsv 6 own units, kind
   `-`. head/payload.json has the 6 rows. TABLE_CHANGES: 4 lines, each witnessed by a run row; the 2 deletes are right (no other source
   in rebuild/src emits either spelling); the 2 adds are not PDB-set spellings (B1, N1). EXPECTED_MOVES.tsv equals the 5 status moves
   of tracker/trkdiff_B4.txt; totals and REPO_STABLE stamps agree. No binaries, oracle.tsv, byte dumps or file over 300 KB outside
   work/. The six rows' lock `owner` files read `released`.

Layout (own laymove r3): 6 member lines, numeric, all SAME_OFFSET.

## Problems
- **BLOCK B1 — 00788198.** The row adds a table line whose symbol is in no PDB set: `?STrapCycle@?A0x..@@3VCCharString@@A -> 013bae00`.
  The wfb1 brief says to hold on a table add of a non-PDB spelling. The datum is registered only as `style` (descriptive_names line
  1602), pending/2026-11-25_nf415_handback/HOLD_ROWS.tsv line 23 holds this row for an Option S unit with its definer, and the porter's
  own RN-B4-5 / RN-B4-6 ask for the ruling. I cannot grant that basis. The source change itself is sound (checks 1-6 pass).
  Unblock: a coordinator ruling that a per-TU `?A0x` spelling of a PDB-named anonymous-namespace datum may be added, with the add
  taken from the landing object.
  Evidence for the ruling: the name and the anonymous namespace are in Ego_r + FableWin. The hash in the add (e9c87872) is the porter's
  compile path; my object emits 99bf6e94. That does not single this row out: the landed siblings 0x00788406 / 0x007884F5 use the same
  form and their tabled hashes (f2fa07dc, bede6206) do not reproduce here either (ae4599c5, e261fc1f), nor does the definer's
  (0121f074: f91fa7da tabled, ace25f12 here). Every tabled `?A0x` data line is a build-path spelling that the tracker merges.
  If the row is held, the lander drops: its rows.txt / RESULTS / UNITS / head payload entries, the STrapCycle TABLE_CHANGES add, its
  DATUM_WITNESSES line, and T3_PULL lines 3167 and 531. EXPECTED_MOVES needs no change (no status move depends on this row).
- **FIX F1 — T3_PULL.tsv misses T3_PORT_QUEUE line 3163** (nf415, column 2 `vtable`). It describes these rows (HOLD_ROWS.tsv lines
  7, 29, 32, 45 list 0047756c, 00af89f0, 00b564c0, 00c5e480). Action: pull_and_restore with the count lowered. The lander's T3 hold
  keys on `0x<addr>` in columns 2 / 3, so this line holds nothing. Same miss as V1's F1.
- **FIX F2 — 00b564c0: the self census is wrong and DEBT lines are missing.** 7 landed rows carry a NEQ pick-any copy of the new self
  (list in check 4). Add a DEBT line (R525-1) naming them; the definer link was run without these 19 definers, but all are pick-any
  and the row's own copy is Selection Any, so no duplicate can arise. Four census objects (rows or their tests; not split) define the non-virtual spelling
  `??1CVertexBufferWin32@@QAE@XZ`.
- **FIX F3 — 00b564c0 source comment** says "Ego_r.pdb / FableWin.pdb ??1CVertexBufferWin32@@UAE@XZ"; only FableWin has it (the
  porter's own pdb_sets.tsv says so). Correct the comment to FableWin (one PDB).
- **FIX F4 — the two stray repo paths** of my slip above need removing by the coordinator.
- **NOTE N1 — 00c0c950:** the `__imp___strrev -> 014401b8` add is not in a PDB set either. I pass it: my object emits it character
  for character, the import directory names the slot, 308 `__imp_` lines are tabled, the wfb1 brief itself asks for the `__imp_`
  reference, and the tracker grades the record agree_std. Coordinator may confirm (RN-B4-6).
- **NOTE N2 — 00b564c0:** slot pairs DoLock / DoSizeof are untabled because their targets land under stand-in selves (F-B4-3,
  D-B4-1). The same vftable is emitted by landed rows at HEAD; not applied, as R527-1 asks.
- **NOTE N3 — 00788198 and 00c0c950** keep stand-in selves and models (D-B4-2, D-B4-3); purity will now count them genuine while T3
  lines 531 and 3166 stay open.
- **NOTE N4:** the harness functions and the placement `operator new` of 0047756c are non-retail symbols (NOADDR, reach n), as in
  pool 1.
