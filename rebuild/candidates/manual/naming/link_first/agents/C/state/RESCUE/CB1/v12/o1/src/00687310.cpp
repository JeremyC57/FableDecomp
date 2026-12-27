// CMessageEvent::CMessageEvent(const CMessageEvent&) -- the copy constructor the compiler makes: the base, the message fields and the two counted pointers
// Thin row of 0x00687730: CMessageEventManager::AddMessage, which copies an event into its list and so makes the compiler write the constructor.
// Leaf: ??0CMessageEvent@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00687310, 189 bytes, thiscall, `ret 4`; six calls, at 0x006874A5, 0x006876E7, 0x006878CE, 0x00687949, 0x00687979 and 0x006879BE.
// Callees: CBaseObject::CBaseObject(const CBaseObject&) 0x0099A390, CBaseIntelligentPointer constructor 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90.
// Class tables stored: 0x0125BE8C (CMessageEvent) and 0x01238C6C (CIntelligentPointer<CThing>).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb; the class records mark it as made by the compiler.
#include "../src/compiled/00/68/CMessageEventManager_AddMessage_00687730.cpp"
