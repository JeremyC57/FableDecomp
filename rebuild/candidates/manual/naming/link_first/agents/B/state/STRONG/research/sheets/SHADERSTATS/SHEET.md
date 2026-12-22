# SHADERSTATS: `anonymous namespace'::CShaderStats, one compile unit of five rows

## Names
- 0098dd10 ??0CShaderStats@?A0x9e483253@@QAE@XZ (right at HEAD). Sources: Ego_r.pdb ??0CShaderStats@?A0x9e483253@@QAE@XZ; vtable 0x0129A078 has RTTI .?AVCShaderStats@?A0x2365ad56@@.
- 0098dd90 ??1CShaderStats@?A0x9e483253@@UAE@XZ (right at HEAD). Sources: the same class; The destructor is implicit: Ego_r.pdb and FableWin.pdb both flag it COMPGEN (type records, read) and retail stores no vftable of its own. Owner rule of 2026-12-19, landed form 0x004E13DF.

## Rows to edit (5; symbols and opt-ins: rows.tsv)
- 0098dd10 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SHADERSTATS/src/0098dd10.cpp): becomes the owner of the unit: std::map from stlport/fable_map.h in place of the row-local map, no declared destructor, NoneStr no longer const (its row 01223cc0 defines it non-const), and the file-static object ShaderStats in place of the KeepShaderStats helper.
- 0098dd90 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SHADERSTATS/src/0098dd90.cpp): thin row of the owner.
- 0098de70 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SHADERSTATS/src/0098de70.cpp): thin row of the owner; the stand-in free function goes.
- 01223ce0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SHADERSTATS/src/01223ce0.cpp): thin row of the owner: the initializer of ShaderStats is that file's _$E1.
- 0122a4b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SHADERSTATS/src/0122a4b0.cpp): thin row of the owner: the atexit destructor of ShaderStats is that file's _$E2.

## Settled: do not decide again
- Which rows form the unit: 0098dd10 (owner), 0098dd90, 0098de70, 01223ce0, 0122a4b0. 01223cc0 (the initializer of NoneStr) stays its own row: it already defines NoneStr as the PDB spells it, and a second static in the owner would renumber _$E1 / _$E2.
- A hash written here (?A0x9e483253) is the PDB one; tables take the hash of each compiled object. Each thin row compiles under its own file name, so its hash differs from the owner's; that is normal for this form (B_GETEVENT_1).
- Keep the row flags as they are; no optimize pragma. The two map destructors expand in place in 0098dd90 and call _M_erase 0098d120, so _M_erase stays declared only.
- 0098d120, 0098d910 and 0098dbe0 (the tree members, stand-in CRetailTree_erase0098d120) belong to the tree family that ruling RC1 lists; do not touch them. The unit binds 0098d120 under the std::_Rb_tree spelling; add that binding line if the table has none.
- Main must agree to 0098de70 first: a ??_G row made thin is the gthin shape, not approved in general (EXTRA_RULES). Here no other form exists that keeps one definition of a file-local class: the unit is the vptr-storing one (constructor and object), which the RTTI rule for deleting destructors asks for. The other four rows do not depend on it.
- This is one of the first Option S kits: a look by A/main before it lands.

## Read or inferred
- Read: all six rows, both PDBs (class, object, COMPGEN flag), the retail disassembly of 0098dd90, 0098de70 and 01223ce0.
- Inferred: that the shared map constructor and destructor give the same store order as the row-local copy (the text of clear() and of the base constructor is the same).

STATUS: NEEDS RULING (may 0098de70 be a thin ??_G row of its own unit? Recommendation: yes, for this file-local class only; the other four rows are READY TO TRY without it, 0098de70 then keeps its HEAD text)
