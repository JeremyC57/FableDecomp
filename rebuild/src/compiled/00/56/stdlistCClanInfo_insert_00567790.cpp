// std::list<CClanInfo>::insert(iterator pos, const CClanInfo& x) -- STLport list insert: malloc a 0x1C-byte node, copy-construct the clan record (CTCHeroOnlineScoreboard::CClanInfo) into it, link it in front of pos and return an iterator to it
// Leaf: ?insert@?$list@VCClanInfo@CTCHeroOnlineScoreboard@@V?$allocator@VCClanInfo@CTCHeroOnlineScoreboard@@@std@@@std@@QAE?AU?$_List_iterator@VCClanInfo@CTCHeroOnlineScoreboard@@U?$_Nonconst_traits@VCClanInfo@CTCHeroOnlineScoreboard@@@std@@@2@U32@ABVCClanInfo@CTCHeroOnlineScoreboard@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00567790, 99 bytes, thiscall `ret 0Ch` with `this` unused (hidden iterator
//   result, the by-value iterator, the element reference). Callers: CTCHeroOnlineScoreboard::DownloadListOfMyClans
//   0x005615C0 (landed; it names this address list<CClanInfo>::insert, push_back on MyClans) and 0x00567F71. The
//   catalog label "ClanMember_CreateNode" is descriptive (the element is CClanInfo, not CClanMember).
// Callees: malloc @ 0x00BFEA0E (node allocator, no out-of-memory check), CWideString(const CWideString&)
//   @ 0x0099B720 (x2), CCharString(const CCharString&) @ 0x0099EC30.
// Layout (Ego_r.pdb CTCHeroOnlineScoreboard::CClanInfo, 0x14): Name +0, ClanID +4, Description +8, HomePageURL
//   +0xC, NumMembers +0x10; STLport list node {_M_next, _M_prev, _M_data}.
// Shape: the landed STLport insert (0x005355C0): `_Node* tmp = _M_create_node(x)` (placement new, null test on
//   &tmp->_M_data), link before pos, `return iterator(tmp)` through the hidden pointer (iterator has user ctors).
//   The record's memberwise copy is inline in source member order.
// B_LHSTRING_1 (2026-12-22): the explicit instance of the shared header's body, under the name DownloadListOfMyClans (0x005615C0) binds. Bytes unchanged.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "fable_compiler.h"
#include "engine/CTCHeroOnlineScoreboard.h"

template std::list<CTCHeroOnlineScoreboard::CClanInfo>::iterator std::list<CTCHeroOnlineScoreboard::CClanInfo>::insert(std::list<CTCHeroOnlineScoreboard::CClanInfo>::iterator position, const CTCHeroOnlineScoreboard::CClanInfo& x);
