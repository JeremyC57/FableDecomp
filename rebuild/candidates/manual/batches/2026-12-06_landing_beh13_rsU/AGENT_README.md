# runs/rsU -- the Thing.cpp unit (agent BEH13): owner 0x004C7380 + 0x004CA1D0 port; 0x004CD4D0 CThing::Alloc lands right after through batches/b1
Order: headers HEADERS/engine/CThing.h (add-only) -> this run -> batches/b1 (0x004CD4D0, a NEW thin row that includes this run's owner source).
- 0x004C7380 CThing::operator new (owner): self unchanged; the TU now also defines CThing::Create (moved here from 0x004CA1D0) and emits the
  in-class CThing::Alloc (FABLE_RETAIL_CTHING_ALLOC_INCLASS + an nf88 anonymous-namespace address helper marked scaffolding). FableWin.pdb: Alloc
  is marked inline, operator new is not, both in Mod 0373 debug\thing.obj; retail 0x004CA1D0 / 0x004CD4D0 both expand operator new inline.
- 0x004CA1D0 CThing::Create: PORT (R522-7) of its row-local `class CThing { ... _body[0x98] }` onto engine/CThing.h: Option S thin row of the
  owner (the header declares operator new out of line, so only operator new's TU can expand it). Leaf bytes unchanged.
- engine/CThing.h opt-ins (add-only; new macros unused elsewhere): _ALLOC_INCLASS (in-class Alloc body / the old declaration in #else),
  _CLASSTYPE_CTOR (protected CThing(unsigned long) 0x004C9030, ??0CThing@@IAE@K@Z, Ego_r + FableWin), _CREATE (public static Create, Ego_r + FableWin).
  hdrcheck2: CHANGED default=same, all 82 pre-existing macros =same. Preprocess compare over 5,005 transitive includers: PP_CTHING_INCLUDERS.txt.
- Gates: vland --recheck-landed strict headers + strict leaf: both RELOCATION_MATCH PASS (HEAD 0x004CA1D0 graded HEADER_POLICY strict, ruling
  beh11_rsP 4), b1 RELOCATION_MATCH PASS; pk_all 0 NEQ (PK_new.tsv; the gained Alloc / Create / ??2 copies are EQ at 0x004CD4D0 / 0x004CA1D0 /
  0x004C7380). No ??_7 emitted (vtgate2 n/a). Link with LINK= cleared: owner object + HEAD InitThingTypes 0x00522A20 object resolves ?Alloc@CThing
  through the owner's COMDAT, no LNK2005. UNITS.tsv (address, unit, kind): 0x004CA1D0 is an Option S member (kind S) of unit 0x004C7380; 0x004CD4D0 is the unit's third member but lands
  as a NEW row through batches/b1 (not in rows.txt, so not in UNITS.tsv). land_scripted copies every rows/ file before grading, so the thin row
  resolves to this run's owner. PPCHECK: CThing(unsigned long) declared once, Alloc once in the owner TU. No landed row includes 0x004C7380 /
  0x004CA1D0 at HEAD (grep).
- Grading needs FABLE_ROOT = a shadow of the worktree with rows/ in place (the thin rows include the owner by path): tools/mkshadow.py.
- land_check pre: PASS through every stage except the claim test (run with tools/land_check_noclaim.py; the real run stops at the claim).
- Tracker: no move (EXPECTED_MOVES.tsv header only; trksim: no move for these rows). TABLE: none.
