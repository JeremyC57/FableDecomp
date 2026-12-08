# Landing 2026-12-08 (Account B), B12A run 8 + B12B runs 8-9: four rows

All RELOCATION_MATCH + test PASS, strict headers; pick-any checked on each row.

**0x0048E0A2 CSubtitleRenderer::DrawBox** (B12B run 8, 25 grades). Name from FableWin 0x01A652F6 + Ego_r 0x0049713F. FableWin statement
forms for the lower sections and named locals; two measured `// Bracket:` lines (2026-11-19 rule). The box-sprite constructor copy
0x0041BEB0 (leaf-called) equals retail through FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_BOX_OWNER_SPEED_PASS26; the row's size pragma sits at the
row head (the in-class position constructor 0x00493AC2 is a size copy) and is re-issued after the header. Owner ruling 2026-12-08: this form
lands (recorded in EXTRA_RULES). All four leaf-referenced copies EQ.

**0x00645853 NPlayerGui::CStatBar::DrawStatBox** (B12B run 9, 5 grades). Protected static __fastcall (`KIX`, FableWin 0x02100D3B + Ego_r
0x00688240). FableWin's statement list and S_BPREL32 locals, float literals, `optimize("s", on)` placed after C2DBoxF.h /
CEnginePrimitive2DSprite.h (2026-11-20 clause respected). Opt-ins: engine/NPlayerGui_CStatBar.h FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAWSTATBOX,
engine/CPlayerGui.h FABLE_RETAIL_CPLAYERGUI_PEEKFONTBANK. Every copy with a retail address EQ.

**0x00E5E5A0 CV_BodyGuardScript::MakeHenchmanPerformIdleComment** (B12B run 9, 5 grades). FableWin's for-scope macro on both loops
(`// Loop form:`), and FableWin's ending (`return true` in the idle branch, `return false` at the end; the old draft returned true while
the idle timer still ran). 7 leaf-referenced copies EQ; ??8?$CBasicString@D@@QBE_NPBD@Z 0x004115A0 differs, not leaf-referenced, bound at
HEAD: debt (`// Pick-any:` line). Keeps row-local inline bodies (CTimer, CCounter, CScriptThing) as many landed NScript rows do.

**0x00ACCBF0 QuadricOptimiserInternals::COptimisedPrimitive::PerformSubContraction** (B12A run 8, 8 grades, flag /Gr as the same-TU
Initialise row; stock flags also match). The compiler-generated CContractionReference::operator= (FableWin TPI: `public
compiler-generated`) left implicit; FableWin's locals, scopes and for-scope macro (byte-required); the same-TU Normalise / IsNonZero
opt-ins of DetectFoldOver. Same-TU strong copies of 0x00AC6E80 CQuadric::operator+= and 0x00AC6F50 COptimisedFace::RemapIndex
(GOTCHAS nf96a form, `// Fidelity:` lines); without them DIFFER(1268v1264), so under R3 step 3 they are booked as debt (`// Debt (R3 ...)`)
until those rows move onto the shared Quadric headers and form an Option S unit. Pick-any 12 EQ / 0 NEQ (17 EQ following every reachable
copy). Opt-ins: engine/QuadricOptimiserTypes.h and engine/COptimisedPrimitive.h, family FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION (the
replaced PairContractions byte array stays under #else). Two RELOC_NAME warnings (0x00AC7FC0, 0x00AD4A00) are placeholder labels; six
name fixes and the 0x00AD2580 folded-find split are queued (NAME_FIXES_QUEUE acctB_b12ab8).
