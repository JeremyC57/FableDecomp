// CTCInventoryQuests::DrawActiveTestQuests(const CEnginePrimitivePrepareInfo& info) -- the test-quest overlay of the quest screen: a four-colour full-screen backdrop, the "Test Quest Mode" title, up to 12 test quests from the top index (each in its colour, the selected one flashing white and remembered, active ones marked " [Active]", "..." above / below when the list is cut), then the selected quest's HSP name and the three button hints
// Leaf: ?DrawActiveTestQuests@CTCInventoryQuests@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Pick-any: this TU also carries an unused copy of ??$_Construct@VCRGBColour@@V1@@std@@YIXPAVCRGBColour@@ABV1@@Z
// Pick-any: (retail 0x0045BB8F, size mode; here /O2), byte for byte that of the landed row 0x0082C690.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0061AD60, 1631 bytes, thiscall `ret 4` (speed TU, esp frame 0x6C). Identity (two sources):
//   Ego_r.pdb 0x005987B0 ?DrawActiveTestQuests@CTCInventoryQuests@@QAEXABVCEnginePrimitivePrepareInfo@@@Z, right after
//   GetTestQuestsToDisplay 0x005982E0 in donor order (= retail 0x0061A8A0, which this row calls); its only caller is
//   DrawPreparePrimitivesForRendering (0x0061B518); the "Test Quest Mode" / "Selected HSP:" literals. Catalog name already right.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the two STLport vectors), CRenderManager2D::Draw2DBoxColours 0x009DDA50 on PRenderManager
//   0x013B8384, CDefStringTable::GetString 0x009D49B0 (the inline CDefString conversion of CInventoryDef::GenericFont), CFontManager::GetFont
//   0x009E2C80 on PFontManager 0x013B838C, NInventory::CTCInventoryBase::DrawInventoryText 0x005BCE49 / Draw2DText 0x005BCAFE (static
//   __fastcall), CWideString(const unsigned short*) 0x0099B6B0 / ~ 0x0099B510, GFACoordToVCoord 0x009E21D0, GFAYToVY 0x009E1DD0,
//   CCharString() 0x0099E4B0 / copy 0x0099EC30 / operator=(const CCharString&) 0x0099EFB0 / operator=(const char*) 0x0099EFE0 /
//   operator+=(const char*) 0x0099F100 / ToWideString 0x0099E480 / ~ 0x0099EAE0, CBasicString<char>::operator==(const char*) 0x004115A0,
//   CQuestManager::IsQuestActive 0x004AF610 on the singleton 0x013B89FC, CTCInventoryQuests::GetTestQuestsToDisplay 0x0061A8A0,
//   std::__destroy_aux<CTestQuest*> 0x004ABD90 (__fastcall).
// Data: VIRTUAL_SCREEN_WIDTH / HEIGHT 0x013961E8 / 0x013961F0 (doubles), the TU's statically initialised colours NInventory::WHITE /
//   GREY / BLACK 0x0137D700 / 0x0137D704 / 0x0137D708 (FableWin.pdb: the NInventory header constants of 148 TUs) and the three test-quest
//   colours 0x0137D70C / 0x0137D710 / 0x0137D714 (descriptive names), the flash toggle 0x013B8C84 (a function-local static bool, .bss),
//   the float 60.0f 0x0124F2FC; CInventoryDef GenericFont +0xCC, QuestCardInfoTLPos +0x7A0, QuestCardInfo2TLPos +0x7A8,
//   QuestCardInfoTextOffset +0x7BC (hdr/engine/CInventoryDef.h FULL); CTCInventoryQuests TestQuestSelectedIndex +0x158, TestQuestTopIndex
//   +0x15C (OPENPC); CTestQuest QuestName +0, HSPName +4, ColourIndex +8, DisplayName +0xC.
// Shape: the backdrop colours are a 4-element vector filled black, then three elements re-initialised in place (CRGBColour::Initialise,
//   byte stores into the buffer, 0x0061ADC9..0x0061ADF0); the title position is one C2DVector built from two GetPDef() copies (Y read
//   first: the constructor's arguments go right to left); the "..." markers are named locals (built before the argument pushes,
//   0x0061AFC2 / 0x0061B195); `selected = true` is written before the HSP-name assignment (retail stores it ahead of the call,
//   0x0061B065, and keeps it in memory); the quest counter is the loop's second increment (0x0061B182). GetTestQuestsToDisplay's body
//   (landed 0x0061A8A0) is visible and not expanded, as in retail's TU: VC7.1 then knows the local vector is not captured, keeping its
//   start in esi for the final destroy / free (0x0061B37A..0x0061B392) and the colour buffer's start in eax (0x0061AD9B) -- a
//   declaration only gives 1633v1631.
// The NInventory header constants (FableWin.pdb: NInventory::`dynamic initializer for 'WHITE' / 'GREY' / 'BLACK' in each of 148 TUs;
// retail initialises them statically: no initializer code, read from .data) and this TU's three test-quest colours (no symbol survives
// in either PDB name set: descriptive names after the values). Internal linkage, as namespace-scope consts.
// Established spellings (no PDB data symbols): VIRTUAL_SCREEN_WIDTH / HEIGHT, PRenderManager (the landed CPlayer::DrawFreeCamDebug
// 0x00487570). GFACoordToVCoord: Ego_r.pdb / FableWin.pdb ?GFACoordToVCoord@@YIXABVC2DVector@@AAV1@@Z (no shared header declares it).
// TU: Option S thin row: the unit of 0x0061A8A0 holds this function behind GetTestQuestsToDisplay, as in retail's tc_inventory_quests.obj.
#include "../src/compiled/00/61/CTCInventoryQuests_GetTestQuestsToDisplay_0061a8a0.cpp"
