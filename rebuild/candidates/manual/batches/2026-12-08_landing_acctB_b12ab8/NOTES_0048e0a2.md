# 0048e0a2 CSubtitleRenderer::DrawBox -- RUN 8 (B12B): MATCHED, RELOCATION_MATCH (1772), 25 grades total (15 this run); final = v/r28.cpp body-equal; 0048e0a2.cpp
What made it match (symptom -> source form):
- ML/MR/BL/BM/BR forms -> FableWin statement order and spellings (h72 -> h38): ml_width read before ml_height/ml_pos; mr_coord_x =
  tl_pos.X+width-mr_width and bm_coord_y = tl_pos.Y+height-bm_height as named locals (FableWin S_BPREL32 names, -0x160/-0x1E8); MR guarded by
  ml_height (FableWin fld [ebp-1DCh] 0x01A65A26); bl_pos.Y = tl_pos.Y+tl_height+ml_height (retail CSEs TLY+tl_height into [ebp+34h]); br_pos inline.
- back-section push/x87 interleave (0x0048E6F6..) -> bracketed products `w-(tl_width*2.0f)` / `h-(tl_height*2.0f)` (h38 -> h30).
- TLY' kept on x87 (fst) v retail fstp + `fsub [ebp+3Ch]`, and the text_box / uv-temp slot swap (packer tie: both density 1375, traced
  with pk/phook.py, pk/slots.py) -> `(text_box.GetWidth())` and `(text_box.GetHeight())` bracketed: RELOCATION_MATCH. GetHeight bracket
  alone h2, offset product bracketed h30; tl_pos before the height (r14/r15) fixes TLY but spills BRY (and contradicts FableWin's order).
- Pick-any: under the size pragma the box-sprite ctor copy 0x0041BEB0 differs (ebp frame, out-of-line C2DBoxF copy); BOX_OWNER_SPEED_PASS26
  fixes it, but its optimize("", on) reset then needs the size pragma re-issued after the includes, and the in-class position ctor
  0x00493AC2 (a size copy) needs the pragma before the includes too (r25: pragma after only -> 0x00493AC2 NEQ 171 v 153). r27: both, 4/4 EQ.
Coordinator: the size-pragma scaffolding rule (2026-11-20) says a row using such a block "must not carry a row-head optimize pragma before
  its include of the header"; this row carries one before AND one after (the row body compiles under the after one; the before one only
  keeps the in-class position ctor a size copy). Decide whether that is acceptable. The landed sibling DrawButtonGraphics 0x0048E78E uses the
  same BOX_CTOR_BODY under a row-head size pragma only, so its object likely carries the NEQ 0x0041BEB0 copy (not checked).
- r28 (final): the re-issued size pragma sits directly after CEnginePrimitive2DSprite.h; object v r23 COMDAT by COMDAT: only the box-sprite
  ctor differs (149 -> 171, now EQ) -- size-pragma condition 1 measured. Rule-clean alternative for the coordinator (not built): r25 shape
  (no row-head pragma before the includes) plus an additive opt-in that size-wraps the position ctor 0x00493AC2 out of class. Fallback if
  neither form is accepted: v/r23.cpp (row-head pragma only; RELOCATION_MATCH, but 0x0041BEB0 NEQ, leaf-referenced -> held).
- Second pick-any checker: $S/w22/b24c/0070d940/c9/pk.py is hard-coded to row 0x0070D940's copies; substituted a reloc_bindings lookup of
  every emitted COMDAT (emitted.txt): only the four bound ones above have retail addresses, all EQ.
- EXTRA_RULES checked: no Inferred statement, no inline_depth (no Revisit line), no strong duplicate definition (R3), no header overlay.
- NAME_FIXES.tsv (run 7): landed caller 0x00643EB2 binds 0x0048E0A2 as a made-up free function ?DrawBox@@YIX... over CRetailHandleVector.
- Grade-log note: run-8 grades r13..r17 were first logged in v/ATTEMPTS.log (W not exported); moved into ATTEMPTS.log.

# 0048e0a2 CSubtitleRenderer::DrawBox -- RUN 7 (B12B) END: working, best DIFFER(1779v1772) h72 (v/r11.cpp = differ/0048e0a2.cpp), 10 grades
- r10/r11 (the move): FableWin's `C2DVector tl_pos = text_box.GetTLPos();` named local after GetWidth/GetHeight and its three
  C2DVector operator+ positions (tr_pos = tl_pos + C2DVector(tl_width+tm_width,0); ml_pos = tl_pos + C2DVector(0,tl_height); back TL =
  tl_pos + C2DVector(tl_width,tl_height)), FableWin ??HC2DVector at 0x01A656F8 / 0x01A6588E / 0x01A65ED8, tl_pos at [ebp-0E8h]: frame
  0x2c4 = retail, every sprite slot = retail, hunks 117 -> 72 (r11 = r10 with later TLX/TLY reads through tl_pos, FableWin reads).
