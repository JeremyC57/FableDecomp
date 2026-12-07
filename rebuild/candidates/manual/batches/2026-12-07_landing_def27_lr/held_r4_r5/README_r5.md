# runs/r5 (DEF27, BRIEF_DEF27 scope 2, campaign run 5): 0x0056BE00 CTCBoastUI::GlobalUpdate, 0x00625ED0 CTCQuickAccessMenu::GlobalUpdate, R522-7

Two rows, one unit. Each row-local model's made-up 0x013B8A98 global (`?g_BoastList@@3PAUSListNode@@A`, a `SListNode*` head with a
hand-written node loop; `?g_QuickAccessList@@3UCNodeList@@A`, a struct with a hand-written clear) is renamed to NUISystem::CList::GPreviousSelected
through a row-local declaration (protected static + FableWin's inline __fastcall GetPreviousSelected, as run r4) and the loop becomes
`NUISystem::CList::GetPreviousSelected().clear();` with the shared STLport list (FABLE_RETAIL_STLP_LIST): its clear is expanded in these
speed TUs exactly as retail's (cmpfn: 194 / 205 instructions equal). Comments respelt.
Grades: non-strict RELOCATION_MATCH PASS x2 (HEAD the same), strict HEADER_POLICY as HEAD. pk: one gained NEQ pick-any copy each, the
47-byte speed `?clear@?$_List_base@PAVCList@NUISystem@@..` (retail 0x004855A3 is the 39-byte /Os owner, landed), not leaf-referenced,
symeq-identical to the copy the landed 0x00621C80 carries (evidence/SYMEQ_clear.txt; NF532-4 identity waiver). relsym: 0x0056BE00's
_StandInSink is HEAD's (also undefined in the HEAD object). TABLE_CHANGES: delete the two made-up lines. Tests unchanged. EXPECTED_MOVES:
none. Gains `WARN SHARED_HEADER_AVAILABLE CList` x2 (row-local CList declaration, the landed 0x005E41E0 / 0x00625A20 form; RULINGS_NEEDED R27-3), loses the RELOC_NAME warn x2. ppcheck same x2. Main check: orig/ and both delete lines equal /home/user/FableDecomp. land_check pre PASS after the claim check.
