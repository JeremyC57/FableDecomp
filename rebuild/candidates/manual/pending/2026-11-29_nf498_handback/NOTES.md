# NF498 (2026-11-29): Phase 0 of the naming-queue plan, the measurements

## Ground rules followed
- **Read only.** I wrote only in this folder and ran no git.
  - `tools/ns498.py` is naming_status.py with `git()` stubbed. Its NS_OVERLAY root is used for the sandbox dry runs.
  - No header edits.
- **Snapshot.** The repo moved during the run. All hand-back numbers are recomputed against **HEAD 453dafb731**, as the coordinator
  asked (`work/st_453`). The item-5 dry run was repeated there too (`work/st_453` v `work/st_453f`).
- **Locks.** I took 138 of the 139 item-5 rows; 0x00BF8810 was HP3's, so I skipped it. All are released.
- **Compiles.**
  - Every compiled source was prechecked in an earlier call (`work/pre_*.log`, all PASS).
  - Three vland jobs ran one at a time, each under `timeout 900`. `g_head` was cut by its timeout after 8 rows: the lane's
    behaviour-test compiles time out at 180 s each. `g_head2` and `g_new` followed.
  - The build dirs are cleaned with clean.py.
- **A refused command.** One of my commands carried a stray `rm -f /dev/null`. The permission layer refused it and nothing ran. I
  re-sent it without that part.
- **Byte check.** `grep -rlE '([0-9a-f]{2} ?){24}'` over the whole folder outside work/ finds nothing. Address lists are
  comma-separated so they cannot trip it. The oracle.tsv files (retail bytes) stay in work/.

## Item 1: FAMILIES.tsv, STREAMS.md, SCREEN_BE.tsv
- FAMILIES.tsv: 6,420 families (stem x status x tier) over the 21,499 open addresses. Columns: stream, family, status, tier, addresses,
  rows touched, shared header, T3 lines (count and top tags), blockers, sample.
- SCREEN_BE.tsv: the name-level readiness screen for B / E / A2 (`tools/screen_be.py`), the same kind of screen as stream A's.
- The table is in STREAMS.md. Ready now by name-level screens:
  - A: 60;
  - A2: 2;
  - B: 508 member renames (917 are `??_G` / `??_E`, a vtable-emission stop; 259 class moves);
  - E: 1,244 member renames (595 class moves).

## Item 2: rtti/
- The regenerated rtti-vtables.tsv is byte-identical to the committed file.
- It is partial by design: one row per function. Retail has 74,922 vftable slots; 1,525 functions sit in 2+ classes' vftables.
- The tracker does not read the file, so the dry run moves 0 addresses. `rtti/rtti-vtables-full.tsv` lists every slot.

## Item 3: T1_BLOCKERS.tsv and T1_READY.tsv (1,702)
- **Histogram:**

| Blocker | Addresses |
|---|---:|
| port_line | 901 |
| held | 441 |
| data_target | 253 |
| binder_standin | 44 |
| census | 2 |
| header_type | 1 |
| **ready** | **60** |

- With the stale T3 lines closed (DROP_STALE=1), 66 are ready.
- T1_READY.tsv holds 2 batches by class: 50 targets / 50 caller rows, then 10 / 10.
- land_scripted holds the rows it EDITS (the binders), so a target's own T3 line blocks only the binders it names, or all of them for
  a census line.

## Item 4: UNVERIFIED_TRIAGE.tsv (4,029 at 453dafb731)
| Bucket | Addresses |
|---|---:|
| pdb_letters (other access / virtual / static / const) | 442 |
| pdb_cc | 7 |
| pdb_classkey | 4 |
| pdb_wchar (R495-W) | 47 |
| pdb_sig (same name, other signature) | 498 |
| pdb_scope (missing namespace nesting) | 250 |
| sdk_exact | 75 |
| sdk_letters | 4 |
| Ego_d | 0 |
| **anniv_class_agrees** | **24** |
| **anniv_class_differs** | **4** |
| **fse_name** | **5** |
| none:other | 1,319 |
| none:flattened_or_madeup | 675 |
| none:libpk_coda | 492 |
| none:vendor_class | 127 |
| none:standin_missed (R498-9) | 56 |

- **Ego_d gives 0.** Its carved set is nearly all `??_7` / `??_R` data; there was no function hit under any key.
- **Overlaps.** The two extra columns `fse_name` / `anniversary_class` show every row's FSE / Anniversary evidence, whatever its first
  bucket. 6 rows have an FSE name; 65 sit in an Anniversary-named vftable (37 of them are already pdb_letters).
- **The FSE manifest (refs/fse_api_manifest.json):**
  - It has 947 script-API functions. Each entry has a name, a scope (Entity / Quest / ...), types and a description, and **no
    addresses**. The coordinator's note said "with addresses"; the file has none.
  - So it can only match names, and its names are the Lua-facing API names (Wait, EndCutFade), not engine member names. 5 first-hit
    matches; it is weak evidence.
