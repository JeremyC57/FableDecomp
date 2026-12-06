# runs/me1 (DEF21): 0x0042A1B6 respell -- the /Os owner of map<unsigned long, CUIState>::_M_erase (landing def20_cp recipe step 1)

ONE ROW, no header. Old self `?BuildTreeArray@Tree@@QAEXPAUNode@@@Z` (junk row-local LTextTreeWalkThrough stand-in) -> the STLport
`?_M_erase@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@...@AAEXPAU?$_Rb_tree_node@...@2@@Z` (DEF20's NAME_FIXES spelling), through
stlport/fable_map.h + engine/NUISystem_CUIState.h, explicit instantiation under `#pragma optimize("s", on)` (precedent NF202 0x00579D97).
STL instance names are in no PDB name set (descriptive-by-library, as every landed _Rb_tree row). relabel.tsv: module = the landed
0x0042D2C6's CUIState tree spelling, name _M_erase.

Evidence: strict RELOCATION_MATCH PASS (45 bytes, the /Os `push [esi+0Ch]` form; grade_new_st.txt), pk 0 NEQ, relsym 0, no vtable.
Test: host model, prints the registered PassPattern `PASS_0042a1b6` (HEAD's test was a bare printf).
Identity: retail callers are only itself (0x0042A1C8), the CUIState map clear 0x0042ABE1 (0x0042ABEF; landed caller 0x0042CE7A binds
that clear's STLport spelling) and ~CComponent 0x00532D90 (0x005330EA) whose States member is map<unsigned long, CUIState> (Ego_r);
no absolute reference (evidence/retail_calls.txt). The 45-byte sibling copies 0x0042A20A / 0x0042A237 / 0x0042A264 / ... are other
instantiations at their own addresses and keep their selves (they emit `?BuildTreeArray@Tree@@...` as their own self; untouched).
TABLE_CHANGES: delete the old self-recursion line `?BuildTreeArray@Tree@@QAEXPAUNode@@@Z -> 0042a1b6` (witness 0x0042A1B6, its only
emitter for that target). land_check pre: only the claim line (coordinator's); rest PASS, stale 0.
EXPECTED_MOVES: none on its own (0x0042A1B6 stays split_unknown while cc's `_M_erase_out@CRetailTree` binder exists; with runs/cc it
moves to agree_std, recorded there). evidence/LINK_pair.txt: the two-object link, owner first keeps the 45-byte copy, reversed 51.

Census (evidence/CENSUS.tsv, catalog flags; 296 landed rows that can instantiate the CUIState map): the symbol's landed definers are
0x0041E6D3 and 0x0053CB9B (EQ, symeq a87b062ae9ae) and 0x0053B321 (48 bytes, its /Os unit has optimize("y", off): NEQ, not leaf-called,
already NEQ with HEAD's tables; DEBT.tsv records it as pre-existing). Post-table pk of this run's object: 0 NEQ (evidence/pk_post_0042a1b6.tsv).
