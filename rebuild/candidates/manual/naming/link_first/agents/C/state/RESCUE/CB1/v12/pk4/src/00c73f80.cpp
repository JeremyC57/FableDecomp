// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ??_GCTestToneAudioStream@@UAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ?ScalarDeletingDestructor_00c73f80@T@@QAEPAXI@Z.
// Name: ScalarDeletingDestructor_00c73f80 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   Deleting destructor held only by the RTTI-less vftable at 0x012BF014 (slot 0); the table's landed class name CTestToneAudioStream is itself descriptive, so it is not name evidence; class not determinable.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
class CTestToneAudioStream { public:
    CTestToneAudioStream();
    virtual ~CTestToneAudioStream();                       // out of line in Fable.exe
};
CTestToneAudioStream::CTestToneAudioStream()                                   // stores the class table, so VC7.1 writes the deleting destructor of its slot
{
}
