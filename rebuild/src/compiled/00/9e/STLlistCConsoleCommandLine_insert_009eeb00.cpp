// std::list<CConsoleCommandLine>::insert(iterator, const CConsoleCommandLine&) -- STLport list insert of a copied command line before the position; returns an iterator to the new node
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EEB00, 92 bytes, `ret 0Ch` (hidden result, the iterator by value, &x).
//   Catalog label "HeroInformationScreens_CreateListNode" is wrong: the node holds a CConsoleCommandLine (vtable
//   0x0129C400), the CConsole::CommandLineHistory element.
// Callees: malloc 0x00BFEA0E (the 0x18-byte node: two links + the 16-byte command line), CBaseClass::CBaseClass 0x0099A2D0,
//   CCharString copy ctor 0x0099EC30.
// Shape: STLport 4.x insert + _M_create_node inlined (placement-new null test, no EH). The element copy runs the
//   out-of-line CBase() DEFAULT constructor, so CConsoleCommandLine has a user copy constructor that does not name
//   its base (an implicit one would only store the vptr); members copied in order, the bool as a byte.
// Leaf: ?insert@?$list@VCConsoleCommandLine@@V?$allocator@VCConsoleCommandLine@@@std@@@std@@QAE?AU?$_List_iterator@VCConsoleCommandLine@@U?$_Nonconst_traits@VCConsoleCommandLine@@@std@@@2@U32@ABVCConsoleCommandLine@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_CTOR_BODIES
#define FABLE_RETAIL_STLP_LIST
#include "engine/CConsoleCommandLine.h"
#include "stlport/fable_containers.h"
template std::list<CConsoleCommandLine>::iterator std::list<CConsoleCommandLine>::insert(std::list<CConsoleCommandLine>::iterator, const CConsoleCommandLine&);
