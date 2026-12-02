- **wfn4 N2 + wfm4 landings (2026-12-02; coordinator):** rulings RN-WN4B-2 yes (TU `#pragma auto_inline(off)` round an SDK out-of-line
  destructor, matching the vendor object's build), RN-WN4B-3 yes (style datum name over an address placeholder, registered), RN-WN4B-5
  keep the object's `??_E` spelling, RN-WN4B-6 non-PDB slot adds are dropped to debt (the NF570/571 lesson), R-WFM4-5 (a new owner beside
  a sibling's pre-existing R3 visibility copy lands with the pair as R3 debt after a failed Option S probe; 0x00700AE0 v 0x00701750).
  Landings: `batches/2026-12-02_landing_wfn4_n2/`, `batches/2026-12-02_landing_wfm4_*`.
- **wfr3 C02 / C03 landing (2026-12-02; coordinator):** 12 binder rows, 18 moves (agree_pdb 32,879). Landing:
  `batches/2026-12-01_landing_wfr3_c03/README.md`.
  - **C03-1: yes.** A header under `rebuild/include/engine/_quarantine/` does not serve a class (generated, unreconciled): a rename
    inside the row-local declaration of such a class is R522-7. A class with a real engine header still goes to port_onto_header.
  - **C03-2: yes.** A row's own stand-in class renamed to its PDB class (name and access only, no member / vfptr / layout change)
    may ride with the callee rename. Made-up inline helpers that move onto the PDB class are NOADDR pick-any debt.
  - **R-WFM4-1..4** (wfm4 round, `pending/2026-12-01_wfm4_handback/BRIEF.md`): new-row tests run the row on the real classes
    (closes R-WFM2P1-3); the PDB spelling decides a callee's return type (closes R-WFM2P1-2); an unre-derivable PDB local-data
    name is a one-source lead; a pre-existing split a new row does not open is debt.
- **wfr1 round (2026-12-01; coordinator via the advisor): header round wfh4 (10 items) and naming round wfn3 (2 pools), porter ->
  adversarial verifier.** 46 rows land (26 in 8 header units, 20 in naming batches N1 / N2; agree_pdb 32,809 -> 32,831).
  Landing: `batches/2026-12-01_landing_wfh4_defs/README.md`, `batches/2026-12-01_landing_wfn3_n1/README.md`.
  - **RN-N2-1: yes.** Tabling `??_7CCodaListener@@6B@` at 0x012B5A80 lands although the datum moves standin -> split_unknown (1 -> 2
    spellings): the same trade as RN-B1P2-1 under R495-2, with the descriptive line registered first. F-N2-3 closes the split.
  - **RN-N2-2: land as handed.** `??1CCodaObject@@UAE@XZ` -> 0x00C4CF40 stays untabled (NF530-7 debt); the descriptive add goes with
    the 0x00C4CF40 respell (F-N2-4).
  - **RN-N2-3: yes.** `virtual` on UpdateDesiredPos in 0x0087B910's row-local NCameraModes::CTrack is digest slot-respell form (i): the
    class has no engine header, layout and leaf are unchanged, DEBT line D-N2-1.
  - **RN-WN3A-1: no.** An interim owner that embeds a moved class by value in a made-up owner (NF565-1, RN-W3-1) does not land;
    0x004E108C / 0x004E2D89 wait for the header unit F-WN3A-2.
  - **RN-WN3A-3: yes.** `delete new X;` in an anonymous-namespace function is accepted as the emission harness of a ctor-owner row
    whose constructor is the implicit one (0x0045264E), with a DEBT line naming the harness. The object must define the `??0` leaf.
  - **C10-R1: yes.** `new (where) X(other);` in a never-called anonymous-namespace function is the RN-WN3A-3 harness for an IMPLICIT copy constructor owner (0x00A85010 ??0CNavigationLayer@CNavQuadTree@@QAE@ABV01@@Z): Any leaf, RAW_EQUAL, one DEBT line, no pragma.
  - **RN-WN3A-4: yes.** A slot pair the unit's own object emits onto itself goes in HAND with a landed witness outside the run, and is
    applied only when the target's respell lands.
  - **RN-WN3A-5: a sampled emitter census is debt when the unit only adds or rewitnesses lines.** A unit that deletes or retires a
    spelling needs the full R522-6 census (N2's 0096aad0 delete was wrong on exactly this: landed 0x008B8BC0 still emits the pair;
    the coordinator turned it into a HAND rewitness).
  - **RN-WH4B-2: yes.** The header is the place for the inline class-delete body (follows RN-B3-4).
  - **RN-WH4A-CV-3: debt.** Pick-any NOADDR implicit constructors pulled in by scaffolding (`leafref n / reach n`) land (R524-1).
  - **Edited tests that do not link the row** (0x00C0C930, 0x00C0C950) land as the verifier graded them; debt under R-WFB1-TEST.
  - **A header hunk that wraps an existing declaration in `#ifndef <new opt-in>`** (engine/CKrakenDef.h) is a body change, allowed
    with every includer shown equal (RHP14-1): equiv_check over the 11-row closure with a planted-token control, plus object-equal
    regrades of 5 by the verifier.
  - **Blocks kept:** F-WB1-THINGMGR (0x0051DF80 keeps a row-local ThingLList and CThingManager although the headers serve: re-port),
    0x00788555 (leaf-referenced NEQ copies, RN-W2B-1), SDM1 / 0x00CD3F40 (RN-WH4B-1 open), 0x00414F30 (RN-WH4A-CV-1 / -2 open).
  - **A unit that respells a declaration under an EXISTING opt-in** (engine/CTCPhysicsBase.h, GetGroundSizeZAt) is allowed when every
    user of the macro is in the unit and the change is claimed as a `header` item (COORDINATION section 3). The header is applied
    between the lander's pre and land stages.
  - **RN-WH4B-TM-1: no.** A binder whose object keeps a leaf-referenced NEQ copy (0x004C97B0, `??0CInterfaceVector` at 0x004CC290) does
    not land as a respell, in the target's unit or alone: the 0x00788555 case (R502-2 / RN-W2B-1). Make the copy EQ first (F-WH4B-TM-1).
  - **RN-WH4A-CV-2: the reach column decides.** 0x00414F30's gained `??_GCConsoleCommandBase` copy reads NEQ at table address 0x00414FC0.
    If pk shows it `reach y` (a constructor normally reaches it through the vftable it stores) the row is held until a header form
    whose `??_G` expands the destructor (F-WH4A-CV-2); only `leafref n / reach n` makes it debt, naming the four HEAD rows.
  - **RN-WH4A-CV-1: yes, on conditions.** A TU-internal scaffolding class that makes the compiler emit a header-inline constructor of an
    abstract class is the RN-WN3A-3 family (precedent: landed 0x00413780): anonymous namespace, never called, a DEBT line, any pragma
    placed after the includes. Moot until CV-2 clears.
  - **RN-WH4B-1: yes.** SDM1's PDB table add may move datum 0x0143E920 standin -> split_fixable (1 -> 2, both counts stated), the
    RN-N2-1 trade. SDM1 has no verifier verdict yet: it lands only after a re-grade and a verifier pass, best in one unit with
    F-WH4B-2's two rows so no split opens.
  - Post-landing hand line (witness stage, self check): `??_E?$CDynamicObjectHeap@$0JM@$0IDE@@@UAEPAXI@Z` -> 0x00AF8A70, witness
    0x00AF89F0. The derived `other_spelling` slot lines (six CDefClassBase / CHitLocationsDef slots, `??_ECVertexBufferBase`) stay
    withheld under R527-1 (F-WN3A-3).
  - **Still open:** R-WFM2P1-3, R-WFM2P1-2 (tests of new rows that model everything locally).

- **wfb1 baked-address workflow (2026-12-01; coordinator via the advisor): 48 rows in four pools, porter -> adversarial verifier.**
  21 rows land in B1-B4 (24 moves, agree_pdb 32,809); all 21 go from purity `baked_address` to `genuine`.
  Landing: `batches/2026-12-01_landing_wfb1_b1/README.md`.
  - **RN-B1-1 / RN-B3-1 / RN-B4-4: withhold a vftable slot pair whose target self is a stand-in** (R527-1 is the specific rule; R495-2
    covers non-slot bindings). Landed rows already emit the same untabled pairs. The stand-in respells are PRIORITY for the next naming
    pool: 0x0042D9A0, 0x00A19B60 / 0x00A19B50, 0x00A63240 / 0x00A63140.
  - **RN-B3-4: a row may define a template destructor body when the row IS that destructor** (0x00AF89A0, 0x00B49640, 0x00AF89F0; the
    three bodies and the overlay body are text-identical). DEBT: they move onto the header opt-in when F-WB1-HEAP lands. A row that only
    needs the body inline (the atexit rows) waits for the header.
  - **RN-B4-6: an `__imp_` import symbol may be tabled** when the IAT slot is that import in the retail import directory
    (`__imp___strlwr` 0x01440030, `__imp___strrev` 0x014401B8; precedent `__imp___strupr`).
  - **RN-B3-3 / RN-B4-3: accepted** (??1CSalEvent on the verifier's re-read of the SDK object; the template-instance basis for 0x00AF89F0).
  - **RN-B1P2-1: yes** (0x00C3D7B0 may emit and table the GameCODA vftable spelling with a descriptive line). **RN-B1P2-2 / RN-B3-2: no**
    (no fix that binds an address-placeholder name; register a descriptive name first).
  - **R-WFB1-TEST: an unchanged HEAD test that does not link the row is debt, not a hold, for an already-landed row.** This is separate
    from the open R-WFM2P1-3, which is about tests of NEW rows.
  - **R-WFB1-AMBIG: pk_all `EQ_AMBIG` with equal lengths counts as EQ.** land_check's pk stage reports it as "not EQ at a table address"
    (B2 0x005DF8E0, B3 0x0122AAD0: scalar deleting destructors byte-equal at many identical retail bodies). Tool follow-up: accept it.
  - A free function defined inside its namespace in the row, with no row-local model, is fine without a header declaration (0x00864600).
  - Blocks kept: 0x0088E340 (keeps a row-local CWorldMap although the header serves) and 0x00788198 (non-PDB table add). Routes in HOLDS.
- **wfm2 new-row landing (2026-12-01; coordinator via the advisor): 9 parked rows whose saved draft matches land as new rows.**
  Batch: `batches/2026-12-01_landing_wfm2_new9/README.md`. Gates: stock strict regrade of the exact landing payload at HEAD, purity
  genuine on all 9, finisher + adversarial verifier per pool (pk_all, definer, name_gate, tests).
  - **R-WFM2-DUP: a pick-any copy beside a NoDuplicates landed owner is debt only when HEAD already carries that pair** (0x0079E300's
    CDefString::GetString, nine HEAD rows; 0x00A1B5A0's C3DVector::Initialise, ten HEAD rows). A pair no HEAD object has is a new
    duplicate: the row waits for the owner's pick-any port in the same unit (0x00881C90 / 0x00884B60, 0x0097A1B0 / 0x0097B3F0).
  - **R-M2P2-1: a new row whose PDB self splits a landed binder's stand-in may land** when the binder's respell is queued with a
    PRIORITY note (coordinator README, 2026-11-02), or it lands in one unit with the respell. 0x0096A3C0 lands (binder 0x0096AAD0's
    FindValidCombatPositions stand-in was already a split); 0x00A79B30 and 0x00C604E0 may come back on this ruling.
  - **R-WFM2P1-3 (open):** is a test that compiles the row's statements against test collaborator classes enough? Until ruled, such a
    row is held (0x0076CCE0, 0x00E70460, 0x00EBE620).
- **wfn2 naming workflow (2026-12-01; coordinator via the advisor): four screened pools of 15, porter -> adversarial verifier per pool.**
  26 rows land in W1-W4 (29 moves). Landing: `batches/2026-12-01_landing_wfn2_w1/README.md`.
  - **Pulled:** 0x00815C40 (verifier: a C-style cast of a stand-in `const void*` parameter to the real type is not R499-4's cast; RWN1B-2,
    RN568-4) and 0x0085ECF0 (the same pattern on `this`, a `reinterpret_cast` to NThingMap::CThingMap). 0x00880200: its new self
    `GetGroundHeight` was claimed as a PDB name and is in no PDB set; Ego_r and FableWin name the body
    `?GetGroundSizeZAt@CTCPhysicsBase@@IBEMABVC3DVector@@@Z` (checked by the coordinator). A porter's PDB claim is re-grepped at landing.
  - **RN-W2B-1: hold.** R502-2 has no "HEAD has it too" carve-out for leaf-referenced NEQ copies; that carve-out is RHP25-2's, for
    reach-only copies. 0x007E9410 and 0x0064A1AE stay held.
  - **RN-W2B-2: yes.** Unit 0x0079E300 + 0x0079EB30 may land with the booked-class identical-bytes LNK2005 of CDefString::GetString
    against owner 0x00415D70 (EXTRA_RULES 2026-11-20), with a DEBT line; it lands as its own landing after W1-W4. F-WN2-415D70 queues the
    owner's pick-any port.
  - **RN-W2C-1: yes.** A LOCAL_CLASS line for a header-less intermediate base copied from a landed sibling is an acceptable trade when
    name_gate is not worse (7 -> 6); DEBT line and a HEADER_QUEUE line for the missing header. 0x0087B910 goes to the next pool.
  - **RN-W2D-1:** `ported` is the right label for a table-only row. **RN-W2D-2:** moot (0x00880200 pulled).
  - **0x006A15A0** reads agree_pdb by table spellings only: landed 0x008D75D0 still calls an untabled non-PDB spelling. No hand add
    (NF530-7); DEBT and F-W2D-6. It is not counted as fully closed.
  - **Verifier fix items closed by the coordinator:** W2's sizeof DIFF lines cite NF531-2 with the header asserts and allocation sites
    (the egor sizes are Dinkumware layouts); 0x007D7EC0's two other touched members have laymove lines (SAME_OFFSET).
- **R-LINKORDER-1 (2026-12-01; owner: "i am unsure, you decide based on how retail did it"): a differing compiler-generated pick-any copy
  is link-order debt, not a hold, when all four conditions are shown.** Case: 0x009F4590 CSurface::SaveAsTGA and 0x009F3DA0, whose objects
  emit a 58-byte `??_GCSurface@@UAEPAXI@Z` where retail 0x0041C9C0 is 36 bytes.
  1. The copy is compiler-generated (`??_G` / `??_E` / an implicit special member), never a user-written body.
  2. The row's own retail bytes prove the cause: the leaf expands the inline body (here Uninitialise, twice), so retail's TU saw that body
     and VC7.1 would have emitted the same expanded copy there. Retail's linker discarded it for an earlier TU's copy.
  3. The EQ copy at the table address is already landed from another row (here 0x004979A0) and the definer link adds 0 duplicates.
  4. No single-TU source form gives both the exact leaf and the exact copy, with the probes on record.
  The row lands with a DEBT line naming the copy, its sizes and the owner row. This narrows NF559-1 and the 2026-11-20 rule for this case
  only; a user-written body that reads NEQ at a table address still holds.
- **wfh3 header-port workflow (2026-12-01; coordinator via the advisor): six items, porter -> adversarial verifier per item.** Four
  units land (UA F-WH1D-1 0x00B33010, UD F568-1 0x00734320, UB F570-1 0x00717D40, UE F570-3 0x00814D10; 8 moves). F571-7 and F571-4 are
  held. Landing: `batches/2026-12-01_landing_wfh3_ua/README.md`.
  - **RWH3A-1: confirmed.** engine/CEnginePrimitiveRenderer.h grows from the truncated 0x344 view to the asserted 0x350 (848). Retail's
    CEngine::Initialise allocates `new(0x350)`, which outranks the PDB record's 0x358 (856, two 16-byte Ego_r CArrays). laymove gives 9/9
    numeric lines with every member SAME_OFFSET, and the leaf is raw-equal, so NF531-2 holds. The 8-byte PDB disagreement is a DEBT line and
    a HEADER_QUEUE line (F-WH3A-1).
  - **F570-1's unchanged stand-in self lands (precedent F571-5).** 0x00717D40's `??0CActionTalkToThing@NTCScriptedControl@@...` is in no
    PDB set and is not new: the class is proven (Ego_d vftable and RTTI), the constructor's spelling is not. The tracker keeps it
    split_unknown (two spellings, the other from 0x00904860), so no descriptive_names line is written while the split is open. DEBT line.
  - **F568-1 relies on fable_map.h's PASS27 block ("Fidelity: scaffolding, not retail").** It is not the first user (many landed rows define
    PASS27), so it is debt, not a new dependency: DEBT line and HEADER_QUEUE F-WH3D-1.
  - **RWH3C-1 (F571-7): hold.** The Option S owner unit is not ready. **RWH3F-2 (F571-4): hold.** land_check flags the spaced-hex NF415
    comment in HEAD's 0x0041735A and the item is unverified. Its orig/ and head/ are left out of the hand-back copy.
- **wfn1 naming workflow (2026-12-01; coordinator via the advisor): four screened pools of 15, porter -> adversarial verifier per pool.**
  27 rows land in W1-W4 (25 moves). 13 rows the verifiers blocked are pulled (HOLDS). Landing: `batches/2026-12-01_landing_wfn1_w1/README.md`.
  - **RN-W1A-1: RHP23-2 extends to the implicitly-declared copy constructor of a std class template, on RHP23-2's own conditions.** The
    ground of RHP23-2 is keeping a std body that has its own address out of the row's object. The conditions are that the link set includes the
    definer row (0x004D788D's self is exactly `??0?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@QAE@ABU01@@Z`), with no new non-CRT
    unresolved reference, and that the name is UND only in the landed objects. 0x004DA4FA lands with a DEBT line. **Named or user-declared
    members (push_back, `_M_insert_overflow`, the vector copy ctor) are not covered**: they take a header-lane DECL_ONLY opt-in (F571-3's
    queue::pop form).
  - **RN-W1A-2: yes.** A like-for-like SHARED_HEADER_AVAILABLE swap with a count that is not worse (11 -> 10) passes the name_gate. 0x0047EEE4
    keeps its row-local CTCInventoryStats model on a reason on record (the header fails /Zs while the CTCBase chain is row-local), which meets
    R520-2. The gained GetTC accessor is R505-3 debt (DEBT line); F-W1A-2 is queued.
  - **The same test pulls 0x00703590, 0x00751BC0 and 0x006E0FA0.** Each is a stand-in to real-class respell, or a new member, inside a row-local
    model of a class whose header serves it. No header probe is on record (R522-7 / R521-1). Each re-ports onto its header with the named
    opt-in.
  - **RWN1B-1: no.** Unit 0x005299C0 (with 0x00529B00 / 0x007031C0 / 0x00837C70) renames its row-local base to CThingPhysical although
    engine/CThingPhysical.h and CThingGameObject.h (FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR) already declare the target spelling, and the header port
    was not probed (RN571-1). The unit is pulled; F-WN1B-10 is the route.
  - **RWN1B-2:** stays held (a cast on a stand-in return, RN568-4). **RWN1B-3:** the tracker decides. The binder respell lands only if the
    target's spelling count does not rise (R513-2); otherwise it lands with its co-binder as one unit.
  - **RP-9 applied at landing:** 0x0055C5B0 and 0x0052C8B0 respell a row-local NUISystem class model (a 148-virtual sprite model moved into
    `namespace NUISystem`; a CComponent slot renamed). That is RP-9's "no local-model respell for the NUISystem emitters": both are pulled to
    the header queue. 0x0055C600 moves its base onto engine/NUISystem_CSprite.h and keeps its own model's spelling; it lands.
  - **RN-W3-1: no.** 0x006BAA40's owner is a made-up stub growing 1 -> 28 with no record, so NF531-2 (truncated view to header class) does not
    cover it, and NF565-1 bars the by-value embed of CFaction. **RN-W3-2: no** (NF559-1): 0x00675BE0 gains a NEQ `??1?$CArray@VCBodyPartMesh..`
    at table address 0x006755A0.
  - **0x00714730 + 0x00715710: pulled** (NF559-1): both gain a NEQ `??1CTCParamsPhysicsBase@@UAE@XZ` at table address 0x0099A300.
    **RN-WN1D-2:** moot (NF545-2). **RN-WN1D-3: yes**, narrowings land (R513-2): 0x00707930 / 0x00707970 / 0x00707AD0.
  - **Coordinator fixes:** 0x00520C80's comment and P1 NOTES now say `?NullChar@CCharString@@1DB` is Ego_d only (one PDB set). The
    WasRenderedLastFrame HAND rewitness left with 0x00751BC0. T3 closes owned by pulled rows were flipped to restore (lines for 0x0041AB00,
    0x0052F1B0, 0x005296B0, 0x0086C4D0, 0x006E0F10, 0x004BE490, 0x004C9D60).
- **C19-R1 (2026-12-02, coordinator):** a member of a T3 "FAMILY UNIT (all-or-nothing)" line may close alone when its binder port uses the family's existing shared header body with no header edit, closes the member fully, opens no split, and passes the definer link; the family line stays open for the rest.
