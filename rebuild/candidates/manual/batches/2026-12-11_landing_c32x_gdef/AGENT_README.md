# C32X run gdef: owner port of 0x005EA000 CTCTavernGame::GetDef (a one-row header port found by OWN:005ed4a0)

The landed row defined `CTCTavernGame::GetDef` strongly out of line under FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE (COMDAT selection 1).
Eight landed includers emit the header's inline GetDef as selection 2: 0x005EA310, 0x005EA650, 0x005EB590, 0x005EB9E0, 0x005EC0F0,
0x005EC270, 0x005EC990 and 0x005ECA50. All of these copies are 11 bytes and identical. The result is a pre-existing LNK2005 in the
full-definer link.

The row now:
- drops the out-of-line opt-in;
- takes the address of the header's inline GetDef in an anonymous-namespace helper (`// Fidelity: scaffolding, not retail`, the form of
  0x008C7A70), so the object emits the one pick-any COMDAT.

The other symbols the object emits (CDefPointer<const CThingBaseDef> operator* / Get, CThing::PeekBaseDef) are the same as at HEAD.

## Gates
- RELOCATION_MATCH strict and plain, head and new. Landed test unchanged, PASS. Purity genuine. PDB sets: egor, fablewin.
- pk: 4 NOADDR, as at head. Gained-copy check: 0 holds (evidence/GAINED.txt).
- **Link (evidence/LINK_gdown.txt):**
  - Every GetDef copy is selection 2 with sha1 732b0506a723.
  - deflink over the 19 tavern objects: 0 duplicates.
  - Without this run there is 1 duplicate (GetDef).
  - No other source defines CTCTavernGame::GetDef; the 49 files with GETDEF_OUTOFLINE only reference it.
- Leaf, self, manifest and tracker: unchanged. Table, catalog, descriptive and debt files: header only.
- **Pre-existing and untouched:**
  - The gates' own_split cell shows `?GetTavernGameDef@CTCTavernGameCardBase@@QAEXPAUCDefPointer@@@Z`. That is the made-up table
    binding of 0x005EA000 from the landed caller 0x007D5AD0 (reloc_bindings).
  - It is the open T3_PORT_QUEUE line nf303 0x005EA000 (WRONGCLASS census). This run does not change it; it needs the caller respelt.

## Landing order
Independent of o7 (0x007D00F0 does not emit GetDef). It can land with gdown or on its own.
