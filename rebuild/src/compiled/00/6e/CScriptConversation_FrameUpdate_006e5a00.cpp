// 006e5a00 CScriptConversation::FrameUpdate
// Leaf: ?FrameUpdate@CScriptConversation@@QAEXXZ
// Flags: none
// Retail-asm: 0x006E5E63..0x006E5E7B and 0x006E5F68..0x006E5F80 `fld dword ptr [ebp-0Ch] ; fadd dword ptr [ebp-14h] ; fistp dword ptr [ebp-10h] ; fild dword ptr [ebp-10h] ; fsub ...`
//   (and the [ebp-14h] / [ebp-18h] twin): the shared engine/GFFloatToLongCeil.h inline-asm block, expanded at both FramesLeftBeforeNewLine
//   sites. No asm in this row.
// Plain/intrinsic attempts (ASM_RULES rule 4): the GFFloatToLongCeil sites use the helper's table (engine/GFFloatToLongCeil.h; per-site
//   ladders e.g. 0x00750E30's 30 C++ + 10 intrinsic forms): VC7.1 RTM 3077 emits __ftol2, `fistp qword` (/QIfist) or cvttss2si, never the
//   bare dword fistp + fild/fsub fixup retail runs here. Codex pass 31 ATTEMPTS.tsv (42 graded sources) kept no plain-C++ spelling of the block.
#define FABLE_RETAIL_SCRIPT_CONVERSATION_PARTICIPANTS_INLINE_PASS31
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_REMOVECONVERSATION
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT
#define FABLE_RETAIL_CSUBTITLERENDERER_CLICKPAST
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_TEXTENTRY_READ_PASS26
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CASOUNDBANK_SOUNDINDEX
#define FABLE_RETAIL_CLIPSYNCDATABANK_LIPSYNCDATA
#define FABLE_RETAIL_DISPLAYNEXTMESSAGE_PASS30
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_SPEECHSAMPLEPLAYING
#define FABLE_RETAIL_CTCTALK_CONVERSATION
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_GFRANDOM_OUTOFLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CScriptConversationManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CThingManager.h"
#include "engine/CPlayerGui.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CASoundManager.h"
#include "engine/CASoundBank.h"
#include "engine/CLipSyncDataBank.h"
#include "engine/CLipSyncDataBankEntry.h"
#include "engine/CTCTalk.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCLook.h"
#include "engine/GFRandom.h"
#include "engine/GFFloatToLongCeil.h"

