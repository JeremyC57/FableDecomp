# Coordinator rulings (2026-12-02): SPELL 0x005458A0

## R-WM4SPELL-1: yes, land the NEQ copy as debt

The EXTRA_RULES "2026-11-24 advisor decision" governs this row: it is a new row whose leaf calls a NEQ copy identical to one already landed.

RN-W2B-1 and R502-2 hold leaf-referenced NEQ copies for respells of landed rows (0x007E9410, 0x00788555). They do not withdraw the 2026-11-24 decision for new rows; its first use was a new row too (0x00ED8680).

The row therefore lands with the ~_List_base<CComponent*> copy as debt, provided all four conditions are re-shown on the FINAL object, i.e. after the R-WM4SPELL-2 changes below:
1. The copy equals 0x00545B10's HEAD copy at object level: bytes, relocation symbols and COMDAT selection.
2. The probe record is committed in the hand-back.
3. Every other leaf-called copy is EQ under pickany_vs_retail and pk_all.
4. The row carries a `// Pick-any:` line, and F-WM4SPELL-1's T3 line lists the row as an emitter.

## R-WM4SPELL-2: how each device lands

- **(b) Take the g25 header form.** Add an add-only opt-in, FABLE_RETAIL_CDELETION_SIZE_BODIES, to engine/NUISystem_CDeletion.h, delivered as UNITS/SPELL:
  - HEADERS_SPELL.diff against the current repo header;
  - includer closure shown equal (equiv_check, plus a stratified objeq sample);
  - the row defines the opt-in and keeps no CDeletion member bodies in its own text.

  A row never defines a header class's members in row text (header usage rule).
- **(a) Try dropping it first.** Once (b) is in the header there should be no row-end size mode, so try the row without its local ~_List_base explicit specialization. Drop it if the leaf still matches.
  - If it is still needed, move it to an add-only per-type opt-in in stlport/fable_containers.h, in the nf349 GETDEF_<T>_SIZE_BODY style, rather than keeping it row-local.
  - Show the probe either way.
- **(c) Accepted.** The inline_depth(0) region around the first SetDeletion may stay, with its `// Inline-budget:` line (landed precedent; see also R-WFM4-6).

## Then

Re-run every gate at the current HEAD (vland non-strict and strict, the real test, name_gate, purity, pk_all and pickany_vs_retail, definer link, tracker dry run, T3) and return verdict ready.
