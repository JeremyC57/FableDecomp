# 0x00651273 NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar::DrawAt -- OPEN (B12B 2026-12-08, 1 grade): DIFFER(1681v1681)

Name: ?DrawAt@CQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@UAEMABVC2DVector@@ABVCEnginePrimitivePrepareInfo@@@Z in three
PDB name sets: egor_pdb_names.tsv, fablewin_pdb_names.tsv (0x020F06E5) and the Ego_d carved proc (2772 B).
labels_landing_2026-11-10m.tsv already names 0x00651273 DrawAt, so "vfunc_0" is only a stale row label (NAME_FIXES.tsv).
Vtable: .rdata 0x0125A46C, the same slot as the landed sibling DrawAt rows (0x0125A458 / 4F0 / 504 / 518, 0x14-byte tables, slot +0xC).
Locals: FableWin.pdb proc (carved with tools/carve.py, 2772 B). These are exactly the names AUTH25's p4 uses: left_graphic_height, inner_pos,
left_graphic_width, left_bar_sprite, left_box, value_as_percentage, graphic_bank, height, inner_bar_width, inner_box, inner_bar_sprite,
draw_pos, left_pos, middle_bar_sprite, middle_box, interp_colour, right_bar_sprite, gui_def, inner_width, middle_pos, right_box,
{sprite_width, sprite_height, sprite_pos, left_sprite}, {graphic2 {sprite_width, right_sprite, sprite_height, sprite_pos}}.

Best: v/a2b.cpp (graded, `--flags /Os`, no overlay). Ported from AUTH25's p4
(rebuild/candidates/manual/pending/2026-11-22_auth25_stopped/00651273/p4_00651273.cpp, DIFFER(1681v1681)):
 - the row-head `#pragma optimize("s",on)` is replaced by the /Os flag the Codex record names. The repo's C2DBOXF_GETTRPOS_PASS30
   block ends with optimize("",on), and EXTRA_RULES forbids a row-head optimize pragma before such a header;
 - AUTH25's overlay C2DBOXF_TRPOS is replaced by the repo's C2DBOXF_GETTRPOS_PASS30 (same body);
 - C2DBOXF_EXTENTS_BODY_PASS26 (FableWin 0x018B13C0 ctor body, as landed 0x0064E2CC uses);
 - FableWin's sprite_pos statements in the fishing arm: `C2DVector sprite_pos(inner_pos.X, ..)` then
   `sprite_pos.X = (float)(long)(value_as_percentage * inner_bar_width + sprite_pos.X)` (FableWin 0x020F10B3..0x020F10EA).
Residue: one x87 operand order at 0x0065186A. Retail has `fld [ebp+3Ch] (the product value_as_percentage*inner_bar_width) ; fadd [ebp+44h]
(inner_pos.X)`; ours loads them the other way round. Every other byte, displacements included, is equal (copydiff 4 lines).
Compile-only probes, each giving the same single residue:
 - the sum spelled X + product (a1), product + X (p4), or the FableWin form (a2);
 - the inner_box extents product in either order (a3, a4);
 - the box ctor body opt-in (a0b, a2b).
Also: /O1 /Oy- (the CounterList sibling's flags) gives 1682 B / 879 lines, so it is not this row's mode.
The order does not follow the source operand order. It looks like the c2 operand-ordering kind of residue
(compare 0x00F1EED0's SIB). FableWin divides by a double constant (`fdiv qword` at 0x020F1085, sprite_height / 3.0). Retail and a2b multiply by float
0x3EAAAAAB (p4's `* (1.0f / 3.0f)`).
Open for the lander: the /Os flag versus a row-head optimize("s") pragma. The siblings 0x006507D5 / 0x006509F8 / 0x00650E98 use the
pragma, but this row needs the repo's C2DBOXF_GETTRPOS_PASS30, whose block ends with optimize("",on).
Not tried:
 - a whole-function statement and declaration order check against FableWin (fw.txt: first write per carved BPREL slot, call sequence,
   whether the Graphic > 0 block is two-step like the fishing arm);
 - a symbol-count probe (lk/leaf.sh).
STATE: ended on context (1 of 50 grades used). Not a terminal state.

## Run 2 (B12B, 2026-12-08) -- operand keys measured (still 1 grade)
- Kit set up in $W/tools/{sched,il} (copies of hand3c sched + 2026-11-20_c2_symbol_order tools_il; dump2/symlog paths fixed;
  fadd.py new: float tuples with operand keys). Run: cd tools/sched; host.py ../il/dump2.py <src> out.json '{"flags":["/Os"]}'.
- The residue fadd (IL tuple 433, opc 0x278) has operands A = key 0x14180 = field symbol #524 "field of _inner_pos"
  (inner_pos.X, slot [ebp+44h]) and B = key 0x100C0 = temporary #3 (the CSE of value_as_percentage*inner_bar_width,
  slot [ebp+3Ch]). Descending key sort puts A first = ours. Retail loads B first, so in retail B's key must exceed A's
  (a temporary numbered > 262, or A numbered < 6) -- or the order was fixed while the product was still a mul node.
  A 32-block symbol-count shift (GOTCHAS 466 lever) cannot bridge a #3 v #524 gap, so the lever is WHEN/HOW the product
  becomes a leaf (CSE with inner_box's extent product), not the pool count.
- FableWin locals (carve): value_as_percentage -0x170, inner_bar_width -0x164; FableWin computes inner_box with
  `value_as_percentage * inner_bar_width` (0x020F0D67) and the arm with the same order + sprite_pos.X (0x020F10C7).
- STATE (run 2): left open at 1 grade; next: dump the canonicaliser (0x1075CC68) keys for the statement to see whether the
  product is a node or a leaf there (tools_c1harness / wp.py), then look for the spelling that keeps it a node.
