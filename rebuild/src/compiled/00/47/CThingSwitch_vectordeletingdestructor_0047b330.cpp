// CHeroLogBook::CHeroLogBookEntry::`scalar deleting destructor'(unsigned int) -- the three CWideString members are destroyed last to first, then the object is freed when bit 0 of the flags is set
// Leaf: ??_GCHeroLogBookEntry@CHeroLogBook@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047B330, 48 bytes, thiscall, `ret 4`. No reference in Fable.exe (the compiler writes it beside the vector helpers of the class).
// Identity: Content +0x8, AbbreviatedName +0x4, Name +0x0 (engine/CHeroLogBook.h, both PDBs), three calls of CWideString::~CWideString 0x0099B510; it stands among the functions of
//   map<ECategory, vector<CHeroLogBookEntry> > (0x0047B3E0, 0x0047B710, 0x0047BAF0), and the unit of 0x0047C8C0 compiled from the shared headers writes it with these bytes.
//   Was the stand-in ?ScalarDeletingDestructor_0047b330@@YIPAXPAXHI@Z.
// Callees: CWideString::~CWideString 0x0099B510 (three times), operator delete 0x00BFE9BC.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CHeroLogBook.h"
namespace {
// Fidelity: scaffolding, not retail: a delete-expression of the header class makes VC7.1 write its scalar deleting destructor. Never called.
void EmitDeletingDestructor(CHeroLogBook::CHeroLogBookEntry* entry)
{
    delete entry;
}
}
