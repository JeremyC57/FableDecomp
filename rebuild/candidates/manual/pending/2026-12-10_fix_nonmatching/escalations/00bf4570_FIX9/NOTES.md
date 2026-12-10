# agent FIX9 notes (2026-12-10)
Base: wt_BEH69 = main f140c088f9. Tools copied from agentFIX8/tools (paths -> agentFIX9). New: tools/lp.py (local probe: cc.sh compile +
retail-vs-built side file + hds hunk counts; NOT a grade), tools/rdis.py (retail disassembly, evidence only).
$A/HDR = FIX8's three opt-in headers; engine/CEngineLandscapeRenderer.h REBASED on the worktree version (FIX8's copy predates FIX7/FAB2's
BACKGROUND_SHADERS block, so it would have dropped it).
## 0x00BF4570
- local probe of FIX8's best (b0 = rows/00bf4570.cpp) reproduces g6 hunk counts (43 MS / 31 nomask); b1 = f8 (l2) reproduces g7 (40).
- crm init moved before SetAlphaBlendEnable (b2) fixes the loop roles; LightCount in cases 5,4,3,1 (b3) fixes the switch registers; b4 = b3 +
  direct ForegroundCanDraw + FableWin assert condition (identical bytes). Local score 10 = capture block 0xBF45A0 + pad 0xBF48FE.
- g1 (QLEN=4880 qg.sh b4): DIFFER(4896v4880), hds MS 15 hunks (FIX8 g6: 43).
- Capture probes (all local): ~13 StartCaptureBlock spellings incl. FableWin dead ASSERTSZ pair (lib_render_state_manager_inline.hpp 93/99),
  standalone scoped block (FableWin ??0/??1 0x018B1C40/0x018B1DF0), cross of hv3/hv8 x b0/b2/b4: never both RMWs fused, never direct mov bl.
  Minimal TUs: capture + call-result branch + later work splits. Control: landed RenderRain 0x00B54890 compiles to retail mnemonics (fused,
  lea ecx form); its body cut to capture/branch/call SPLITS -> fusion is a whole-function property. Ego_r 0x00A39260 also fused + direct bl.
- Run: runs/ESCALATE_00bf4570 (README, ESCALATE.md, RESULTS ESCALATE, rows/orig/HEADERS/TABLE_CHANGES 12 adds/REBOUNDS/evidence).
  Row gained // Leaf + // Retail-asm lines (purity HEAD genuine -> new retail_asm; without the line it read naked_asm).
- 0x00BE6F70: g2 with HEADERS overlay RELOCATION_MATCH, g3 control RELOCATION_MATCH (q.py non-strict).
- Grades used: 3 of 43. Verified: g1..g3, purity, byte identity of row edits, binding presence. Inferred: the whole-function cause of the
  capture split; that RN-FIX9-1/2 may be artefacts of it; vland strict for 0x00BE6F70 not run.
