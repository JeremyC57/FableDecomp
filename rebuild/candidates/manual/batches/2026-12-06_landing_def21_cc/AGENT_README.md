# runs/cc (DEF20's unit, re-measured by DEF21 under the landing def20_cp ruling): 0x00532D90 ~CComponent, 0x005334A0 CComponent(long), 0x00533720 CComponent(const CComponent&)

Sources, tests, header (HEADERS/engine/NUISystem_CComponent.h + its .diff), RESULTS / SELF_SYMBOLS / TABLE_CHANGES (3 deletes) /
HAND_TABLE_CHANGES (7 slot adds) are DEF20's, unchanged (README_DEF20.md keeps DEF20's record). **Lands after runs/me1 and runs/me2.**

Re-graded here (worktree 6f1b1ad560): strict RELOCATION_MATCH PASS x3 (evidence/grade_new_st.txt), relsym 0 problems, vtgate UNBOUND=0 on
all three objects, mivt on the dtor after me1/me2 (evidence/mivt_dtor_after_owners.txt): primary 134 = 31 SELF + 88 BOUND + 7 NEW + 8
CONFLICT (cp landed, so slot 31 is SELF now; runs/fc resolves slots 48 / 58 / 89). hdrcheck2 default=same and every pre-existing macro
=same (evidence/hdrcheck2.txt); the header equals DEF20's and the repo's NUISystem_CComponent.h is unchanged, so DEF20's 736-includer
preprocess compare carries (evidence/ppinc_DEF20.txt). land_check pre stops only at the claim line (coordinator's); rest PASS, stale 0.

## The four-part record (ruling, landing def20_cp)
1. **Retail's ~CComponent calls 0x0042A1B6, an /Os owner outside the CComponent unit.** Call at 0x005330EA (retail call scan: the only
   callers of 0x0042A1B6 are itself at 0x0042A1C8, the map clear 0x0042ABE1 at 0x0042ABEF, and 0x005330EA; no absolute reference). The
   owner is 0x0042A1B6 in the 0x0042xxxx /Os block, not in the 0x0052E000-0x00537FFF CComponent span. runs/me1 respells it to
   ?_M_erase@?$_Rb_tree<unsigned long, pair<const unsigned long, NUISystem::CUIState>, ...> (strict RELOCATION_MATCH, 45 bytes = retail).
   Folding check: every caller row types the object as map<unsigned long, CUIState> (0x0041E6D3 CManager::Action, 0x0042CE7A
   _Rb_tree::operator=, 0x0053CB7F / 0x0053CB9B / 0x0053CC6A / 0x0053CD05 map / vector<map> helpers, 0x00532D90); the 45-byte family
   copies 0x0042A20A / 0x0042A237 / 0x0042A264 ... sit at their own addresses (no identical-code folding across instantiations).
2. **Definer census** (evidence/SYMEQ_owners.txt, deflink -s in evidence/LINK.txt). The four map<unsigned long, CUIState> symbols the
   unit gains are NOT new to the build (DEF20's census missed it; full census with catalog flags in runs/me1/evidence/CENSUS.tsv): the landed 0x0041E6D3 (CManager::Action, /Os, links before every
   CComponent object) defines all four and 0x0053CB9B three, symeq-identical to the runs/me1 + me2 owners (/Os, EQ retail): _M_erase
   a87b062ae9ae (45), clear 8aa65578a0f3 (41), ~_Rb_tree 41508bf8b706 (23), map() 434fa44a3212 (25). The cc objects' copies are /O2
   (_M_erase 4e268a88c180 51, clear 51, ~_Rb_tree 66, map() 54). All definers are COMDAT selection 2 (pick-any), same mangled names.
3. **A real VC7.1 link in retail object order picks the /Os copy** (evidence/LINK.txt; gen/linkord.sh: link.exe 3077 /dll /noentry
   /nodefaultlib /force:unresolved /opt:noref /opt:noicf /map, objects passed explicitly in order; gen/kept.py reads t.map and
   disassembles the kept body): order {0x0042A1B6, 0x0042ABE1, 0x0042B755, 0x0042BF35, 0x00532D90, 0x005334A0, 0x00533720} keeps the
   owners' copies (45 / 41 / 23 / 25 bytes, `push [esi+0Ch]` form); the reversed order (control) keeps the CComponent objects' /O2
   copies (51 / 51 / 66 / 54). 0 LNK2005.
4. **Post-land pk** (evidence/pk_post_*.tsv, FABLE_ROOT = a sandbox with me1 + me2 + cc's tables applied; pk_pre_* = worktree tables):
   0x00532D90 7 NEQ (1 leaf-referenced: _M_erase), 0x005334A0 / 0x00533720 11 NEQ each (9 with the worktree tables: their non-leaf `_M_erase` copy is now bound through
   runs/me1's self, and the runs/me2 add binds the gained `_Rb_tree(comp, alloc)` copy to 0x0042B72B; the dtor's 7 are unchanged).
   The leaf-referenced NEQ that remains is the dtor's 51-byte `_M_erase` (DEBT line for 0x0042A1B6): the linked image keeps the
   45-byte /Os definer (part 3). 11 distinct NEQ copies, one DEBT line each in DEBT.tsv with its owner row and its
   EQ definers in the build. Six are DEF20's NF532-4 waiver copies (symeq-identical to copies landed rows already emit).

EXPECTED_MOVES (measured after runs/me1 + me2 with this run's relabel-free tables + TABLE_CHANGES + HAND lines): 0x0042A1B6
split_unknown -> agree_std; 0x0052F340 new -> agree_pdb. The three rows stay agree_pdb.
