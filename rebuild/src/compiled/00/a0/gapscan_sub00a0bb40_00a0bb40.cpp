// Leaf: @DeleteIfSet_00a0bb40@4
// Name: DeleteIfSet_00a0bb40 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (DeleteIfSet) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self @DeleteIfSet@4 was a shared catalog label, also
//   defined at 0x0044AC20, 0x00991E10. Callers resolve through the alias table: they keep their spelling (?Destroy_00a0bb40@@YIXPAX@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
// Null-guarded virtual destroy (vtable slot 0, flag arg 1).
// __fastcall pointer=ecx; the callee is the object's own slot 0.
struct Obj { virtual void Destroy(int flags); };
extern "C" void __fastcall DeleteIfSet_00a0bb40(Obj* p) { if (p) p->Destroy(1); }