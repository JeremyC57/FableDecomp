# BEH67 run uLR (land_scripted, PRIORITY beh67): 0x0091E4B0 ported onto the real GetAllThings<IsRegionNode> call + the ExitPoint C3DVector; 0x0091E660 respelt as its thin instance row
One run: 0x0091E660 is the template instance 0x0091E4B0's TU emits (the filter is TU-local), included with no code of its own.
| row | old self | new self | sets | form |
|---|---|---|---|---|
| 0x0091E4B0 | ?Update@CAIStateGroup_MinionLeaveRegion@@MAEXXZ | unchanged | Ego_r 0x00941DE0 + FableWin 0x02C149D0 | port: real template call, anonymous-namespace filter, std::vector, C3DVector ExitPoint |
| 0x0091E660 | ??$GetAllThings@VCThing@@U?$CResultVector@PAVCThing@@@@UCThingFilter_HasEitherTC@@@CThingSearchToolsMethods@@... (made-up class / vector / filter) | ??$GetAllThings@$$CBVCThing@@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@VCThingFilter_IsRegionNode@?A0x70b12cb6@@@CThingSearchTools@@QBEXABVCThingFilter_IsRegionNode@?A0x70b12cb6@@AAV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z | Ego_r 0x00941F10 + FableWin 0x02C14DA0 | thin row on 0x0091E4B0 (Option S; FableWin ai_state_group_minion_leave_region.obj holds both) |
- 0x0091E4B0: `std::vector<const CThing*> nodes; GetWorld().GetThingSearchTools().GetAllThings<const CThing>(CThingFilter_IsRegionNode(false), nodes);` through
  engine/CThingSearchTools.h ALLTHINGSBODY + _EGOD (+ CTHING_STATTYPEFLAGS, SCANINCLUSION_ISALIVE, FABLE_RETAIL_CWORLD for the accessor). The filter is declared in an
  anonymous namespace exactly as FableWin's type record 0x5FC76 has it (public ctor(bool) and operator()(const CThing&) const, private bool Exit at +0); its body
  (Exit ? HasTC(TCI_REGION_EXIT) : HasTC(TCI_REGION_ENTRANCE), written with explicit `return true`) is the shape retail's instance takes. The ExitPoint debt (BEH65 uMR,
  R59-1 form) is paid by the header opt-in below. The row-local ThingVector / CThingSearchToolsMethods / GetNodes / ExitPosition views are gone.
- Probe before the port (scratch TU, three header bodies): default 147 B / 54 diffs, TYPEMASK 151 B, EGOD 151 B with only the filter differing; EGOD + the
  explicit-return filter = 147 B, 0 diffs. Then the full port: Update 273 / 273 and the instance 147 / 147, 0 byte diffs (relocations masked) before vland.
## Header change (overlay HEADERS/engine/CAIStateGroup_MinionLeaveRegion.h; add-only opt-in, no rename, no virtual-ness change)
- FABLE_RETAIL_CAISTATEGROUP_MINIONLEAVEREGION_EXITPOINT inside the VIRTUAL_MODEL branch: `C3DVector ExitPoint;` at +0x14 (Ego_r struct_layouts_egor.tsv member
  ExitPoint, C3DVector) in place of the three floats; offset assert on ExitPoint; size assert unchanged; default path unchanged (5 landed includers do not define it).
## Gates
- vland --recheck-landed, strict headers + strict leaf, with HEADERS overlay, on a symlink shadow carrying the ported owner: 0x0091E4B0 RELOCATION_MATCH + PASS,
  0x0091E660 RELOCATION_MATCH + PASS (HEAD tests unchanged; logs/vland_s1.log).
- pk_all against main HEAD: both objects EQ 9 / NEQ 0 (the vector<const CThing*> COMDATs, PeekClassList, the _M_insert_overflow copy).
- vtgate2: 2 / 2 GATE2 OK. XCHECK: the instance relocation resolves to the run's own self; _free is landed.
- s_unit_check --objdir: the tool FAILs unit 0x0091E4B0 + 0x0091E660 with `leaf not defined in the unit object` only because it compares the leaf's PDB hash
  ?A0x70b12cb6 exactly; with the hash stripped (EXTRA_RULES l.451) the leaf is DEF in the unit object (logs/s_unit_check.txt). RULINGS_NEEDED RN67-5.
- Link census (logs/LINK_census.txt; 56 landed sources naming the class, the filter, GetAllRegionNodes or vector<const CThing*>, + the 2 rows, VC7.1 link): HEAD 5
  LNK2005; post adds exactly one, the Option S pair ?Update@CAIStateGroup_MinionLeaveRegion (thin 0x0091E660 against its owner). New externals of 0x0091E4B0 are bound
  (_abort, _malloc, _memmove, _puts from the vector / bitset inline COMDATs).
- land_check pre (no-claim): PASS with T3PORT="0091e4b0:nf322 0091e4b0:nF325" (the two T3 body-port lines for 0x0091E4B0, KEEP_ALIAS Adapter: this run removes the
  last row-local alias views; HEAD's text has no Adapter class since BEH65 uMR). Without T3PORT it stops at holds on those two lines.
- wsweep 0 missing; witness sim 1 / 1 reproduced; trksim multi-target 21 -> 21 (vector<const CThing*>::_M_insert_overflow is already bound to 0x0049C370).
- Tracker: 0x0091E660 split_unknown -> agree_pdb (0x0091E4B0 stays). Drift: both row sources, both tests and every header used equal main HEAD.
## Table lines (reloc_bindings)
- delete `?GetAllRegionNodes@CThingSearchToolsMethods@@QAEXABUCThingFilter_IsRegionNode@@PAUThingVector@@@Z` 0091e660 witness 0091e4b0 (the made-up stand-in).
  No add: 0x0091E4B0 calls the instance its own TU defines (0x0091E660's self). self_symbols respell: 0x0091E660 (SELF_SYMBOLS.tsv carries the PDB-hash leaf; the
  landing's object will carry its own ?A0x hash, matched by prefix as 0x0087DB50).
