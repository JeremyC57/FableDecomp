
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
