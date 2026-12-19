# CX1_PDBSELF_3: NPlayerGui::CDrawMiniMap::ForceToBeNotCentered defines its PDB name instead of a stand-in another row also defines

CX1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_PDBSELF_3.tsv`, `logs/edits.patch`). Built at 1c54bc94ab. Gated at 1c54bc94ab: `KIT_CX1_PDBSELF_3_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00643EA2 `?ForceToBeNotCentered@CDrawMiniMap@NPlayerGui@@QAEXXZ` (was `?Init@@YIXPAUS@@@Z`).

**Headers.** One guarded add-only opt-in, off by default: FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_FORCETOBENOTCENTERED (engine/CDrawMiniMap.h, the same declaration in both exclusive hand-written class forms). No layout change.

**Rows.** 0x00643EA2 was a free `Init` stand-in over a pad struct; it is now the member body on the typed class form, writing CFadeInFadeOutBase::Close() out as its two stores (calling the inline member leaves an out-of-line copy in the object). MATCH, 15 bytes. Caller 0x004378E0 types its +0x160 member as `NPlayerGui::CDrawMiniMap*` from the shared header (RELOCATION_MATCH); it keeps its own stand-in self (not a link-first item).
**Ownership.** The four targets are Codex-released link-first items (CX1 list); the callers are binder rows (reserved.py with FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3 CODEX", link_first ownership).
**0x00746810.** The link probe snapshot listed it as a second definer of the free `Init` stand-in; at HEAD it is already `CTCBed::Clear` (LF1 respell, self_symbols.tsv and its Leaf line), so 0x00643EA2 was the stand-in's last definer and the spelling leaves the tables with this kit.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00643EA2 (`NScript::CQ_GuildTrainingScript::CMeleeApprentice::Init` -> `NPlayerGui::CDrawMiniMap::ForceToBeNotCentered`).

**Link items cleared (1).** 0x00643EA2 stops defining the free `Init` stand-in (its other definer 0x00746810 was respelt by LF1): the row and its caller agree on the PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00643ea2 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NPlayerGui::CDrawMiniMap::ForceToBeNotCentered defines its PDB name instead of a stand-in another row also defines, 2 rows, 1 tracker moves (CX1 kit CX1_PDBSELF_3)`
- Body: `Link-first group 1 (Codex-released): 0x00643EA2 defined a stand-in spelling another row also defines; it now defines NPlayerGui::CDrawMiniMap::ForceToBeNotCentered (Ego_r + FableWin, address order checked) behind a guarded add-only header opt-in, and its caller binds that spelling. Built at 1c54bc94ab: 1 moves expected (split_unknown -> agree_pdb).`
