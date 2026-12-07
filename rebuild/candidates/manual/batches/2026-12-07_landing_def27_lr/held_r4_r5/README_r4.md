# runs/r4 (DEF27, BRIEF_DEF27 scope 2, campaign run 4): 0x0047E07F CTCInGameMenu::~CTCInGameMenu, R522-7

One row. In the row-local model the made-up `?g_frontEndNodeList@@3UCNodeList@@A` (`struct CNodeList` with a declared clear) is renamed to
the static it is: a row-local declaration of NUISystem::CList with the protected static `GPreviousSelected` (Ego_d `1V`, std::list<CList*>)
and FableWin's public inline `__fastcall GetPreviousSelected()`; the call is `NUISystem::CList::GetPreviousSelected().clear();` (the
landed 0x00621C80 form), clear out of line (FABLE_RETAIL_STLP_LIST + _LIST_CLEAR_OUTOFLINE): `?clear@?$_List_base@PAVCList@..` (bound,
witness 0x0048573D) at retail 0x0047E0F1. The shared engine/NUISystem_CList.h is not included: the row models NUISystem::CComponent /
CManager locally and engine/CTCInGameMenu.h has the PDB's 16-byte vectors (the row's own layout note), so a full port is out of scope.
Grades: non-strict RELOCATION_MATCH PASS (HEAD the same), strict HEADER_POLICY as HEAD. pk 0 NEQ (HEAD 0); relsym 0; vtgate UNBOUND=0.
TABLE_CHANGES: delete the made-up line (census: its only code emitter). Test unchanged. EXPECTED_MOVES: none (0x013B8A98 keeps other spellings).
vtgate2 (evidence/VTGATE2.txt): ??_7CTCInGameMenu@@6B@ GATE2 BAD (RETAIL_LONGER: the row-local model declares one virtual) identically at HEAD and new: HEAD debt, untouched. Gains `WARN SHARED_HEADER_AVAILABLE CList` (row-local CList declaration, the landed 0x005E41E0 / 0x00625A20 form; RULINGS_NEEDED R27-3); loses the RELOC_NAME warn. ppcheck same. Main check: orig/ and the delete line equal /home/user/FableDecomp.
land_check pre PASS after the claim check.
