// Leaf: ?GetMemberIfSet_00c62780@@YIPAXPAUS@@@Z
// Name: GetMemberIfSet_00c62780 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (GetMemberIfSet) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?DrawGetWorldMap@@YIPAXPAUS@@@Z was a shared catalog label, also
//   defined at 0x00C628C0. Callers resolve through the alias table: they keep their spelling (?GetPosition@CPKDecompressedStream@@QAEJXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   Rejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): no PDB / map name and no binder spelling in a PDB set or STLport: cheaper edit. Evidence seen: real name possible ?DrawGetWorldMap@CEditWorld@@MBEPBVCIDrawWorldMap@@XZ on ?DrawGetWorldMap@@YIPAXPAUS@@@Z.
struct S { char pad[4]; void* f4; void* f8; };
void* __fastcall GetMemberIfSet_00c62780(S* self){ if(!self->f4) return (void*)-1; return self->f8; }