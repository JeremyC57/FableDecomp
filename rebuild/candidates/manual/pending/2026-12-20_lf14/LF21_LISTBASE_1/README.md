# LF21_LISTBASE_1: The two ?ListHead_InitLarge@@YIPAPAXPAPAXPAX1@Z stand-ins become the STLport _List_base constructors of list<pair<CCharString, CCharString> > and list<pair<CComponent*, CComponent*> >, each placed by its OpenPCOptionsMenu call site

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_LISTBASE_1.tsv`, `logs/edits.patch`). Built at 01082ec962. Gated at 01082ec962: `KIT_LF21_LISTBASE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x0059326D `??0?$_List_base@U?$pair@VCCharString@@V1@@std@@V?$allocator@U?$pair@VCCharString@@V1@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@VCCharString@@V1@@std@@@1@@Z` (was `?ListHead_InitLarge@@YIPAPAXPAPAXPAX1@Z`), 0x00593288 `??0?$_List_base@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@1@@Z` (was `?ListHead_InitLarge@@YIPAPAXPAPAXPAX1@Z`).

**Headers.** none. Explicit instantiations of the stlport/fable_containers.h _List_base(const allocator&) (FABLE_RETAIL_STLP_LIST), the landed 0x0053C94A form.

**Basis: STLport library spellings placed by the caller.** About fifteen byte-identical 27-byte list-base constructors differ only in the element type (all 0x10-byte nodes), so each address takes its name from the call site that binds it: 0x0058AF10's two locals list<pair<CCharString, CCharString> > and list<pair<CComponent*, CComponent*> > (its header comment lists ctor / insert / dtor of each) call 0x0059326D and 0x00593288 and bind these exact spellings (curbind, current sha). The symbol map has both OPEN. Surveyed by LF20 (STATE_LF20).
**Rows.** Both grade RELOCATION_MATCH (try at HEAD). Size-TU pragma after the includes (GOTCHAS F519-3). Row-local circular-node models leave.
**Tests unchanged.** The behaviour tests carry self-contained copies of the HEAD text.
**Home changes:** none. **Header changes:** none.

**Link items cleared (3).** group 1 collision cleared: ?ListHead_InitLarge@@YIPAPAXPAPAXPAX1@Z (0x0059326D, 0x00593288; no definer left); wrong bindings fixed: 0x0058AF10 -> 0x0059326D and -> 0x00593288 (each bound its own pick-any copy).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 0059326d split_unknown -> agree_std; 00593288 split_unknown -> agree_std.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The two ?ListHead_InitLarge@@YIPAPAXPAPAXPAX1@Z stand-ins become the STLport _List_base constructors of list<pair<CCharString, CCharString> > and list<pair<CComponent*, CComponent*> >, each placed by its OpenPCOptionsMenu call site, 2 rows, 2 tracker moves (LF3 kit LF21_LISTBASE_1)`
- Body: `Two list constructors used by the PC options menu take their real STLport names, each identified by the list it builds. Built at 01082ec962: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
