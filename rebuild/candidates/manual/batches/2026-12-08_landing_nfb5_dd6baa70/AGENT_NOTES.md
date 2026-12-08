# Agent NFB5 (2026-12-08): B's acctB_b12b7 name lines + 0x0129A168 + 0x00C0B570 (FABLE_ROOT wt_BEH69 at 2c631f2517, read-only)

## Count: 4 hand-backs = 15 rows respelt (dd6baa70 1, drift 1, crc 10, ramp 3) + 2 rows regraded unchanged (ramp), 0 held

| run | rows | B row served | table lines | moves |
|---|---|---|---|---|
| dd6baa70 | 006baa70 (self `?OnDie@@YIXPAVCTCMapwho@@@Z` -> `?DeleteData@?$CCountedPointer@VCFaction@@@@SIXPAX@Z`, Ego_r + FableWin; relabel) | 0x006B97E0's RELOC_NAME on 0x006BAA70 (landed by B since, b12b7, with that one warning) | none | 006baa70 standin -> agree_pdb; 00668ed0 standin -> agree_unverified (F-NFB5-1) |
| crc | 00409fd0 006b9610 0078ecd0 007a7d20 008ddad0 008e18d0 009ad410 009cec60 00af4900 00b21a50 (their 0x0129A168 reference ?g_CRCTable@@3PAKA -> ?CRC32TAB@@3QBKB, all three PDBs) | none directly; B's 0x006B97E0 is the last g_CRCTable user (R-NFB5-1) | 1 rewitness (g_CRCTable 00409fd0 -> 006b97e0) | none (0x0129A168 -> agree_pdb once the g_CRCTable line goes) |
| ramp | 00c0b380 00c38600 00c3a950 respelt (their 0x00C0B570 call -> ?SetTarget@CRampedParam@@QAEXMMM@Z via libpk/CFader.h); 00c0b880 00c25ff0 already right (regraded) | 0x00C0B570 (descriptive line handed back) | 5 deletes (target 00c0b570) | 00c0b570 split_unknown -> agree_descriptive (with the descriptive line) |
| drift | 007720d0 (self `?MoveTowards@@YGMMMM@Z` -> `?Drift@@YIMMMM@Z`, FableWin + Ego_r; relabel) | 0x00775350 (B's open draft can declare Drift extern; no binder landed) | none | 007720d0 agree_unverified -> agree_pdb |

## Landing order
1. dd6baa70 (B-blocking; independent of the rest: no shared file, header or table line).
2. drift (independent).
3. crc (independent of 1-2; carries HEADERS/engine/CCRC.h, add-only).
4. ramp (independent; no header change).

## reloc_bindings lines deleted or respelt (for account B)
- dd6baa70: none.
- drift: none.
- crc: none deleted or respelt; rewitness `?g_CRCTable@@3PAKA 0129a168` 00409fd0 -> 006b97e0 (B's row, the last user).
- ramp: 5 deleted, all target 00c0b570: ?Set@CSlot_00c0b380@@QAEXPAXJ0@Z, @Sub_Construct@20, ?Select@CGuiTree_00c38600@@QAEXPAX00@Z,
  ?SetTarget@CInterpolatedFloat_00c3a950@@QAEXMMM@Z, ?SetTarget@CRampedParam@@QAEXPAXJ0@Z. Kept ?SetTarget@CRampedParam@@QAEXMMM@Z 00c0b570 00c0b880.

## Header opt-ins
- crc: engine/CCRC.h, the existing FABLE_RETAIL_CRC32TAB_PASS29 now also covers the CCRC_PASS22_BODY / CCRC_BANK_STATEMENTS_PASS27 /
  CCRC_CALC_BODY arms (#ifdef around each table line; no new macro). hdrcheck2 default + all 6 macros same; ppid 23 / 23 includers same.
- drift: none.
- dd6baa70: none (shared engine/CFaction.h + engine/CCountedPointer.h default paths).
- ramp: none changed; the existing libpk/CFader.h FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29 is now defined in 00c0b380 / 00c38600 / 00c3a950.

## Learned
- FABLE_HDR_OVERLAY does not reach a header that another repo header includes with a quoted path (MSVC, like clang, searches the
  including file's directory first): CCRC.h through fable_string.h kept the worktree copy in 3 of 10 crc rows. Grade a header change in a
  sandbox root with the header replaced at rebuild/include (tools/after.sh), and check the objects' symbols, not only the verdicts.
- Gate tools are NFB3's kit (paths moved to agentNFB5 / wt_BEH69; every .sh exports PYTHONDONTWRITEBYTECODE=1 so nothing lands in the
  shared worktree). New: tools/purity.sh (crawl/purity.py on orig/ v rows/), tools/after.sh (vland in a symlink sandbox carrying the run's
  self / table / relabel changes).
- The made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` is the self of 6 more rows (NAME_FIXES.tsv): three are PDB-named CCountedPointer<T>::DeleteData
  candidates (0x007A4120, 0x007F3F00, 0x009A73B0).
- Optional item 5 (H-NFB3-2, H-NFB3-1 / D-NFB3-2, name candidates 0x007719C0 / 0x0056D0C0 / 0x00771510): not attempted.
