// public: struct std::_List_iterator<struct std::pair<class CIntelligentPointer<class CThing>, class CTCBase *>, struct std::_Nonconst_traits<struct std::pair<class CIntelligentPointer<class CThing>, cl
// Leaf: ?insert@?$list@U?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@@2@@std@@QAE?AU?$_List_iterator@U?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@U?$_Nonconst_traits@U?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@@2@@2@U32@ABU?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CCC80; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_1; best evidence, one source): the retail caller 0x004C9840 (CThing::RemoveTC) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?insert@?$list@U?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@U?$allocator@U?$pair@V?$CIntelligen....
// Model: the caller 0x004C9840's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 1f209eb7c7).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x004CD2D0 binds this address as ?insert@CPointerRecordList@@QAE?AUSListIterator@@U2@ABUSPointerRecord@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_TCSTOBEREMOVED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_STLP_BITSET_RESET_DECL
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"

template std::_List_iterator<std::pair<CIntelligentPointer<CThing>, CTCBase *>, std::_Nonconst_traits<std::pair<CIntelligentPointer<CThing>, CTCBase *> > > std::list<std::pair<CIntelligentPointer<CThing>, CTCBase *>, std::allocator<std::pair<CIntelligentPointer<CThing>, CTCBase *> > >::insert(std::_List_iterator<std::pair<CIntelligentPointer<CThing>, CTCBase *>, std::_Nonconst_traits<std::pair<CIntelligentPointer<CThing>, CTCBase *> > >, std::pair<CIntelligentPointer<CThing>, CTCBase *> const &);
