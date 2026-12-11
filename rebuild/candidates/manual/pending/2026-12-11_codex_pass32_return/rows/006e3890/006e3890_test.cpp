#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ORIGINAL_CASTTOBASE_PASS22
#ifdef FABLE_TEST_LINK_SUBJECT
// Leaf: ?PlaySpeech@CTCTalk@@QAE?AW4ESpeechPlaybackResult@1@KABVCCharString@@W4EDialogueLayer@NSpeechGainManager@@_N2@Z
// Inline-budget: retail expands the intrusive pointer destructor and its Release wrapper.
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E3890, 529 bytes, `ret 14h`; caller 0x006E3B10 (landed).

#define FABLE_RETAIL_TALK_SPEECH_CONSOLE_PASS32
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CTCTALK_VOICED_GROUP_PASS24
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_GETTC_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CASOUNDBANK_SOUNDINDEX
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_PLAYSPEECH_OVERLOADS
#define FABLE_RETAIL_CTCTALK_CONVERSATION
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_TALK_TEXT_ENTRY_VIRTUALS_PASS32
#define FABLE_RETAIL_NGAMETEXT_TEXTENTRY_READ_PASS26
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_TEXTENTRY_SPEECH
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CTCTalk.h"
#include "engine/CASoundManager.h"
#include "engine/CASoundBank.h"
#include "engine/CTCEmoteIcon.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFLimit.h"
#include "engine/NGlobalConsole.h"

extern CASoundManager* PSoundManager;

#else
#include "006e3890.cpp"
#endif

namespace NGlobalConsole {
bool ForceSynchronousTextLoading;
bool DebugTalkUseEmoteIconText;
}

#ifndef FABLE_TEST_EXTERNAL_LIMIT
template<class T> const T& __fastcall GFLimitReturn(const T& value, const T& lower, const T& upper)
{
    return value < lower ? lower : value > upper ? upper : value;
}
template const float& __fastcall GFLimitReturn(const float&, const float&, const float&);
#endif

static unsigned int failures, checks, cases;
static void check(bool ok)
{
    ++checks;
    if (!ok) {
        if (failures < 5) printf("case %u, check %u failed\n", cases, checks);
        ++failures;
    }
}

CMainGameComponent* CMainGameComponent::PMainGameComponent = 0;
CASoundManager* PSoundManager = 0;
struct GameAccess : CMainGameComponent {
    static void use(CMainGameComponent* game) { PMainGameComponent = game; }
};

CResource::CResource() {}
CResource::~CResource() {}
bool CResource::UnloadResource() { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
void CResource::ResetDebugMemoryInUse() { abort(); }
void CIVCountedPointeeBase::Delete() const { abort(); }

static unsigned int deletes;
NGameText::CTextEntry::CTextEntry() {}
bool NGameText::CTextEntry::UnloadResource() { abort(); }
struct TestEntry : NGameText::CTextEntry {
    virtual void Delete() const { check(IVRefCount == 0); ++deletes; }
};

CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const CCharString&) : PStringData(0) {}
CCharString::~CCharString() {}
CWideString::CWideString() : PStringData(0) {}
CWideString::CWideString(const CWideString&) : PStringData(0) {}
CWideString::~CWideString() {}
static long textLength;
long CWideString::GetLength() const { return textLength; }

typedef CTCTalk::ESpeechPlaybackResult Result;
static unsigned long expectedIndex, directCalls, groupCalls, typeCalls, bankCalls, symbolCalls, textCalls, emoteCalls, playbackCalls;
static bool direct, found, giveEntry, expectSync, bankExists, lips;
static long soundIndex;
static Result backendResult;
static float actualDuration;
static const NSpeechGainManager::EDialogueLayer layer = (NSpeechGainManager::EDialogueLayer)2;
static CTCTalk* talk;
static CTCEmoteIcon* icon;
static CASoundBank* bank;
static TestEntry* entry;
static CCharString* narrator;
static NGameText::CDataBank* textBank;
static const CCharString* symbolArgument;