- **The Anniversary RTTI class names (docs/re_reference/FABLE_ANNIVERSARY.md):**
  - `tools/anniv_vt.py` read the slot functions of the 949 TLC RTTI-less vftables it names (vt_confirmations.tsv +
    candidate_names.tsv) from the retail .rdata: 11,120 slots.
  - Of the 28 agree_unverified addresses whose first evidence is Anniversary: 12 come from the string-literal matches, 14 from order
    alignment, 2 from medium candidates.
  - The 4 "differs" are shared or inherited slots, e.g. a GlobalThings CTestGateSwitch vftable slot spelled under CEndGameBarrier.
- **Is the Anniversary source independent? (for R497-2)** Yes for the class NAME, partly for the vftable mapping:
  - The name comes from Anniversary's own RTTI TypeDescriptors: a different build (VS2010, 2014) with real RTTI. It is not derived
    from TLC's vftable placement or TLC's catalog.
  - The TLC vftable <-> Anniversary class mapping is made two ways:
    - **string-literal matching** of each TLC vftable's own slot functions: 316 confirmations, validated 257/258, using no TLC name;
    - **order alignment between anchors**: 111 strict + 240 loose. The anchors are TLC vftables already named in the catalog, so
      these depend partly on TLC's own names.
  - For R497-2's 35 script-row owners, use only string-literal rows, and with the Anniversary README's four checks:
    - the PDB has the exact class and nesting, and the slot's method;
    - the slot layout agrees with classes named by other evidence;
    - the function address is referenced by exactly one dword (never a shared base slot).
  - Order-aligned rows are not an independent second source.

## Item 5: batches/leaf/
- **The 139 rows** are 111 toolchain stubs and 28 compiled rows.
- **b1 lands** (1 row, 0x00C6BE60). Gates:
  - vland RELOCATION_MATCH PASS, HEAD = new;
  - objgate ALL_EQ (a planted control flags NEQ);
  - the graded symbol is the Leaf;
  - it is not in T3_PORT_QUEUE, and its claim is `done`.
- **lib1-3 (109 rows) wait for R498-3.** They are toolchain Leaf rows in apply_rows.py form, since land_scripted cannot gate a stub
  that has no object.
- **29 are held:**
  - 24 DIFFER (R498-10);
  - 1 under HP3's lock;
  - 2 whose Leaf would make a new split;
  - the 2 `_timeSetEvent@20` thunks.
- **Dry run at 453dafb731:** unmeasured 102 -> 18, Leaf `none` 139 -> 29, 0 new splits.

## Item 6: T3_AUDIT.tsv (3,940 lines)
- **stale: 408**
  - 304 stale:done_binder (census / stand-in binder ports): 0 false in the samples;
  - 98 stale:done_other: 2 of 20 sampled were false (header / same-TU body work);
  - 5 unbound;
  - 1 self fixed.
- **check: 392**, by kind:

| check kind | Lines |
|---|---:|
| debt | 79 |
| bytes (DIFFER / reauthor) | 78 |
| binder_absent | 84 |
| identity_self_only | 63 |
| unit_open | 56 |
| binder_fixed | 17 |
| nonnaming | 12 |
| class_text | 3 |

- **live: 3,140**, including 170 lines whose column 2 is free text, which I did not audit.
- **Sampling.** The first 25-line sample of the unguarded stale set had 2 clearly wrong and 2 uncertain. The guards (bytes, identity
  through the self only, the binder being the address, other open addresses, non-naming units) came from it. A second sample had
  4 of 25 false; after that the remaining split was sampled 20 lines (2 false, both in done_other).

## Item 7: SHARED_NAMES.md + E1_DATUMS.tsv
- **The 485 `_$E1` group:** the per-TU dynamic initializers. The self name is correct at every address.
  - 349 have a datum X that is a `dynamic initializer for 'X'` proc name in both Ego_r and FableWin; 136 are stand-in.
  - NF496's 0x0122A9E0 form helps only the rows that bind stand-ins.
- **The 65 `_$E2` group (33 in both PDB sets):** the form's direct domain.
- **The 279 + 157 release copies:** these need one CIVCountedPointer identity ruling. They have no callers and no RTTI.
- **The 226 deleting destructors:** R496-3's no-RTTI route.

## Item 8: MULTI_PDB.md
No pair was compiled. The verdicts:

| Verdict | Addresses |
|---|---:|
| plausible ICF folds (15 structural + 11 named forwarders) | 26 |
| check | 13 |
| identity conflict (two selves `??0CIndexBuffer`) | 2 |
| wrong binder by RTTI (0x0052C7E0, NF281 D4) | 1 |
| alias | 1 |

## Tools (tools/)
| Tool | Purpose |
|---|---|
| ns498.py | the tracker, with no git and an overlay root |
| fam_base.py | shared loaders and the stream rules |
| families.py | item 1 |
| screen_be.py | the B / E / A2 screens |
| t1hist.py | item 3 (DROP_STALE=1 gives the what-if) |
| triage_unv.py, anniv_vt.py | item 4 |
| t3audit.py | item 6 |
| e1datum.py | item 7 |
| multi498.py | item 8 |
| rtti498.py, rtti_full498.py | item 2 |
| noleaf.py, mkleaf.py, newpayload.py, overlay.py, objeq.py, trkcmp498.py, pre.sh | item 5 |
