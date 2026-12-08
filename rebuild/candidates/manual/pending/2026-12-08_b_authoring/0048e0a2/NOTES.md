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
