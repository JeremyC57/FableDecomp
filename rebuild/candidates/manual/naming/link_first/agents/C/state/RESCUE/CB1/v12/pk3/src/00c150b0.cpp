// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ??_GCResourceRegistry@@QAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ?ScalarDeletingDestructor_00c150b0@T@@QAEPAXI@Z.
// Name: ScalarDeletingDestructor_00c150b0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   Deleting destructor; no reference found by gtable.py; class not determinable.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
class CResourceRegistry { public:
    ~CResourceRegistry();                       // out of line in Fable.exe: 0x00C2A9B0
};
void DeleteCResourceRegistry(CResourceRegistry* object)
{
    delete object;
}
