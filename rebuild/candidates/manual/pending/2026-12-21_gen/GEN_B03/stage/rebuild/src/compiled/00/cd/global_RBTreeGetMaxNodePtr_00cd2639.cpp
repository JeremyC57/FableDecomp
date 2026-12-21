#pragma optimize("s",on)
// Leaf: ?Decrement_00cd2639@@YIPAPAXPAPAX@Z
// Name: Decrement_00cd2639 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Decrement) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
extern void* __cdecl RBTree__GetMaxNode(void* node);
void** __fastcall Decrement_00cd2639(void** iterator){*iterator=RBTree__GetMaxNode(*iterator);return iterator;}