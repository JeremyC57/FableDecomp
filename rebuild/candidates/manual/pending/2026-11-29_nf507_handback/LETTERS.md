# NF507 item 1: the Q -> U caller wave (F506-1, F505-4) and V5

## Tool change (no hand edits)
- **access507.py** = access505 + `--qual-virtual`: in `--pairs` (caller edits), a Q -> U edit of the base member in the caller's local
  model is allowed only when EVERY use of the member in the caller is a call qualified by that base class (qualcall507.screen):
  VC7.1 compiles `Base::meth()` as a direct call whether or not `meth` is virtual. A bare call, `this->meth()`, `p->meth()` or `.meth()`
  is a refusal (it would dispatch). Declarations at class-body level and out-of-line definitions are not calls. Also: make_room_for_vptr
  no longer leaves a double indent when it drops a `void* __vftable` stand-in after an access label (cosmetic, no byte effect).
- **qualcall507.py** (the screen) with a planted control (`--selftest`): each caller passes as is, and its qualified call planted bare,
  as `this->`, and as `((Base*)this)->` is refused (evidence/QUALCALL_SELFTEST.txt: 7 callers, 21 plants, 21 refused).
- **lgen507.py** = lgen505 + the access507 runs (`--pairs ... --virtual --virt-inherit --multi-scope --qual-virtual`) + the double rename:
  a caller whose OWN self is the same member of a derived class, non-virtual at HEAD (read from its current full Leaf, else
  self_symbols.tsv), becomes an override of the now-virtual base member, so its Leaf takes the PDB spelling (both PDB sets required) and it
  gets its own renames / selfren line in the same unit (0x00852FD0). `RESEARCH_WAIVE=<addrs>` lifts a research hold whose route is this
  unit, named per run (HOLDS.tsv 0x00852160: "read whether 0x00852FD0's call is qualified; then a two-row unit (F505-4)").
- **cen507.py**: resumable class-scoped census (R506-3 sets from tpcensus506), sources only, cache keyed on the source AND the text of
  every rebuild/include header it reaches (the NF481 key ignored headers); **refs507.py** turns it into a ref_scan-form REFS.tsv.

