// public: std::_List_iterator<std::pair<CIntelligentPointer<CThing>, long>, std::_Nonconst_traits<std::pair<CIntelligentPointer<CThing>, long>>> __thiscall std::list<std::pair<CIntelligentPointer<CThing>, long>, std::allocator<std::pair<CIntelligentPointer<CThing>, long>>>::insert(std::_List_iterator<
// Leaf: ?insert@?$list@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAE?AU?$_List_iterator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@U?$_Nonconst_traits@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@2@U32@ABU?$pair@V?$CIntelligentPointer@VCThing@@@@J@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00810C20, 89 bytes, thiscall, `ret 0Ch` (the iterator by hidden pointer, position, x).
// Identity (proven): bound ?insert@?$list@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@std@@...; its caller is that list's push_back 0x00810D40 in the CTCDExplosiveTrail TU (Ego_r.pdb CTCDExplosiveTrail::ComponentTraps is list<pair<CIntelligentPointer<CThing>, long> >).
// Callees: malloc 0x00BFEA0E (the 0x14-byte node), CBaseIntelligentPointer() 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90.
// Shape (family M092, representative 0x004CCC80): STLport 4.6 list::insert with _M_create_node inline: allocate(1), the
//   placement copy under its null test (STLport pair's copy constructor: the intelligent pointer through its typed
//   GetPItem/SetPItem, then the dword second), then the four link stores and the iterator result; speed TU.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
class CThing;
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

template std::_List_iterator<std::pair<CIntelligentPointer<CThing>, long>, std::_Nonconst_traits<std::pair<CIntelligentPointer<CThing>, long> > > std::list<std::pair<CIntelligentPointer<CThing>, long>, std::allocator<std::pair<CIntelligentPointer<CThing>, long> > >::insert(std::_List_iterator<std::pair<CIntelligentPointer<CThing>, long>, std::_Nonconst_traits<std::pair<CIntelligentPointer<CThing>, long> > >, std::pair<CIntelligentPointer<CThing>, long> const &);
