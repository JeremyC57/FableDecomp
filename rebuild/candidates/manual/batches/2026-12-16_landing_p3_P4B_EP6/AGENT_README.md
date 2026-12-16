# P4B_EP6: pool (3) interim pilot plus the three unaligned P1 pairs (agent B, PLAN4 round 3)

Seven initializer / atexit pairs. Four datums move onto their PDB spellings and three pairs move from the unaligned P1 set. **14 tracker
moves.** Rulings: R1 / R1b (Option S thin rows, measured witness lines), R2 (one-pair probe for 0x0143E8EC), R1c (alignment-only leaf
accept, first real use), R10 (pool (3) identity; the pilot's in and out lists).

## The pool (3) identity table (no build; `logs/P3_IDENTITY.tsv`, the tool as `logs/p3_identity.py.txt`)

These are the 197 P3 rows of the thunk re-pool, where the initializer's datum symbol is descriptive, unverified, a placeholder or compiler_std.
Each retail initializer is placed on an Ego_r `dynamic initializer for 'X'` proc by `.CRT$XCU` order and size. This is the anchor502
method, run with every P3 key removed, then an object-local bracket. FableWin is required at the same object basename and ordinal.
Ruling R10 applied: each row's own name is withheld.
- **proven_order_only 32**: a gap-free bracket between two anchors, or one exact-size step from an anchor in the same object. The place
  is pinned, and FableWin agrees.
- consistent_key_assisted 79: placed only with the help of the row's current name. They keep their status and descriptive lines.
- open 86; 2 out of pool (the function-local statics 0x006B3E60 and 0x0070D940).
- `name_source` column: of the 32 proven, 6 current names came from the Ego_r proc list (one source counted twice before R10), 14 are
  style guesses, and 12 have no descriptive line.
- Of the 32 proven, 17 are anonymous-namespace statics with X unique in both PDBs. No PDB name set holds a data symbol for them, so under
  R498-2 their `_$E` rows cannot close. The agreed route is the einit_anchors extension `agree_proc` (tools kit P4B_TOOLS_PROC, then the
  17 lines with their descriptive retirements in one kit).

## What the kit carries

| pair (datum / initializer / thunk) | change | moves |
|---|---|---:|
| 0x0143E908 / 0x01224C83 / 0x0122AE6A | `g_ScriptFormattedText` -> **`HACK_GameInfoString`** in the initializer and the binders 0x00CBFB7D, 0x00E64FB0, 0x00E81B40. Proven order-only: Ego_r and FableWin `dynamic initializer for 'HACK_GameInfoString'` in dene_scripting_tools.obj. Data symbol `?HACK_GameInfoString@@3VCWideString@@A` is Ego_d PUB32 only (one PDB). Its descriptive line is retired. | 3 |
| 0x013BAB84 / 0x0121E3A0 / 0x012294D0 | `CTCTrophy::InstructionsText` -> `?InstructionsText@CTCTrophy@@0QBVCCharString@@B` (Ego_d PUB32, one PDB: a private static const array). Guarded opt-in `FABLE_RETAIL_CTCTROPHY_INSTRUCTIONSTEXT_CONST` in `engine/CTCTrophy.h`; both binders (0x0121E3A0 and the member 0x006DEEE0) opt in. The initializer now uses the shared header, with its includer's prelude, instead of a row-local class. Nothing is made public. | 3 |
| 0x013C82F8 / 0x01223FC0 / 0x0122A610 | the initializer uses the shared `engine/PendingLoadedGlyph.h` under its retail opt-ins: `?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUPendingLoadedGlyph@@A` (Ego_d PUB32, one PDB; binder 0x009A2000 already used it). Four compiler COMDAT names change with the struct (RENAME lines for step 7c). | 2 |
| 0x0143E8EC / 0x01224C50 / 0x0122AE60 | R2 one-pair probe: the initializer takes the header's existing `FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32`, so it spells `?NullString@CScriptThing@@1VCCharString@@A` as all 26 other binders do (Ego_r and FableWin PUB32). No other includer or copy. **Probe passed.** | 2 |
| 0x0143E91C / 0x01224CA5 / 0x0122AE74 | unaligned P1 pair, thin row (R1c ALIGN_ACCEPT) | 3 |
| 0x0143E90C / 0x01224C99 / 0x0122AE7E | unaligned P1 pair, thin row (datum already agree_pdb) | 1 |
| 0x013BB008 / 0x0121F86F / 0x0122A20A | unaligned P1 pair, thin row: the hand-written copy of the TU becomes an Option S include (R1). Already closed at the tip, so 0 moves. The precheck's "copy" hit was a comment ("GOTCHAS 0x0122A20A" in 0x01228ED8), not a TU copy. | 0 |

Every thunk row is an Option S thin row of its initializer (`OPTION_S.tsv`), with oracle names set to the PDBs' atexit proc names
(`ORACLE_EDITS.tsv`, 6). The new thunk shapes have their test models: the 23 B `??_I` iterator and the 71 B counted-pointer loop take the
array model, and the 34 B CDefPointer one takes the single-object model.
- Table (`TABLE_CHANGES.tsv`): 8 deletes (4 stand-in thunk objects, 4 old datum spellings) and 2 adds (HACK_GameInfoString, witnessed by
  0x01224C83; InstructionsText, witnessed by 0x0121E3A0).
- `RESIDUAL_OK.tsv`: 2 lines (identifier-only mentions of the old access letters).
- `HDR_AS_HEAD.txt`: 0x0121F86F, whose HEAD text has header warnings.
- Not closed: 0x01224C99, 0x01223FC0 and 0x01224C50 stay standin. Their datums' table witnesses are other rows, and step 4w accepts
  witness lines only for Option S thin rows. They close with any later kit that witnesses those datums from them.

## Gate (`logs/gate_P4B_EP6.log`): KIT_P4B_EP6_GATES_PASS

Gated at **94738da0e7** (contains 4edda0ff0a, P4B_TOOLS_AL), with the kit's land_check.sh from that tip. 448 s.

| step | result |
|---|---|
| 1 / 1e | include_gate: 22 changed paths, 4 includer lines (0 not carried), 7 `src/compiled` includes checked; header policy 0 gained warnings |
| 3 / 3c / 3d / 3b | 8 deletes + 2 adds, misses 0; multi-target 44 -> 44; 8 symbols leave the tables, 0 still a live self; residual binders 0 (2 RESIDUAL_OK) |
| 4 / 4b / 4w | 19 / 19 MATCH or RELOCATION_MATCH with PASS (strict); header equivalence: 14 includers of CTCTrophy.h, 2 differ, both kit rows; datum witnesses 6 added, 1 refreshed |
| 5 | pk_all EQ 131, NOADDR 457, NEQ 0; owners' NEQ copies unchanged from HEAD 70; no-home pick-any copies gained: 0 stopping, **6 listed** (unbooked, unreached: `??0?$CCountedPointer@VCBankFileAsyncData@@@@QAE@XZ`, `??0PendingLoadedGlyph@@QAE@XZ`, `??1PendingLoadedGlyph@@QAE@XZ` from 0x01223FC0 and from its thin row 0x0122A610; `logs/NOHOME_gained.txt`) |
| 6 / 6b | vtgate2 2 objects OK; strongdef 0 clashes, 12 HEAD debt, 0 new selves |
| 7c / 7d / 7b | OBJEQ_RENAME PASS x11; LEAFEQ PASS x7; owner link 18 objects: 0 LNK2005 / LNK1169, gained 0 |
| 8 | **moves 14, expected 14**; 0 addresses gain a spelling outside EXPECTED_MOVES |

**LEAFEQ_R1C verdict lines** (ruling R1c, first use; step 7d prints them into land_check.log, which land_followon copies whole into the
batch folder):

    leaf equality 0122ae74: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x0122AE74 mod 1 = 0, mod 16 = 4; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)

