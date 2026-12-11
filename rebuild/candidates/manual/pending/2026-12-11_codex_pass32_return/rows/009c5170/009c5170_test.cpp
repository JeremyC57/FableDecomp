#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32
#define FABLE_RETAIL_FILE_INSTALLER_SHUTDOWN_PASS32
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "engine/CFileInstaller.h"
#include "engine/CCriticalSectionLock.h"
#include "fable_assert.h"
#else
#include "009c5170.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>

static unsigned trial, ticks, signals, closes, entered, left, freed, deleted;
static unsigned readAt, decompressAt, payloads, tokens[8], handles[4];
static volatile bool *readFinished, *decompressFinished, *exitRequested;
static _RTL_CRITICAL_SECTION* section;
static bool held, buffersCleared;

static unsigned chunkCount, releasedChunks;
static unsigned char chunkTokens[5];
static bool allocatorHeld;

static void require(bool success) {
    if (!success) {
        fprintf(stderr, "failure trial=%u tick=%u signals=%u closes=%u entered=%u left=%u freed=%u\n",
                trial, ticks, signals, closes, entered, left, freed);
        exit(1);
    }
}
static void FABLE_FASTCALL releasePayload(void* cookie) {
    unsigned* value = static_cast<unsigned*>(cookie);
    require(deleted == 1 && value >= tokens && value < tokens + payloads && *value == 0);
    *value = 1;
    ++freed;
}
CFileInstaller::CBufferChunk::CBufferChunk() : Mem(0), Used(false), IsInput(false) { }
CFileInstaller::CFileInstaller() {
    ThreadFinished = readAt == 0;
    DecompressionThreadFinished = decompressAt == 0;
    ExitThread = false;
    readFinished = &ThreadFinished;
    decompressFinished = &DecompressionThreadFinished;
    exitRequested = &ExitThread;
    section = &CriticalSection;
    Event = &handles[0];
    DecompressionEvent = &handles[1];
    PauseStartEvent = &handles[2];
    PauseFinishEvent = &handles[3];
    for (unsigned c = 0; c < chunkCount; ++c) {
        CBufferChunk chunk;
        BufferChunks.push_back(chunk);
    }
    for (unsigned c = 0; c < chunkCount; ++c) {
        chunkTokens[c] = 0;
        if ((trial+c) & 1) BufferChunks[c].Mem = &chunkTokens[c];
    }
    for (unsigned i = 0; i < payloads; ++i) {
        tokens[i] = 0;
        CCountedPointer<const CFileInfo> value;
        value.Info = new CCPPointerInfo(1, releasePayload, &tokens[i]);
        FilesToCopy.push_back(value);
        if ((trial+i) & 1) FilesToFinish.push_back(value);
    }
}
void CFileInstaller::ClearBuffers() {
    require(held && !buffersCleared && !ExitThread && !signals);
    buffersCleared = true;
}
static void __stdcall enter(_RTL_CRITICAL_SECTION* cs) {
    require(cs == section && !held && !deleted);
    held = true;
    ++entered;
}
static void __stdcall leave(_RTL_CRITICAL_SECTION* cs) {
    require(cs == section && held && !deleted && signals == 2);
    held = false;
    ++left;
}
static int __stdcall tryEnter(_RTL_CRITICAL_SECTION*) { require(false); return 0; }
static int __stdcall signal(void* event) {
    require(held && signals < 2 && event == &handles[signals] && *exitRequested && buffersCleared);
    ++signals;
    return (trial & 1) != 0;
}
static void __stdcall wait(unsigned long milliseconds) {
    require(!held && !closes && signals == 2 && !deleted && milliseconds == 0 && *exitRequested);
    ++ticks;
    require(ticks <= 8);
    if (ticks >= readAt) *readFinished = true;
    if (ticks >= decompressAt) *decompressFinished = true;
}
static int __stdcall closeEvent(void* event) {
    require(held && signals == 2 && *readFinished && *decompressFinished && closes < 4);
    require(event == &handles[closes]);
    ++closes;
    return (trial & 2) != 0;
}
static void __stdcall deleteSection(_RTL_CRITICAL_SECTION* cs) {
    require(cs == section && !held && !deleted && closes == 4 && !freed);
    ++deleted;
}
extern "C" {
    void (__stdcall *FixtureEnter)(_RTL_CRITICAL_SECTION*) = enter;
    void (__stdcall *FixtureLeave)(_RTL_CRITICAL_SECTION*) = leave;
    int (__stdcall *FixtureTry)(_RTL_CRITICAL_SECTION*) = tryEnter;
    int (__stdcall *FixtureSignal)(void*) = signal;
    void (__stdcall *FixtureSleep)(unsigned long) = wait;
    int (__stdcall *FixtureClose)(void*) = closeEvent;
    void (__stdcall *FixtureDelete)(_RTL_CRITICAL_SECTION*) = deleteSection;
}
int main() {
    unsigned totalTicks = 0, totalPayloads = 0, totalChunks = 0;
    for (trial = 0; trial < 2048; ++trial) {
        readAt = trial % 8;
        decompressAt = (trial / 8) % 8;
        payloads = (trial / 64) % 9;
        chunkCount = (trial / 16) % 6;
        releasedChunks = 0;
        allocatorHeld = false;
        ticks = signals = closes = entered = left = freed = deleted = 0;
        held = buffersCleared = false;
        if (trial & 512) {
            CTBaseSingleton<CFileInstaller>* installer = new CFileInstaller;
            delete installer;
        } else {
            CFileInstaller installer;
        }
        require(ticks == (readAt > decompressAt ? readAt : decompressAt));
        require(entered == ticks+1 && left == entered && !held && deleted == 1);
        require(closes == 4 && signals == 2 && freed == payloads);
        for (unsigned i = 0; i < chunkCount; ++i) require(chunkTokens[i] == ((trial+i) & 1));
        require(!allocatorHeld);
        totalChunks += releasedChunks;
        totalTicks += ticks;
        totalPayloads += freed;
    }
    printf("2048 shutdown paths, %u yielded waits and %u released payloads and %u buffer releases\n", totalTicks, totalPayloads, totalChunks);
    return 0;
}

// Empty string trees and the empty ActiveFiles list must never invoke these leaves.
CCharString::~CCharString() { require(false); }
CCompressorZlib::~CCompressorZlib() { abort(); }
extern "C" void fixtureAllocatorLock(bool entering) {
    require(allocatorHeld != entering && deleted == 1 && freed == payloads);
    allocatorHeld = entering;
}
extern "C" void fixtureDeallocate(void* raw) {
    unsigned char* value = static_cast<unsigned char*>(raw);
    require(allocatorHeld && value >= chunkTokens && value < chunkTokens + chunkCount && !*value);
    *value = 1;
    ++releasedChunks;
}
void CACompressor::SetQuality(float) { abort(); }
void CACompressor::CompressAsImage(void*,unsigned long,void*,unsigned long,long,long,long,CCompressionInfo&) { abort(); }
void CACompressor::Compress(void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
void CACompressor::Decompress(void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
void CCompressorZlib::CompressAsImage(const void*,unsigned long,void*,unsigned long,long,long,long,CCompressionInfo&) { abort(); }
void CCompressorZlib::Compress(const void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
void CCompressorZlib::Decompress(const void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