unsigned long CBankFile::GetEntryDataType(unsigned long id) const
{
    check(this == static_cast<const CBankFile*>(textBank) && id == expectedIndex);
    ++typeCalls;
    return direct ? 0 : 1;
}

CIVCountedPointer<const NGameText::CTextEntry> NGameText::CDataBank::GetPTextEntry(unsigned long id, bool synchronous) const
{
    check(this == textBank && id == expectedIndex && synchronous == expectSync);
    ++directCalls;
    CIVCountedPointer<const CTextEntry> result;
    result.Reset(giveEntry ? entry : 0);
    return result;
}

const NGameText::CTextEntry* NGameText::CDataBank::GetTextEntryFromGroup(unsigned long id, const CCharString& name,
    bool& exists, long* lastId, bool synchronous) const
{
    ++groupCalls;
    check(this == textBank && id == expectedIndex && synchronous == expectSync && &name == narrator);
    check(!exists && lastId == reinterpret_cast<long*>(reinterpret_cast<char*>(talk) + 0x2c));
    *lastId = 91;
    exists = found;
    return giveEntry ? entry : 0;
}

CASoundBank* CASoundManager::GetPSoundBank(const CCharString& name) const
{
    ++bankCalls;
    check(this == PSoundManager && &name == &entry->SpeechBank);
    return bankExists ? bank : 0;
}
CCharString __fastcall operator+(const char* prefix, const CCharString& name)
{
    check(strcmp(prefix, "SND_") == 0 && &name == &entry->SoundName);
    return CCharString();
}
long CASoundBank::GetSoundIndexFromSymbol(const CCharString& name) const
{
    ++symbolCalls;
    check(this == bank);
    symbolArgument = &name;
    return soundIndex;
}
Result CTCTalk::PlaySpeech(CASoundBank& target, long index, bool firstFlag, const CCharString& who,
    NSpeechGainManager::EDialogueLayer dialogue, bool secondFlag, bool lipSync)
{
    ++playbackCalls;
    check(this == talk && &target == bank && index == soundIndex && !firstFlag && !secondFlag);
    check(&who == &entry->Narrator && dialogue == layer && lipSync == lips);
    return backendResult;
}
CWideString NGameText::CTextEntry::GetText() const
{
    ++textCalls; check(this == entry);
    return CWideString();
}
void CTCEmoteIcon::SetEmoteText(EEmotePriority priority, const CWideString&, float duration, float scale)
{
    ++emoteCalls;
    check(this == icon && priority == EMOTE_PRIORITY_DEBUG_LOW && scale == 0.3f);
    actualDuration = duration;
}

template<class T> struct AlignedImage {
    union { unsigned long align; unsigned char bytes[sizeof(T)]; } data;
    T* get() { return reinterpret_cast<T*>(data.bytes); }
    AlignedImage() { memset(data.bytes, 0, sizeof(data.bytes)); }
    template<class U> void put(unsigned int offset, U value)
    {
        if (offset + sizeof(U) > sizeof(T)) abort();
        memcpy(data.bytes + offset, &value, sizeof(U));
    }
};

