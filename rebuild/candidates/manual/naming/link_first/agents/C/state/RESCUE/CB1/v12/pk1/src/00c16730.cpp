// Leaf: ??_GCDefaultAllocator@@UAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ?ScalarDeletingDestructor_00c16730@T@@QAEPAXI@Z.
// Name: ScalarDeletingDestructor_00c16730 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor held only by the RTTI-less vftable at 0x012B2AB8 (slot 0); the table's landed class name CDefaultAllocator is itself descriptive, so it is not name evidence; class not determinable.
//   The class token T is a stand-in; the landed CLandscapeBackgroundPatch was a label propagated across this body shape.
struct CDefaultAllocator { public:
    CDefaultAllocator();
    virtual ~CDefaultAllocator();                       // out of line in Fable.exe: 0x00C16620
};
CDefaultAllocator::CDefaultAllocator()                                   // stores the class table, so VC7.1 writes the deleting destructor of its slot
{
}