## Q1: two units, 4 rows, all gates PASS (batches/Q1)
| Unit | Rows | Edit |
|---|---|---|
| 0x00556200 CScrollableList::OnActivate | self 0x00556200, caller 0x005570F0 (a landed V3 self) | self `virtual` (Q -> U, vptr from the polymorphic CComponent base, --virt-inherit); caller's local CScrollableList declares it `virtual`; its one use is `CScrollableList::OnActivate();` (the tail jump stays direct) |
| 0x00852160 CScriptModuleFOVZoom::Update | self 0x00852160, caller 0x00852FD0 (double rename) | self `virtual`; caller's local CScriptModuleFOVZoom declares Update `virtual` (the `void* __vftable` stand-in at +0 gives way to the real vptr, R488-2 / R490-2); its own Update then overrides it, so 0x00852FD0's self moves `?Update@CScriptModuleFOVZoomStayRelative@NCameraModes@@QAEXXZ -> ...UAEXXZ` (both PDB sets; 0x00852E10's object already binds the UAE spelling, UND) |
- Gates (evidence/): vland HEAD = new RELOCATION_MATCH PASS (4/4); r449d strict HEADER_POLICY both sides (RHP6-1 debt by class: the
  rows' local models); objgate ALL_EQ under the renames (`.drectve` equal); clang layout SAME for 0x00556200 / 0x00852160; 0x00852FD0 DIFF
  only by the +0 stand-in: HEAD `void* __vftable` at 0 v new vfptr at 0, every named field and the base subobject at its HEAD offset, sizeof
  160 = 160 (layout_00852fd0.txt; the stand-in is referenced nowhere in the row: R488-2 / R490-2); name_gate NO_WORSE 4/4; pk_all 0 NEQ on
  every row (all strict-debt: R502-2 run on every new object); batch /FORCE link 0 -> 0 duplicates, new names defined 3/3; callee
  differential + absolute PASS 4/4 and `??_7` / `??_G` definers PASS with the planted control flagging (rgate507: rgate504 compared a
  unit self's new spelling against the tracker's HEAD self and failed the two callers; rgate507 takes the batch's selfren new self for a
  target respelled in the batch).
- Census (R506-3 class-scoped, evidence/REFS_classscoped.tsv): the 79 rows naming CScrollableList, CRedefinerList, CScriptModuleFOVZoom or
  CScriptModuleFOVZoomStayRelative plus the includer closure, compiled (cen507, 0 not compiled): every old spelling only in the unit rows;
  new spellings: no definer outside the unit, one binder (0x00852E10 UND of the StayRelative UAE spelling: the vftable store of its ctor).
  The stock ref_scan census read the FOVZoom Update symbols TOO_MANY (1,220 header-waived sources): kept as work/rs_Q1/REFS_refscan.tsv,
  replaced by the class-scoped census (refsx507) for censusv505 / newname507.
- Table: two `replace` lines (the old spelling's witness is the caller in each unit). The finish wrote the first one twice (the self loop
  and the binder loop both emit a caller that is a witness in the unit): gen507 skips the second; lint FAILs only on "00852fd0 self unit
  is 00852160" (a two-self unit, RULINGS R507-1).
- SELF_SYMBOLS: 0x005570F0's line is written with its landed V3 self (UAE); self_symbols.tsv at HEAD still has the pre-V3 QAE line, and so
  do other V3 / V4 rows (0x00728470, 0x007D0850, 0x007D8AB0 checked): FOLLOWUPS F507-3.
- Tests: standalone flat copies (RHP11-3), unchanged.

# NF507 item 2: destructor letters (F506-5), pilot of 3 classes (batches/DT_hold, HELD: stop rule)
- Measured first (HEAD objects / table / RTTI): of the 19, 0x00C4F220 CBankFile and 0x00C3CB30 CTCFishingSpot model a class whose
  `??_7` the table already binds at ANOTHER vftable with another `??1` / `??_G` row (0x009CE180 ??1CBankFile UAE, vftables 0x0129B54C v
  0x012B87F4; ??_7CTCFishingSpot 0x0126D51C v the row's 0x012B5870): identity research, not a letter. 0x00A24930 C3DMeshInfo has a
  caller 0x00A26D40 whose inline C3DMeshInfo constructors make it a `??_7` emitter too (a two-emitter unit). 0x00AF5900 CParticleSystem's
  base is a stand-in `CBase` with an out-of-line non-virtual destructor (the base slot needs its own respell). Pilot: the three
  one-row classes whose dtor row already defines `??_7X` at HEAD and whose RTTI slot 0 is the `??_G`: 0x00A24F30 CPhysicsMeshInfo
  (slot 0 = 0x00A2B740), 0x00A752F0 CContainmentVolume (0x00A758E0), 0x009D5EE0 CLoadingMemoryFailureHandler (0x009D8140).
- Edit (hand, pilot): the slot-0 stand-in `virtual void v00();` of the class AND of its inline-dtor base becomes `virtual ~X();` /
  `virtual ~Base() { }` (no slot added: the stand-in was slot 0), Leaf -> `??1X@@UAE@XZ` (both PDB sets for all three).
- Results: vland HEAD = new RELOCATION_MATCH PASS 3/3; strict HEADER_POLICY both sides; name_gate NO_WORSE 3/3; callee differential /
  absolute PASS 3/3; pk 0 NEQ. **objgate NOT_EQ 3/3 and rgate definers FAIL 3/3, by construction of the shape:**
  - D-a: the base's inline destructor COMDAT is renamed with its letter (`??1CMeshDataBankEntry@@QAE@XZ -> UAE`, `??1CMovableResource`,
    `??1CFailedAllocationHandler`: FableWin names), a second self-like rename the rename set does not list;
  - D-b: the row's `??_7X` and `??_7Base` copies change slot 0's relocation from the stand-in `?v00@X` to `??_GX` (retail slot 0 IS
    `??_GX`, RTTI), so the tables move toward retail but are not ALL_EQ;
  - D-c: the row gains `??_GX` and `??_GBase` pick-any COMDATs (the `??_G` definer sets grow): pk EQ at the RTTI slot-0 address for
    ??_GCPhysicsMeshInfo (0x00A2B740), ??_GCMeshDataBankEntry (0x00A23910) and ??_GCFailedAllocationHandler (0x009D5140); EQ_AMBIG for
    ??_GCMovableResource (three byte-identical bodies, none the RTTI 0x009D5110); NOADDR for ??_GCContainmentVolume and
    ??_GCLoadingMemoryFailureHandler (the table binds no `??_G` spelling there: 0x00A758E0's self is the stand-in
    ?ScalarDeletingDestructor@CContainmentVolume@@QAEPAXI@Z, 0x009D8140 has no self_symbols line);
  - the clang layout tool cannot dump a destructor self (layout505 parses `??1` as a member name: NO_DUMP); no field can move (slot 0
    replaced in place, no member edited).
- **Stop rule: 0 of 3 land under the present gates (< 60%).** Sub-shapes and routes: RULINGS R507-2 (D-a + D-b + D-c with every `??_G`
  copy EQ at its RTTI slot-0 address: CPhysicsMeshInfo would then land), F507-4 (D-c NOADDR: respell the `??_G` row's stand-in self in
  the same unit, 0x00A758E0 -> ??_GCContainmentVolume@@UAEPAXI@Z, both PDB sets; add the 0x009D8140 binding as an R495-2 hand line),
  F507-5 (EQ_AMBIG: ??_GCMovableResource needs its slot-0 address 0x009D5110 graded), identity (CBankFile, CTCFishingSpot),
  two-emitter (C3DMeshInfo), base-slot (CParticleSystem). The rest of the 19 were not edited.
- Census read after the chain (work/rs_DT/REFS.tsv, ref_scan): the OLD ??1CPhysicsMeshInfo@@QAE@XZ is named by 9 objects outside the
  row (0x0062DA90, 0x0078AF00, 0x007ED830, 0x0084AAE0, 0x0084B270, 0x0084B2B0, 0x0084B3E0, 0x008ABAA0, 0x0092E3E0: missed callers, so the
  CPhysicsMeshInfo unit is at least 10 rows), and the NEW UAE spellings are named by 0x00A2AE80, 0x00A752D0 and 0x009D8140 (DEF / UND not
  read). R487-1 already sends a flip that emits `??_7` / `??_G` to T3; R507-2 asks whether to extend it. Nothing here is landable.