static void run(unsigned int mask, unsigned int audio, unsigned int timing, unsigned int length)
{
    ++cases;
    AlignedImage<CMainGameComponent> game;
    AlignedImage<CTCTalk> talkStorage;
    AlignedImage<CThing> thing;
    AlignedImage<CTCEmoteIcon> iconStorage;
    AlignedImage<CASoundManager> manager;
    AlignedImage<CASoundBank> bankStorage;
    AlignedImage<NGameText::CDataBank> database;
    CCharString name;
    TestEntry actualEntry;
    entry = &actualEntry;
    narrator = &name;
    talk = talkStorage.get();
    icon = iconStorage.get();
    bank = bankStorage.get();
    textBank = database.get();
    GameAccess::use(game.get());
    game.put(0x14, textBank);
    talkStorage.put(4, thing.get());
    unsigned int initialRefs = (mask & 128) ? 1 : 3;
    entry->IVRefCount = initialRefs;
    expectedIndex = (mask & 1) ? 0 : 73;
    direct = (mask & 2) != 0; found = (mask & 4) != 0; giveEntry = (mask & 8) != 0;
    NGlobalConsole::DebugTalkUseEmoteIconText = (mask & 16) != 0;
    bool hasIcon = (mask & 32) != 0;
    lips = (mask & 64) != 0;
    bool synchronous = (timing & 1) != 0;
    NGlobalConsole::ForceSynchronousTextLoading = (timing & 2) != 0;
    expectSync = NGlobalConsole::ForceSynchronousTextLoading || synchronous;
    PSoundManager = audio ? manager.get() : 0;
    bankExists = audio >= 2;
    soundIndex = audio == 2 ? -1 : audio == 3 ? 0 : 15;
    backendResult = audio == 5 ? CTCTalk::SPEECH_PLAYBACK_STARTED : audio == 6 ?
        CTCTalk::SPEECH_PLAYBACK_FAILED_RETRY : CTCTalk::SPEECH_PLAYBACK_FAILED_FINAL;
    long lengths[] = {2,5,28,60,81};
    textLength = lengths[length];
    typedef std::pair<ETCInterfaceType,CTCBase*> Pair;
    Pair mapEntries[3];
    mapEntries[0].first = (ETCInterfaceType)(TCI_EMOTEICON-1);
    mapEntries[1].first = TCI_EMOTEICON; mapEntries[1].second = icon;
    mapEntries[2].first = (ETCInterfaceType)(TCI_EMOTEICON+1);
    thing.put(0x28, hasIcon ? 0x20UL : 0UL);
    thing.put(0x44, mapEntries + 0);
    thing.put(0x48, mapEntries + 3);
    thing.put(0x4c, mapEntries + 3);
    iconStorage.put(0x25, true);
    deletes = typeCalls = directCalls = groupCalls = bankCalls = symbolCalls = textCalls = emoteCalls = playbackCalls = 0;
    symbolArgument = 0;
    Result outcome = talk->PlaySpeech(expectedIndex, name, layer, synchronous, lips);
    bool haveEntry = expectedIndex != 0 && giveEntry;
    bool retry = expectedIndex != 0 && !giveEntry && (direct || found) && !expectSync;
    check(outcome == (haveEntry ? CTCTalk::SPEECH_PLAYBACK_STARTED : retry ?
        CTCTalk::SPEECH_PLAYBACK_FAILED_RETRY : CTCTalk::SPEECH_PLAYBACK_FAILED_FINAL));
    unsigned int release = haveEntry && direct ? 1 : 0;
    check(entry->IVRefCount == initialRefs - release);
    check(deletes == (release && initialRefs == 1 ? 1U : 0U));
    check(typeCalls == (expectedIndex != 0) && directCalls == (expectedIndex != 0 && direct));
    check(groupCalls == (expectedIndex != 0 && !direct));
    check(bankCalls == (haveEntry && PSoundManager));
    bool querySymbol = haveEntry && PSoundManager && bankExists;
    bool play = querySymbol && soundIndex > 0;
    check(symbolCalls == querySymbol && (symbolArgument != 0) == querySymbol && playbackCalls == play);
    bool fallback = haveEntry && (!play || backendResult == CTCTalk::SPEECH_PLAYBACK_FAILED_FINAL)
        && NGlobalConsole::DebugTalkUseEmoteIconText && hasIcon;
    check(textCalls == fallback && emoteCalls == fallback);
    check((iconStorage.data.bytes[0x25] == 0) == fallback);
    if (fallback) {
        float duration = textLength * 0.1f;
        if (duration < 0.5f) duration = 0.5f;
        if (duration > 6.0f) duration = 6.0f;
        check(actualDuration == duration);
    }
}

int main()
{
    for (unsigned int mask = 0; mask < 256; ++mask)
        for (unsigned int audio = 0; audio < 7; ++audio)
            for (unsigned int timing = 0; timing < 4; ++timing)
                for (unsigned int length = 0; length < 5; ++length)
                    run(mask, audio, timing, length);
    if (failures) { printf("%u failures in %u checks\n", failures, checks); return 1; }
    printf("006e3890_TEST PASS\n%u cases, %u checks\n", cases, checks);
    return 0;
}
