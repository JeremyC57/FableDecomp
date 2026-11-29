# NF488 lessons (2026-11-29)
- Check a census table's row count against its own file before ranking: ROW_BLOCKERS.tsv mixed 18 class-rank lines into the row list, so
  "177 rows / 66 generator" was really 159 / 48.
- The R484-1 layout condition separates (c) rows cleanly: a model that already holds a vfptr (own or through a base model with `_vptr` /
  `virtual`) stays SAME; an empty model or a stand-in base without one moves. Dump the self's record HEAD v new before any VC7.1 work.
- bcheck484's declaration regex let `public:` into the insertion point (`virtual public: bool ...`): anchor the insertion after an access
  label (bcheck488).
- clang's layout dump prints `class X (empty)` for empty records; a `$`-anchored header match misses it (NO_DUMP).
- linkgate438 watches only renames.tsv names: for pure self flips that set is empty and the gate is vacuous. Watch the selfren.tsv pair
  (new self DEFINED, old self not) - linkgate488.
- "Redefinition of the base class" in a B-nobase row is usually the row's own bodiless callee declaration of the base (kept for qualified
  base calls). Dropping it for the header is plain route B; the derived class must never be dropped.
- A stand-in member in the row's BASE model can be the DERIVED class's PDB member (the base header ends before it): a same-offset header
  respell does not exist for it. Check the PDB layout of both classes before calling a member a stand-in of the base.
- blocks.json can hold a define-set key with an EMPTY block (no landed includer text): port486 crashes with "list index out of range".
- access_fix's --only filters the generation loop, not the wide stage: record per-row wide reasons (access_fix488 WIDE_WHY.tsv) to triage
  a subset.
