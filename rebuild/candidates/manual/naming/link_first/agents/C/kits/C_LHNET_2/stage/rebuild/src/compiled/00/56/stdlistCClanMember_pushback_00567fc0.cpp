// std::list<CClanMember>::push_back(const CClanMember& x) -- STLport list push_back: insert(end(), x) -- malloc a 0x14-byte node, copy the clan member record (CTCHeroOnlineScoreboard::CClanMember) into it and link it before the sentinel
// Leaf: ?push_back@?$list@VCClanMember@CTCHeroOnlineScoreboard@@V?$allocator@VCClanMember@CTCHeroOnlineScoreboard@@@std@@@std@@QAEXABVCClanMember@CTCHeroOnlineScoreboard@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00567FC0, 75 bytes, thiscall `ret 4`. Caller: CTCHeroOnlineScoreboard::
//   DownloadMemberListForSelectedClan 0x00561DC0 (landed; it names this address list<CClanMember>::push_back,
//   ClanMembers at +0x40). The catalog label "ClanLogo_CreateNode" is descriptive.
// Callees: malloc @ 0x00BFEA0E, CWideString(const CWideString&) @ 0x0099B720 (x2).
// Layout (Ego_r.pdb CTCHeroOnlineScoreboard::CClanMember, 0x0C): Name +0, MemberID +4, Description +8.
// Shape: STLport `push_back(x) { insert(end(), x); }` with the inline insert of the landed 0x005355C0 shape: end()
//   (the sentinel pointer, `mov ebx,[ecx]`) is read before the node is created, placement new tests
//   &node->_M_data, then the four link stores; the iterator has user ctors.
// C_LHNET_2 (2026-12-23): the explicit instance of the shared header's body, under the name 0x00561DC0 binds. Bytes unchanged.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "fable_compiler.h"
#include "engine/CTCHeroOnlineScoreboard.h"

template void std::list<CTCHeroOnlineScoreboard::CClanMember>::push_back(const CTCHeroOnlineScoreboard::CClanMember&);
