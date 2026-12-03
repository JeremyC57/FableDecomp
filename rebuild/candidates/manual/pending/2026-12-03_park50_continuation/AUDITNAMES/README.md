# UNITS/AUDITNAMES (P50AUDIT, park50 audit fix, 2026-12-03): records-only fixes for 0x00A1CC30, 0x00A1D6E0, 0x00A53C50

No source changes: rows/ = orig/ = the HEAD sources (head/payload.json is a fresh recheck.py payload at the current HEAD). The run
exists to carry the record lines; re-landing the identical sources is a no-op recheck. If you prefer, apply the two record files by
hand and skip land_all for this run.

**Apply by hand: DESCRIPTIVE.tsv.** All four lines are DATA addresses, not rows of this run, so `apply_records.py` (which only applies
lines whose address is in the batch's rows.txt) would skip them. For 0139713c / 013d27b0 / 013d27b4 REPLACE the existing
descriptive_names.tsv line of that address (today the `style` lines with the global spellings `?...@@3JA`); for 013d27e0 ADD the line.

1. **0x00A1CC30** (audit: tracker agree_descriptive -> agree_unverified). The row (and its includer 0x00A1D290) define the three
   navigator counters in `namespace {}` as both original lib_navigator_a_star objects do, so the objects emit
   `?...@?A0x31673351@@3JA` (this lane's TU hash). The registered descriptive lines still name the old global spellings, so the
   tracker reads them agree_unverified. Ego_d PUB32 has all three with the hash `?A0x79f76f80` (ghidra_out/egod_carved_names.tsv):
   the replacement lines name those PDB spellings; naming_status.anonymous_aliases merges the per-TU hash into them (as for
   0x008E2A90's `?A0xcee9a82c` functors). Old-spelling census: no landed object emits the global `?...@@3JA` spellings (the only
   definer is 0x00A1CC30's namespace block; reloc_bindings has only the ?A0x31673351 lines).
2. **0x00A1D6E0**: registers the function-local static `?output_world@?1??CalculateNavigableWidthOfLine@...@4_NA` (013D27E0) with its
   basis (Codex's S_LDATA32 report from the release and debug PDB module streams; not in the three name sets, not re-readable here:
   a one-source lead per R-WFM4-3, registered as the 0x0125D03C `_ROLL_MAGNITUDE_CUTOFF` precedent; no other spelling ever landed).
3. **0x00A53C50**: its anonymous-namespace class-template emission harness `CKeyframeMethodReference` follows the EXTRA_RULES
   2026-11-20 explicit-instantiation scaffolding exactly (checked: private member `ABE` that a derived-class helper cannot name;
   `namespace {}`; `// Fidelity: scaffolding, not retail`; never called; the helper symbol is in the per-TU namespace
   `?A0xd90075ae` (evidence/harness_symbol_00a53c50.txt); pk: the helper is NOADDR leafref n / reach n; no header access widened, no
   friend). What it lacked is the LOCAL_OK line: LOCAL_OK.tsv here. It is the same form as the landed TFM 0x0098E770
   (CRemoveObjectFromPendingMapReference) and R-P50EAX-2. Booked as debt (DEBT.tsv, F: a header-side emission opt-in if one is ever
   wanted), not a hold.

Tracker (my base at the current HEAD, expectations written first): 0139713c, 013d27b0, 013d27b4, 013d27e0 agree_unverified ->
agree_descriptive; nothing else moves; 0 new or wider splits. (My first dry run removed the new lines with the old ones: the stock
trk_sandbox25 applies descriptive_remove after the adds; my copy applies it first, as apply_records' REPLACE does.)
