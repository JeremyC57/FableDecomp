// CTCTrophy::OnShowTrophyPerformAction(CThing& thing) -- while the trophy minigame runs and the hero shows the trophy: witnesses already gained who perceive and notice it get bored of it (deed, personality override, opinion reaction); available witnesses who notice it move to the gained list (emote cleared, time bonus, gained-witness sound, a good or evil deed by their creature group, personality override unless married to / divorced from the hero, opinion reaction); when none are left, the all-witnesses sound and dialog
// Leaf: ?OnShowTrophyPerformAction@CTCTrophy@@QAEXAAVCThing@@@Z
// Flags: /d2inlT77
// Pick-any: ?size@?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QBEIXZ (home 0x0065F17B, size mode) is emitted here in speed mode but not referenced; the copy is the one the landed 0x006DE280 emits (PK_DEBT).
// Unit: include-only row (Option S) of 0x006DE280, TerminateMinigame, whose file defines this function (FableWin.pdb: tc_trophy.cpp, lines 532-635).
// Retail: Fable.exe 0x006DE8C0, 1460 bytes (`ret 4` at 0x006DEE71). Ego_r.pdb / FableWin.pdb ?OnShowTrophyPerformAction@CTCTrophy@@QAEXAAVCThing@@@Z;
//   the only caller is CCreatureActionShowTrophy::PerformAction 0x008455C0 (call at 0x00845823). The CThing& argument is not read.
// Callees: CTCCarryable::GetPCarriedByThing 0x00705180; CBaseIntelligentPointer::GetPItem 0x00A01B50 / ctor 0x00A01B10 / SetPItem
//   0x00A01B90 / dtor 0x00A01C10; CTCPerceiveThing::IsPlayerIgnoreFOVLineOfSight 0x007448B0; NCreatureAI::IsAwareOfThingIndirectly
//   0x00864700; CThing::GetPos 0x004C73D0; CTCHeroOpinionDeedLog::PostDeed 0x006C6990; CTCCreatureOpinionOfHero::SetPersonalityOverride
//   0x006820E0; CThingAICreature::SetStateGroupEnabled 0x008302D0; list<CIntelligentPointer<CThingAICreature> >::push_back 0x006604EB;
//   free 0x00BFEA14 (the inline erase); CTCEmoteIcon::SetEmoteIcon 0x0071AAB0; CDefClassBase::GetSubDef<CCreatureDef> 0x00485815;
//   CTCWife::IsMarriedToThePlayer 0x006CEC80; CTCSoundPlayer::PlayAttachedCriteria 0x0066BD00; NGameText::CDataBank::GetTextBySymbol
//   0x009C95E0; NGameText::ConstructString(CWideString&, long) 0x009C7B70; StartDialogBox 0x006DD7E0; CCharString / CWideString.
// Shape: both witness loops cache end() and carry a `next` iterator initialised from `it` and advanced first in the body
//   (`for (it = begin(), end = end(), next = it; it != end; it = next) { ++next; ... }`): retail keeps end in ebx and next in memory
//   and enters the aligned loop head through a jump (0x006DE95D..0x006DE970); erase(it) / push_back(CIntelligentPointer(creature)) as
//   STLport does (push_back called out of line, 0x006604EB); GetSubDef<CCreatureDef>'s body visible (noinline) so the def handle's
//   release is `dec [ecx+4]` (0x006DED69); CTCTrophy::PlaySoundW's body in the TU so VC7.1 expands it at the all-witnesses site; the
//   all-witnesses tail is a block (its text shares a frame word with the loops' temporaries; frame 0x30).
// Interfaces: TCI_CARRYABLE 71, TCI_HERO_OPINION_DEED_LOG 81, TCI_PERCEIVE_THING 52, TCI_CREATURE_OPINION_OF_HERO 79, TCI_EMOTEICON 69,
//   TCI_WIFE 215, TCI_SOUND_PLAYER 16. Deeds: OPINION_DEED_TYPE_SHOW_TROPHY_EVIL / _GOOD / _BORED (55 / 56 / 57).
#include "../src/compiled/00/6d/CTCTrophy_TerminateMinigame_006de280.cpp"
