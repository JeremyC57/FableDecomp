# B_GETEVENT_1: the two weapon-filter GetEvent rows 0x008D48F0 / 0x008D49B0, their caller 0x008D1130 and the filter operator 0x008D43C0 become one Option S unit under their PDB names

Account B link-first kit (B7, strong-copy rows, group 2: wrong binding), pilot for the GetEvent rows. Built with `respell_batch.py prep / build --headers` (hand row edits;
`logs/B_GETEVENT_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 09a6b681e0. Gated at dc9efd9734.

**Problem.** The homes 0x008D48F0 and 0x008D49B0 were landed on a made-up class `CTCEntityEventsMethods` with struct (U) filter types. Their only caller 0x008D1130 defined two strong
same-file stand-ins `CTCEntityEventsNative::GetEvent`, so a link kept those and never reached the homes. The filter types are in an anonymous namespace: a home and a caller in
different objects get different `?A0x` hashes and can never bind each other. EXTRA_RULES (GetEvent ruling) therefore held these rows for a proposal of their own.

**Approval.** COORDINATION_LOG.md 2026-12-22, item 3 (pilot) and "your three rulings", point 3 (owner 0x008D48F0, the hash condition means the linked object). A approved 0x008D43C0 as the
third thin row the same day. The other four GetEvent rows (0x008D4A90 / 4B50 / 4C10 / 4E30) wait until this pilot has landed.

**Rows (4, one unit).**

| Row | Role | Function | Leaf at HEAD -> kit |
|---|---|---|---|
| 0x008D48F0 | owner | GetEvent<CEventHitBy, CFilter_Bind4<.., HitEventWithNoWeapon, ..>> | RELOCATION_MATCH -> RELOCATION_MATCH |
| 0x008D49B0 | thin | GetEvent<CEventHitBy, CFilter_Bind4<.., HitEventWithWeapon, ..>> | RELOCATION_MATCH -> RELOCATION_MATCH |
| 0x008D43C0 | thin | CEventFilter_HitEventWithWeapon::operator() | RELOCATION_MATCH -> RELOCATION_MATCH |
| 0x008D1130 | thin | CGameScriptThing::MsgIsHitByWithWeapon | RELOCATION_MATCH -> RELOCATION_MATCH |

No NEQ pick-any copy in any of the four. The owner's file holds the code; the thin rows hold comments, their `// Leaf:` line and the include.

**One object in retail.** DBI section contributions of both PDBs put all of them in game_script_thing.obj:

| | Ego_r.pdb (module 627) | FableWin.pdb (module 626) |
|---|---|---|
| 0x008D1130 | 0x009081A0 | 0x02B012D0 |
| 0x008D48F0 | 0x0090B5F0 | 0x02B07160 |
| 0x008D49B0 | 0x0090B6B0 | 0x02B07340 |
| 0x008D43C0 | not in the name set (inlined) | 0x02B09B10 |

All the anonymous-namespace names carry the one hash `?A0x70a0c557`.

**No other binder.** A scan of retail's call and jmp targets finds one call to each home, both in 0x008D1130 (0x008D12F7 -> 0x008D48F0, 0x008D1274 -> 0x008D49B0), and no stored address of either.
reloc_bindings.tsv has no other caller: 0x008D1330 binds 0x008D4A90, 0x008D1440 binds 0x008D4B50 / 0x008D4C10, 0x008D17B0 binds 0x008D4E30.

**Parents first.** The owner 0x008D48F0 has no strong duplicate at HEAD: its object holds pick-any copies only. The only strong duplicates of the caller 0x008D1130 are its stand-ins for the two homes, and
the unit removes them. A declaration kit for the caller cannot come first: with GetEvent only declared, 0x008D1130 grades DIFFER (499 v 499 bytes), both from its HEAD text and from
the shared-header text, because `&event` then escapes. The owner is not the lowest address of the unit (approved above).

**One hash in the linked object.** The compiler derives `?A0x` from the path of the compiled file, so each row's own object has its own hash (names are compared with it stripped). A link takes one object per
unit, the owner's. `logs/LINKMAP.txt` is the map of a real VC7.1 link (`/OPT:NOREF`) of the owner's object with 21 landed neighbours and callees, no thin-row object:

| Function | Map address | Object |
|---|---|---|
| 0x008D48F0 GetEvent (NoWeapon) | 0x100015D0 | 008d48f0.obj |
| 0x008D49B0 GetEvent (Weapon) | 0x10001690 | 008d48f0.obj |
| 0x008D43C0 operator() | 0x100011D0 | 008d48f0.obj |
| 0x008D1130 MsgIsHitByWithWeapon | 0x10001820 | 008d48f0.obj |

0 LNK2005. In the linked image the caller's two calls go to 0x10001690 (from 0x10001964) and 0x100015D0 (from 0x100019E7): the Weapon and NoWeapon homes. The map's other `HitEventWithWeapon` operator() comes from
0x008D45A0's object and is a different symbol (`PBV` argument, its own hash).

**Home changes (1): 0x008D43C0, strong -> pick-any (rule 3).** Its landed file defined the member outside the class (strong, COMDAT selection 1) and kept it with a pointer that retail does not have. The body is now in the
class. Evidence: the same object and hash in FableWin.pdb; no direct call or jump to it in retail (GetEvent 0x008D49B0 inlines it); against the HEAD home, comdat_cmp
gives the same size, bytes and relocations, and only the selection differs. No address helper is needed: the unit emits the copy by itself. HEAD's row and the unit would otherwise carry two hashes for one retail function.
The text is retail's separate true / false exits (48 bytes); a single `return a && b && c` gives 51.
0x008D48F0 / 0x008D49B0 were and stay pick-any.

**Copies of landed rows the unit emits.** comdat_cmp (`--norm-anon`) against the landed homes 0x008D45A0, 0x004365B0 and 0x00410DE0: IDENTICAL. Those rows are not edited.
The unit also emits a pick-any copy of the two-argument `CThing::PeekTC<const CTCEntityEvents>(id, ptr)` from engine/CThing.h. It has no known retail home and is not the one-argument `PeekTC` of 0x005D86E5.
It replaces the row-local thing / component-map model of the caller.

**Names.** Full spellings of 0x008D48F0, 0x008D49B0 and 0x008D1130: in egor_pdb_names.tsv and fablewin_pdb_names.tsv. 0x008D43C0: fablewin_pdb_names.tsv. Compared with the hash stripped. The two GetEvent instances have the
same shape; the caller separates them (`NO_WEAPON` arm / definition-index arm). No DESCRIPTIVE line.

**Headers.** None edited. The unit uses the opt-ins of the landed LF12_GETEVENT_2 rows (GETEVENT_BODY, GETEVENT_BODY_TYPED, CANONICAL_BASE, FRAME_FILTERS_INLINE). The two filter classes stay in the source file: they are
in retail's anonymous namespace. Layout: Ego_r.pdb (NoWeapon empty, Weapon `long WeaponDefIndex`).

**Tests.** Unchanged, all four run (`logs/kit_tests.log`). They are self-contained copies of the behaviour and bind no row.

**Table.** The two `CTCEntityEventsNative::GetEvent` lines go; each home gets one line under its PDB name (witness 0x008D1130). The tool also proposed the same names witnessed by the homes themselves; they
differ only in the hash, so they are left out.

**Link items cleared (group 2 wrong binding).** 0x008D48F0, 0x008D49B0.

**Moves.** EXPECTED_MOVES.tsv (2): 0x008D48F0 and 0x008D49B0 split_unknown -> agree_pdb.

**Left.** 0 lines.

## Landing
- Queue subject: `land: CTCEntityEvents::GetEvent 0x008D48F0 / 0x008D49B0, their caller MsgIsHitByWithWeapon 0x008D1130 and the weapon filter 0x008D43C0 become one Option S unit under their PDB names, 4 rows, 2 tracker moves`
- Body: `Link-first group 2 (account B, B7, GetEvent pilot): the caller defined strong stand-ins for its two GetEvent callees, and the homes used a made-up class. The filter types are in an anonymous namespace, so home and caller agree only inside one object; both PDBs put them in game_script_thing.obj. The owner 0x008D48F0 now holds all four bodies on the shared headers and the other three rows include it. Leaves unchanged (RELOCATION_MATCH); a VC7.1 link map takes all four functions from the owner's object. 0x008D43C0 goes from strong to pick-any (rule 3), same bytes. No header edit.`
