// Free-function forwarder: VC7.1 tail-calls its one callee (`jmp rel32`)
// Leaf: _ForwardCall_00616870
// Retail: Fable.exe (TLC, VC7.1) @ 0x00616870, 5 bytes, no arguments.
// Name: ForwardCall_00616870 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was insufficient naming
//   evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes <stem>_<address>; the stem (ForwardCall) says what
//   the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it. The old self was a shared catalog label (the
//   bare word Forward), which many other addresses also define. Nothing calls it.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in _Forward.
extern "C" void ForwardTarget_00615420();
extern "C" void ForwardCall_00616870() { ForwardTarget_00615420(); }
