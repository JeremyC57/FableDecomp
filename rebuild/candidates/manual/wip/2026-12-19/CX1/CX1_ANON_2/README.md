# CX1_ANON_2: two file-local names (IsCameraModeInterruptable, CCreatureAction_KrakenHighAttackLoop's constructor) are bound by their callers in an anonymous namespace, as the target rows define them

CX1 link-first hand kit (group 3, unresolved without alias). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_ANON_2.tsv`, `logs/edits.patch`). Built at 1ba99f4f9b. Gated at 1ba99f4f9b: `KIT_CX1_ANON_2_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00697A50 `?IsCameraModeInterruptable@?A0x78489c5b@@YI_NV?$CCountedPointer@$$CBVCBase@NCameraModes@@@@@Z` (was `?`), 0x00925780 `??0CCreatureAction_KrakenHighAttackLoop@?A0xd40476aa@@QAE@AAVCThingCreatureBase@@AAVCThing@@J_N@Z` (was `?`).

**Headers.** No header change.

**Rows.** No target row changes. 0x0069AC30 and 0x0069B650 declared the helper as a static `__stdcall` member of CGameCameraManager taking a pointer to non-const; it is now a `__fastcall` function in `namespace { }` taking `CCountedPointer<const NCameraModes::CBase>` by value (on the stack and popped by the callee in both conventions, so the call bytes are the same), and the call site passes the member through a reference cast. 0x00924A90 puts its local model of CCreatureAction_KrakenHighAttackLoop in `namespace { }`; the class's implicit destructor copy in that row becomes file-local with it (HAND map line, no retail target). All three stay RELOCATION_MATCH.
**Link accounting.** Each row is its own TU, so a caller's hash differs from the target's: these two items are renamed and move to the known anonymous-namespace-across-TUs bucket; they are not cleared.
**Ownership.** Targets are Codex-released link-first items (CX1 list); the callers are binder rows (FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3 CODEX").
**Table add dropped (one spelling per target once the ?A0x hash is stripped, EXTRA_RULES 2026-11-20).** respell_batch wrote one reloc_bindings add per caller of 0x00697A50; the finish step keeps the first (caller 0x0069AC30, path hash ?A0xb3d85a5d) and drops the second (caller 0x0069B650, path hash ?A0xf3ed0a83, target 00697a50). Both callers still carry their own hashed reference in their objects; both are anonymous-across-TU references (anonymous bucket, not cleared).

**Link items cleared (2).** group 3: two unresolved spellings no row defined are replaced by the target rows' own spellings (hash aside). Renamed, moved to the anon-across-TU bucket; not cleared.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00697a50 split_fixable -> agree_pdb; 00925780 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: two file-local names (IsCameraModeInterruptable, CCreatureAction_KrakenHighAttackLoop's constructor) are bound by their callers in an anonymous namespace, as the target rows define them, 3 rows, 2 tracker moves (CX1 kit CX1_ANON_2)`
- Body: `Link-first group 3 (Codex-released): the callers of two file-local targets (0x00697A50 IsCameraModeInterruptable, 0x00925780 the CCreatureAction_KrakenHighAttackLoop constructor) now bind them in an anonymous namespace with the Ego_r + FableWin signatures, as the target rows define them. Renamed only: the per-TU hash still differs until the anon-across-TU bucket is handled. Built at 1ba99f4f9b: 2 moves expected (split_fixable -> agree_pdb).`
