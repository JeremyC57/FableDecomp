// std::pair<CCharString, CSymbolMap::CSymbolInfo>::`scalar deleting destructor'(unsigned int) -- the implicit destructor (entry name, group name, then the key), then operator delete for bit 0
// Leaf: ??_G?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FB730, 52 bytes, thiscall, `ret 4`; written by the compiler; no caller and no stored address in Fable.exe.
// Name: the class from the object. In animation_event_manager.obj the function stands between the destructor of this pair 0x006FB460 and its std::_Destroy 0x006FB8D0; VC7.1 writes the three
//   in this order. SSymbolMapEntry, the name before, was made up.
// Callees: CCharString::~CCharString 0x0099EAE0 three times, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#include "engine/CSymbolMap.h"

typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> TSymbolEntry;
namespace {
// Fidelity: scaffolding, not retail. Its use makes the compiler write the deleting destructor; internal to this unit, never called.
void DeleteEntry(TSymbolEntry* entry) { delete entry; }
void (*const DeleteEntryUse)(TSymbolEntry*) = &DeleteEntry;
}
