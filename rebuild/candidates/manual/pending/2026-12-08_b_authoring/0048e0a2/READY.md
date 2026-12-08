# 0x0048E0A2 CSubtitleRenderer::DrawBox -- READY, held for an owner ruling (2026-12-08)

The leaf is RELOCATION_MATCH (25 grades; strict vland PASS, no WARN; two measured `// Bracket:` lines under the 2026-11-19 rule).
Lane source: /opt/fable_lane/w22/b1208/0048e0a2/0048e0a2.cpp (= v/r28.cpp), payload.json + oracle.tsv written.

Why held: the pick-any copy of the box-sprite constructor 0x0041BEB0, which the leaf calls, equals retail only with the existing opt-in
FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_BOX_OWNER_SPEED_PASS26. That block ends with `optimize("", on)`. The row also needs the subtitle_renderer
TU's `#pragma optimize("s", on)` ahead of the includes, because the in-class position constructor 0x00493AC2 is a size copy, so r28 sets it
at the row head AND re-issues it right after engine/CEnginePrimitive2DSprite.h. Comparing COMDAT by COMDAT with r23 (row-head pragma
only), only the box constructor changes (149 -> 171 bytes, now EQ). The 2026-11-20 size-pragma rule says a row using such a block "must not
carry a row-head optimize pragma before its include of the header". r28 keeps the rule's purpose (nothing is silently reset) but not its
wording, and no landed user of the opt-in has this shape (0x00650C1D has no row-head pragma).
Not covered by the 2026-11-24 debt path either: r28 is a copy-EQ text that keeps the leaf, so a fix exists.

Question: (1) accept r28 as written (pragma before the include, re-issued after it), or (2) require the rule-conformant form: the size
pragma only after the includes, plus a new opt-in that size-wraps the position constructor 0x00493AC2 out of class (not built yet).
Fallback r23 (RELOCATION_MATCH, NEQ 0x0041BEB0 copy) would stay held.
Also to check: the landed DrawButtonGraphics 0x0048E78E uses the same box-ctor body under a row-head size pragma only, so its object
probably carries the same NEQ 0x0041BEB0 copy (not measured).
