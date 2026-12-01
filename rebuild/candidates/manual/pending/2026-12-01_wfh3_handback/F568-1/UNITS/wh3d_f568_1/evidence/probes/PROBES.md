# Probes (WH3D, F568-1; budget ONE, hard: RWH2C-1)
Base: WH2C's P3 form (six add-only header hunks, re-applied onto the CURRENT headers: all six repo headers were unchanged since WH2C's base,
sha1s in evidence/header_base_sha1.txt; the patched files are byte-identical to WH2C's HEADERS/).

- Probe 1 of 1 (work/probe, then the vland grade of the same source): the row adds ONE line,
  `#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27` (the repo's 0x004292C0 size-owner `_Rb_global<bool>::_M_increment` block in
  stlport/fable_map.h, an explicit specialization under optimize("s", on) / optimize("", on), tagged there "Fidelity: scaffolding, not retail").
  - pk_all --leaf --tsv --merge-anon --fold-eg --addrs (evidence/pk/addrs.tsv): 11 EQ, 0 NEQ, 62 NOADDR (all leafref n / reach n).
    `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` reads **EQ at 0x004292C0, 44 v 44** (was NEQ 54 v 44).
    The four instances (0x00739030 / 0x00739140 / 0x00739250 / 0x00739360, 262 v 262, leafref y), GetSubDef<T> x4 (0x007380D0 / 0x007381F0 /
    0x007382B0 / 0x00738370, 182 v 182), lower_bound 0x00738D10 (44 v 44) and `??9_Rb_tree_base_iterator` 0x0041C830 (22 v 22) stay EQ.
  - .drectve EQUAL to HEAD (`/DEFAULTLIB:"LIBC" /DEFAULTLIB:"OLDNAMES"` each side).
  - vland --recheck-landed (repo vland.py, overlay on the new side only): HEAD and new, non-strict and strict: RELOCATION_MATCH PASS, 0 WARN.
    The vland-graded new object is instruction- and symbol-identical to the probe object (work/probe_v_graded.txt: leaf raw-equal, no DEF / UNDEF diff).
  Result: PASS. No other source form was compiled.
- Test-only edit after the probe (not a second probe): tests/00734320_test.cpp renames WH1A's model classes (CTCCombat, the four
  CCombatAbilityBlock*AttackDef) to test-only names (CombatModel, UnarmedBlockTag ...), so the test redefines no shared-header class
  (name_gate SHARED_HEADER_AVAILABLE (test) x5). rows/00734320.cpp unchanged: sha1 edc79ed7aec36d4a146385940d08b8aa574f8b64 before and after.
  Regrade (work/pay2, overlay): vland new ns and st RELOCATION_MATCH PASS, 0 WARN; the new objects are SYMS_EQUAL / SECTIONS_EQUAL to the
  first graded objects (objeq.sh, obj/objeq_testrename_v_first.txt), so pk / link / callee evidence stands; name_gate new: NAME_GATE PASS.