0x0122AE7E and 0x0122A20A passed LEAFEQ without an alignment accept (the compiled `_$E2` already sits at alignment 1).

LNK2005 and LNK1169: the owner link has 0 of each. In a per-row link, each pair defines its static in both objects: the known static-pair
shape (nf164, CPY1). No DEBT line is booked.

### Tracker moves (EXPECTED_MOVES = step 8; dry run `logs/tracker_dry_measurement.txt`)

| kind | moves |
|---|---:|
| datum -> agree_pdb (0x0143E908, 0x013BAB84 from split_unknown; 0x013C82F8, 0x0143E8EC, 0x0143E91C from split_fixable) | 5 |
| thunk row -> agree_std (0x0122AE6A, 0x012294D0, 0x0122A610, 0x0122AE60, 0x0122AE74, 0x0122AE7E) | 6 |
| initializer standin -> agree_std (0x01224C83, 0x0121E3A0, 0x01224CA5) | 3 |
| **total** | **14** |

Passed / failed / unopened by kind:
- pool (3) pairs: 3 built, 3 passed. HACK_GameInfoString and InstructionsText close on all three addresses; g_PendingLoadedGlyphs closes
  on two (initializer left open, see above). Pilot rate 2 of 3 on all three, 3 of 3 on datum and thunk.
- R2 probe 0x0143E8EC: passed (datum and thunk; initializer left open).
- unaligned P1 pairs: 3 passed.
- binder respells: 4 rows passed (0x00CBFB7D, 0x00E64FB0, 0x00E81B40, 0x006DEEE0).
- Held out by ruling R10: LoadingCallbacks (F1, CArray v vector), the 3 egod-hash anonymous datums (AttitudeSymbols, ShaderStats,
  CShaderStats::NoneStr), hit_pos and hit_dir.
- Held with one T3 line: CTCWife::WifeAppearanceDialogueGroupStemNames.

## T3 (`T3_ADD.tsv`, 1 line)

CTCWife::WifeAppearanceDialogueGroupStemNames (0x013BAB40 / 0x0121E260 / 0x01229480, binder 0x00985F40). Its only data-symbol source is
Ego_d's private const spelling. The binder 0x00985F40 is a member of another class, so the private spelling cannot compile there without a
friend or public access, which R7 forbids. Its retail access needs a second source or a ruling.

Every row address was grepped in T3_PORT_QUEUE.tsv. Only 0x00CBFB7D (nf311, nf326, nf353: its own self port) and 0x00E64FB0 (a debt-copy
text) appear, and neither line is about these datums, so none is fixed.

## Landing block

- Queue subject: `land: P4B_EP6, seven initializer / atexit pairs (pool 3 pilot, R2 probe, three unaligned P1 pairs under R1c), 14 tracker moves`
- Body: `PLAN4 R1 / R1b / R1c / R2 / R10. Seven thunk rows become Option S thin rows of their initializers. Four datums move onto their PDB spellings: HACK_GameInfoString (was g_ScriptFormattedText; descriptive line retired) and CTCTrophy::InstructionsText (private const, guarded CTCTrophy.h opt-in) from the R10 order-only identity table, g_PendingLoadedGlyphs (shared PendingLoadedGlyph.h), and CScriptThing::NullString (R2 probe, the header's protected opt-in). Four binders are respelt. LEAFEQ_R1C ALIGN_ACCEPT once (0x0122AE74). One T3 line (CTCWife stem names). Gated at 94738da0e7: 14 moves = expected.`