- r12 (r11 + C2DBOXF_EXTENT_NAMED): no change. r7 (height before width) contradicted FableWin and retail; not a base.
- Residue r11: the text_box copy sits at [ebp+30h] (retail [ebp+38h], the two uv C2DVector(0,0) temporaries above it in ours, below in
  retail); TLY' kept on the FPU stack (fst) where retail does fstp + `mov eax,[ebp+3Ch]` for tl_pos.Y and `fsub [ebp+3Ch]` for the height;
  height at [ebp+0Ch] v retail [ebp+8]; then per-section slot / register details (TR 0x0048E35D, ML 0x0048E3BB, BM 0x0048E5A2..,
  back 0x0048E6E9..). Next: FableWin's text_box is built by the out-of-line copy ctor (??0C2DBoxF, push [ebp+8]) right after
  PeekGraphicBank and `offset` is a named float local ([ebp-1E4h]); try the copy as `C2DBoxF text_box(original_text_box);` and the
  uv vectors as named locals / the header's default arguments, then the offset expression form (FableWin fmul/fdiv/fmul doubles).

# 0048e0a2 CSubtitleRenderer::DrawBox -- RUN 7 (B12B): working, best DIFFER(1752v1772) h117 (v/r7.cpp = differ/0048e0a2.cpp), 7 grades
Name: ?DrawBox@CSubtitleRenderer@@SIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@VCEnginePrimitiveHandle@@..@@ABVC2DBoxF@@W4EEngine2DLayer@@@Z
  (FableWin.pdb 0x01A652F6 + Ego_r.pdb 0x0049713F; static __fastcall member, declared in engine/CSubtitleRenderer.h under
  CSUBTITLERENDERER_EMBEDDED > SUBTITLE_TEXT_DRAW_PASS29 > SUBTITLE_DRAW_PREPARE_PASS30 > SUBTITLE_DRAW_TEXT_BOX_PASS30). NAME_FIXES.tsv:
  the landed caller 0x00643EB2 binds 0x0048E0A2 as a made-up free function over a local CRetailHandleVector.
Lessons: the TU is the subtitle_renderer TU: `#pragma optimize("s", on)` under stock flags, biased frame (as the landed DrawButtonGraphics
  0x0048E78E, whose shared-header define/include set r1 copies); operand order of float adds is canonicalised by VC7.1 (r5 = r4).
Run 7:
- r1/r2 SRC_FAIL (decl guards), r3 = draft rebased on shared headers: DIFFER(1760v1772) h138 (the recorded codex-context grade was 1760).
- r4: width/height before the TL sprite, its position as the GetTLPos() temporary (FableWin order: GetWidth, GetHeight, GetTLPos):
  1757 h120. r5 (retail fld/fadd operand order) = r4. r6 (tl_pos named after width/height) 1757 h121. r7 (height declared before
  width) 1752 h117 = best by hunks.
Residue (r4..r7): frame 0x2b8 v retail 0x2c4. Retail has three more dwords below width/height: [ebp-8..-4] = the GetTLPos temporary
  (later reused for br_height), [ebp] = the CSE `TLX + tl_width` (fst at 0x0048E215, reused by BM 0x0048E5A2 and back 0x0048E708),
  [ebp+4] width, [ebp+8] height; ours puts the temporary at [ebp+4..8] (overlapping) and width/height at +0x10/+0xc, so every sprite
  slot sits 0xC higher (ours -0x50.., retail -0x5c..; ML / MR / back share one slot in both). Also: retail keeps TLY' via fstp and
  re-reads it for the height (`fsub [ebp+3Ch]`), ours keeps it on the FPU stack; BR and back push their zero words through ebx
  (`xor ebx,ebx`, 0x0048E6xx). Structure, calls, branches and handle indices already equal retail (9 sprites: TL pos, TM box, TR pos,
  ML box if ml_height>0, MR box if >0, BL pos, BM box, BR pos, back box if >0, layer+1).
- r8 (r7) / r9 (r4) + C2DBOXF_EXTENT_NAMED: no change (1752 h117 / 1757 h120): the named-local GetWidth/GetHeight is not the lever.
Next: find what makes c2 keep the temporary, width/height and the CSE apart (candidates: GetTLPos's inline form in C2DBoxF.h
  CORNERPOS -- a by-value return through a named local `C2DVector pos(TLX,TLY); return pos;` would add a slot; C2DBoxF EXTENT_NAMED
  for GetWidth/GetHeight (`float width=BRX-TLX; return width;`, FableWin 13i/30b) -- the next two probes.
