# LF20_STLACC_1: The two ?CSmallVector_operator_index@@ stand-ins become vector<CCharString>::operator[] const and vector<long>::operator[] const on the shared STLport header, each placed by its only caller's binding (group-1 collision cleared, two unresolved bindings resolved)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF20_STLACC_1.tsv`, `logs/edits.patch`). Built at 71249a0038. Gated at 71249a0038: `KIT_LF20_STLACC_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x0040F110 `??A?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QBEABVCCharString@@I@Z` (was `?CSmallVector_operator_index@@YIPAPAVCANavQuadTreeNode@@PAUCSmallVector_Nav@@PAXH@Z`), 0x0040F220 `??A?$vector@JV?$allocator@J@std@@@std@@QBEABJI@Z` (was `?CSmallVector_operator_index@@YIPAPAVCANavQuadTreeNode@@PAUCSmallVector_Nav@@PAXH@Z`).

**Headers.** none. Explicit instantiations from stlport/fable_containers.h (list size: FABLE_RETAIL_STLP_LIST + FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE, STLport 4.6 `distance(begin(), end())`).

**Basis: one PDB (FableWin), placed by the only caller.** The bodies are common byte patterns (the 12-byte `*(begin()+n)` has well over a hundred identical retail bodies), so the bytes place nothing. Each address is called only from inside one landed row (callers.py over Fable.exe: 0x0040F220 x3 all inside 0x0041E6D3; 0x0040F110 x7 all inside 0x00CBFB7D), and that row's census binds the STLport spelling at that address (curbind, current-sha). Retail has no identical-code folding, so one address is one instance.
**Dropped from the first build: the list<..>::size pair 0x0042B636 / 0x0042B677.** Gate 6b stopped on them: the caller 0x0041E6D3's own pick-any copies of both size() spellings are referenced and differ (46 v 16 bytes, an out-of-line distance call), and 0x00684610 has a differing 24-byte copy of list<long>::size. They need an R4b caller edit (or a matching shared form) first; held with that reason.
**Differing outside copies (OUTSIDE_COPIES.tsv, for main's SHIP_DIFFCOPY_OK read).** Four pre-existing landed objects emit 15-byte frame-pointer copies of the two spellings (0x0065A075 and 0x00CBF6DC for vector<CCharString>, 0x005F6793 and 0x00646762 for vector<long>) against the homes' 12 bytes; same body, selection 2 both, none referenced in its own object (no relocation names the spelling), and the only binders of 0x0040F110 / 0x0040F220 are 0x00CBFB7D / 0x0041E6D3. Follow-up: make them identical (their rows' optimize("y") state) or declarations.
**Symbol map (owner ruling 2026-12-21).** Checked first: all four addresses are OPEN in the map; the catalog labels (CalcStringLength, CSmallVector<CANavQuadTreeNode const*>::operator[]) are propagated and not used.
**Rows.** All four grade MATCH. Alignment as at HEAD (align 16, no pragma). The begin() copies have no home and are unreached. Row-local CSmallVector_Nav models leave (none added).
**Exact binders.** ?CSmallVector_operator_index@@... is defined by exactly these two rows (link_probe2 duplicates) and bound by nothing else; no definer left. Nothing LEFT.
**Tests unchanged.** The behaviour tests carry self-contained copies of the HEAD text.
**Home changes:** none (explicit instantiations from a shared header are not rule 3). **Header changes:** none.

**Link items cleared (3).** group 1 collision cleared: ?CSmallVector_operator_index@@YIPAPAVCANavQuadTreeNode@@PAUCSmallVector_Nav@@PAXH@Z (0x0040F110, 0x0040F220), no definer left; unresolved bindings resolved: 0x0041E6D3's vector<long>::operator[] const calls and 0x00CBFB7D's vector<CCharString>::operator[] const calls.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 0040f110 split_fixable -> agree_pdb; 0040f220 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The two ?CSmallVector_operator_index@@ stand-ins become vector<CCharString>::operator[] const and vector<long>::operator[] const on the shared STLport header, each placed by its only caller's binding (group-1 collision cleared, two unresolved bindings resolved), 2 rows, 2 tracker moves (LF3 kit LF20_STLACC_1)`
- Body: `Two const vector index accessors used by the UI manager and the cutscene macro runner take their real STLport names, and their callers now link to them. Built at 71249a0038: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
