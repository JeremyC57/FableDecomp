// Leaf: ?ForwardToGlobalVirtual_00c16680@@YIXPAUT@@@Z
// Name: ForwardToGlobalVirtual_00c16680 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ForwardToGlobalVirtual) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Dtor@@YIXPAUT@@@Z was a shared catalog label, also
//   defined at 0x00C16670. Callers resolve through the alias table: they keep their spelling (?PoolFree@@YIXPAX@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
struct T; struct Mgr { virtual void d0();virtual void d1(); virtual void Unreg(T*); };
extern Mgr* g_mgr;
void __fastcall ForwardToGlobalVirtual_00c16680(T* self){ g_mgr->Unreg(self); }