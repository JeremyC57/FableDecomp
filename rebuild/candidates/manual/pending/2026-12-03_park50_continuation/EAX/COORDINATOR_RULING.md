# Coordinator rulings (2026-12-03): park50 EAX

- **R-P50EAX-1.** First check the PDB name sets (egor / fablewin / egod carved) for 0x00C51A20. If `?ProcessChanges@CCodaEAX@@...` is the
  PDB-proven name there (it is already landed at 0x00C52840's binding and queued in land1120nf165), the catalog label
  `CEAXManager::QueueCommit` is simply wrong: add `00c51a20 CCodaEAX ProcessChanges` to UNITS/EAX4/relabel.tsv (land_all applies it
  before the tracker) and re-grade; no ruling needed and the RELOC_IDENTITY / name_gate FAIL disappear. Only if no PDB set backs either
  spelling: yes, land with DEBT F-P50EAX-1 (split 3 -> 3, no new split).
- **R-P50EAX-2.** Yes when the 0x00C51F00 harness follows the EXTRA_RULES anonymous-namespace explicit-instantiation scaffolding
  (2026-11-20 advisor decision; precedents 0x00A1A170 CIsEqualReference and the landed TFM 0x0098E770 CRemoveObjectFromPendingMapReference):
  anonymous namespace, `// Fidelity: scaffolding, not retail` line, never called, NOADDR n/n copies only, plus a LOCAL_OK.tsv line. Prefer
  it over the Option S thin row.
