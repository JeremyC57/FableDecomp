# MC3_SMALL_1: three small referenced units (missing-code kit)

Three units from the small-referenced list (`LEFT_SMALL.tsv`) had no manifest row. Each now has a row and a byte-matching source.

| Address | Row | Grade | Name source |
|---|---|---|---|
| 0x0048BC70 | IsThingScriptNamed (65 B, `__fastcall`) | RELOCATION_MATCH | caller binding (descriptive line) |
| 0x005BC68D | NInventory::CTCInventoryBase::ProcessButtonXPressed (1 B) | MATCH | Ego_r.pdb + FableWin.pdb |
| 0x00DCA590 | NScript::CQ_OpeningGraveyardSecretPassageScript::FadeObjectUp (202 B) | RELOCATION_MATCH | Ego_r.pdb + FableWin.pdb |

## Notes
- IsThingScriptNamed:
  - Uses engine/CThing.h with the GetScriptName opt-ins (CTHING, CTHING_STATEACCESS, CTHING_GETSCRIPTNAME).
  - It calls `_stricmp` through the MSVCR71 import thunk at 0x00BFEBA8, so the name comparison is case-insensitive.
  - The CCharString argument is passed by value and destroyed by the callee, as in retail.
- ProcessButtonXPressed:
  - Uses engine/NInventory_CTCInventoryBase.h with FABLE_RETAIL_CTCBASE, CTCINVENTORYBASE and CTCINVENTORYBASE_VTABLE, the same opt-ins as the landed
    0x005BC66F. The VTABLE block already declares slot 52, so the header is unchanged.
  - Four vftables hold it.
- FadeObjectUp:
  - Uses the shared script headers, with FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31 and an inline-budget lever (`// Inline-budget:` on line 2):
    `#pragma inline_depth(0)` around the late exit.
  - Retail expands ~CScriptThing inline on the early return inside the loop, and calls the out-of-line ~CScriptThing at 0x004AA840 on the normal exit.
  - The probes that fail are listed in the line-2 comment: default 133v202, the cleanup opt-in alone 188v202, /d2inlT 0..60, and the pragma around
    the two late statements only 188v202.

## Gate notes
- Tracker: 1 expected move, agree_unverified -> agree_descriptive (EXPECTED_MOVES.tsv).

## Landing
- Queue subject: `land: MC3_SMALL_1, IsThingScriptNamed, CTCInventoryBase::ProcessButtonXPressed and FadeObjectUp get manifest rows and byte-matching sources, 3 rows (missing-code kit MC3_SMALL_1)`
- Body: `Landed callers, four vftables and a spawned script function reference these three functions, but no manifest line held them. IsThingScriptNamed is the holy-site find_if predicate under the callers' spelling (RELOCATION_MATCH; descriptive line). ProcessButtonXPressed is the empty 1-byte base handler in vftable slot 52 (MATCH; Ego_r / FableWin name, on the shared NInventory_CTCInventoryBase.h). FadeObjectUp is the graveyard secret-passage fade-in (RELOCATION_MATCH; Ego_r / FableWin name; inline-budget pragma on the late exit, as retail calls ~CScriptThing there but expands it on the early return). Tests PASS. 1 tracker move to agree_descriptive.`
