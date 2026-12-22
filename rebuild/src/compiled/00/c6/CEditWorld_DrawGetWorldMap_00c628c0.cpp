// Leaf: ?GetMemberIfSet_00c628c0@@YIPAXPAUS@@@Z
// Name: GetMemberIfSet_00c628c0 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetMemberIfSet) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?DrawGetWorldMap@@YIPAXPAUS@@@Z was a shared catalog label, also
//   defined at 0x00C62780. Callers resolve through the alias table: they keep their spelling (?GetUserData@CPKDecompressedStream@@QAEJXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   Rejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): no PDB / map name and no binder spelling in a PDB set or STLport: cheaper edit. Evidence seen: real name possible ?DrawGetWorldMap@CEditWorld@@MBEPBVCIDrawWorldMap@@XZ on ?DrawGetWorldMap@@YIPAXPAUS@@@Z.
struct S { char pad[4]; void* f4; char pad2[4]; void* f0c; };
void* __fastcall GetMemberIfSet_00c628c0(S* self){ if(!self->f4) return 0; return self->f0c; }