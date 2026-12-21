// Leaf: ?ForwardToMemberVirtual_00c21e90@C@@QAEXXZ
// Name: ForwardToMemberVirtual_00c21e90 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ForwardToMemberVirtual) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Op@C@@QAEXXZ was a shared catalog label, also
//   defined at 0x00C21EA0. Callers resolve through the alias table: they keep their spelling (?Add@CPlayerList@@QAEXPAUCPhysicalPlayer@@@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token C is a pre-existing stand-in, kept because renaming it would move other symbols.
#include "rebuild_abi.h"
struct V { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); };
struct C { char p[0x228]; V s228; void ForwardToMemberVirtual_00c21e90(); };
void C::ForwardToMemberVirtual_00c21e90(){ this->s228.s9(); }