void CScriptConversation::FrameUpdate()
{
    if (!IsValid()) {
        Manager->RemoveConversation(ConversationIndex, false);
        return;
    }
    if (!PlayDuringCutScenes) {
        bool in_cutscene = CMainGameComponent::Get()->GetWorld().GetThingManager().IsNonScriptedEntitesPauseMode();
        if (in_cutscene) {
            if (CurrentLine != -1) {
                CThing* ptalker = GetCurrentSpeaker();
                if (ptalker && !ptalker->IsDead()) {
                    CTCTalk* ptc_talk;
                    if (ptalker->GetTC(TCI_TALK, &ptc_talk))
                        ptc_talk->StopCurrentSpeech();
                }
            }
            Manager->RemoveConversation(ConversationIndex, false);
            return;
        }
    }
    bool decrement_frame_counter = true;
    if (CurrentLine != -1 && !StartedCurrentLineSpeech) {
        CThing* ptalker = GetCurrentSpeaker();
        const CTCTalk* ptc_talk;
        if (ptalker->PeekTC(TCI_TALK, &ptc_talk)) {
            StartedCurrentLineSpeech = !ptc_talk->IsSpeechSamplePlaying() || ptc_talk->IsSpeechSampleLoadedAndPlaying();
            decrement_frame_counter = StartedCurrentLineSpeech;
        } else {
            decrement_frame_counter = false;
        }
    }
    if (decrement_frame_counter) {
        --FramesLeftBeforeNewLine;
        if (CurrentLine > -1 && Conversation[CurrentLine].ShowSubtitle)
            CPlayerGui::Get().GetSubtitleRenderer().SetAsUpdatingTimer(true);
    }
    bool ready_for_next_line = CurrentLine == -1;
    if (!ready_for_next_line) {
        CThing* ptalker = GetCurrentSpeaker();
        ready_for_next_line = FramesLeftBeforeNewLine <= 0;
        if (ready_for_next_line) {
            CTCTargetingBase* ptc_talker_targeting;
            if (ptalker->GetTC(TCI_TARGETING, &ptc_talker_targeting))
                ptc_talker_targeting->SetPScriptOverrideInterestingThing(0);
            CThing* ptalked_to = GetCurrentListener();
            if (ptalked_to && !ptalked_to->IsDead()) {
                CTCTargetingBase* ptc_talked_to_targeting;
                if (ptalked_to->GetTC(TCI_TARGETING, &ptc_talked_to_targeting))
                    ptc_talked_to_targeting->SetPScriptOverrideInterestingThing(0);
            }
        }
    }
    if (ready_for_next_line) {
        ++CurrentLine;
        if (static_cast<unsigned>(CurrentLine) < Conversation.size()) {
            CThing* ptalker = GetCurrentSpeaker();
            StartedCurrentLineSpeech = true;
            float speech_duration = 2.5f;
            const NGameText::CDataBank& text_bank = CMainGameComponent::Get()->GetTextBank();
            unsigned long text_index = text_bank.FindIndexBySymbolCRC(Conversation[CurrentLine].LineToSay.GetCRC());
            if (text_index > 0) {
                if (text_bank.GetEntryDataType(text_index) == 1) {
                    const CArray<long>& group_entries = text_bank.GetPGroupEntry(text_index, true)->GetTextEntries();
                    long random_index = GFRandom(group_entries.size(), CMainGameComponent::Get()->PeekWorld().GetWorldSeed());
                    text_index = group_entries[random_index];
                }
                CIVCountedPointer<const NGameText::CTextEntry> ptext_entry = text_bank.GetPTextEntry(text_index, true);
                if (!ptext_entry.IsNull()) {
                    CASoundBank* bank = PSoundManager->GetPSoundBank(ptext_entry->GetSpeechBank());
                    if (bank) {
                        CCharString symbol = "SND_" + ptext_entry->GetSoundName();
                        long index = bank->GetSoundIndexFromSymbol(symbol);
                        if (index > 0) {
                            const CLipSyncDataBank* lips = PSoundManager->GetPLipSyncBank(*bank);
                            if (lips) {
                                const CLipSyncDataBankEntry* entry = lips->PeekLipSyncInfo(index);
                                if (entry) speech_duration = entry->GetDuration();
                            }
                            CTCTalk* ptc_talk;
                            if (ptalker->GetTC(TCI_TALK, &ptc_talk)) {
                                ptc_talk->PlaySpeech(*bank, index, false, ptext_entry->GetNarrator(),
                                    static_cast<NSpeechGainManager::EDialogueLayer>(1), SoundIn2D, true);
                                StartedCurrentLineSpeech = !ptc_talk->IsSpeechSamplePlaying() || ptc_talk->IsSpeechSampleLoadedAndPlaying();
                            }
                        }
                    }
                    if (Conversation[CurrentLine].ShowSubtitle) {
                        CWideString text_of_message = ptext_entry->GetText();
                        CPlayerGui::Get().GetSubtitleRenderer().SetText(CMainGameComponent::Get()->PeekCutSceneMainFont(),
                            text_of_message, 2, speech_duration, false, true);
                        CPlayerGui::Get().GetSubtitleRenderer().SetAsUpdatingTimer(false);
                    }
                }
                FramesLeftBeforeNewLine = GFFloatToLongCeil((speech_duration + 0.5f) * CMainGameComponent::GetConstantFPS());
            } else {
                CTCTalk* ptc_talk;
                if (ptalker->GetTC(TCI_TALK, &ptc_talk)) ptc_talk->PlayRandomLipMovement();
                if (Conversation[CurrentLine].ShowSubtitle) {
                    CConversationLine* first = Conversation.begin();
                    CWideString text_of_message = L"(HC)" + first[CurrentLine].LineToSay.ToWideString();
                    CPlayerGui::Get().GetSubtitleRenderer().SetText(CMainGameComponent::Get()->PeekCutSceneMainFont(),
                        text_of_message, 2, 2.5f, false, true);
                }
                FramesLeftBeforeNewLine = GFFloatToLongCeil(2.5f * CMainGameComponent::GetConstantFPS());
            }
            CThing* plistener = GetCurrentListener();
            if (plistener && !plistener->IsDead() && ptalker != plistener) {
                CTCTargetingBase* ptc_talker_targeting;
                CTCTargetingBase* ptc_listener_targeting;
                if (ptalker->GetTC(TCI_TARGETING, &ptc_talker_targeting))
                    ptc_talker_targeting->SetPScriptOverrideInterestingThing(plistener);
                if (plistener->GetTC(TCI_TARGETING, &ptc_listener_targeting))
                    ptc_listener_targeting->SetPScriptOverrideInterestingThing(ptalker);
            }
        } else {
            Manager->RemoveConversation(ConversationIndex, false);
            return;
        }
    }
    CThing* ptalker = GetCurrentSpeaker();
    CTCLook* ptc_talker_look;
    if (ptalker->GetTC(TCI_LOOK, &ptc_talker_look)) ptc_talker_look->TrackNearestInterestingThing(true);
    CThing* plistener = GetCurrentListener();
    if (plistener && !plistener->IsDead()) {
        CTCLook* ptc_listener_look;
        if (plistener->GetTC(TCI_LOOK, &ptc_listener_look)) ptc_listener_look->TrackNearestInterestingThing(true);
    }
}