// Leaf: ?GetKeyCamera@CTCCameraPointScriptedSpline@@QBEJM@Z
// CTCCameraPointScriptedSpline::GetKeyCamera(float t) -- map a spline parameter in [0,1] to a key camera index (the last one for t >= 1)
//
// Retail 0x0075CFE0, 101 bytes (`ret 4`). Callee: _ftol @ 0x00BFEA70. Constants 0x0122DED8 (1.0f),
// 0x0122DCB4 (4294967296.0f, the unsigned-to-float fix-up).
// Layout: KeyCameras (STLport vector of 0x38-byte CKeyCamera) at +0x68 {first, last, end}, as in
// the landed InitialiseSpline 0x0075D050.
// an unsigned size_type, so `(size() - 1) * t` converts through `fild` plus the 2^32 fix-up; each arm
// recomputes size(). `t >= 1.0f` gives `fcomp ; test ah,1 ; jne`.
// TU: VC7.1 emits ?GetKeyCamera@CTCCameraPointScriptedSpline@@QBEJM@Z as a pick-any COMDAT in the landed row 0x0075D580 (CTCCameraPointScriptedSpline_UpdateCameraParams_0075d580.cpp), whose own TU
//   defines the body in place as `inline`; included below with no code of its own (the 0x004FB310 precedent). Owner rule 3
//   (2026-12-18, strong local copies) in its tested in-place form; the owner described the header-body form. Option S: one
//   retail compiland.
#include "../src/compiled/00/75/CTCCameraPointScriptedSpline_UpdateCameraParams_0075d580.cpp"
