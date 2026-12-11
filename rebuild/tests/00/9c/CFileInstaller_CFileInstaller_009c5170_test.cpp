// Behaviour test for 0x009C5170 CFileInstaller::~CFileInstaller (C32X port of Codex pass 32's test). It links the row object: the
// destructor, its scalar-deleting destructor and both vtables come from the row. The real KERNEL32 calls run (SetEvent, Sleep,
// CloseHandle, DeleteCriticalSection, Enter/LeaveCriticalSection), with real events, a real critical section and real worker
// threads that wait for their event and set their finished flag under the installer's lock. Out-of-line callees the row calls
// are defined here as models: CCriticalSectionLock ctor / Release / Lock / dtor (0x00A62920 / 0x00A62960 / 0x00A62980 / 0x00A629A0;
// enter, or leave when locked, as those rows do, plus order checks), ClearBuffers (0x009C5110; a checkpoint only, the landed body
// frees the buffers under its own nested lock), the list clears (0x009C6CC0 / 0x009C71A0, the shared STLport _list.c body),
// __destroy_aux (0x009C6D60) and ~CBufferChunk (the body 0x009C6D60 expands), plus Codex's CMemoryAllocator fixture. The two
// string trees and ActiveFiles are empty, so their erase leaves must not run. DeleteCriticalSection runs but is not observed.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE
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
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFCLASS
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "engine/CFileInstaller.h"
#include "engine/CCriticalSectionLock.h"
#include "engine/CMemoryAllocator.h"
#include "fable_assert.h"
#include <stdio.h>
#include <stdlib.h>

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, const char*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall DuplicateHandle(void*, void*, void*, void**, unsigned long, int, unsigned long);
extern "C" __declspec(dllimport) int __stdcall GetHandleInformation(void*, unsigned long*);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void*, unsigned long, unsigned long (__stdcall*)(void*), void*, unsigned long, unsigned long*);

static unsigned trial, readYields, decompressYields, payloads, chunkCount, releasedChunks, freed, tokens[8];
static unsigned enters, leaves, releases, relocks, clears, buffersCleared;
static unsigned char chunkTokens[5];
static bool allocatorHeld, destroyed;
static void* originals[4];          // the installer's four event handles (closed by the row)
static void* watch[4];              // our duplicates of them (still open)
static _RTL_CRITICAL_SECTION* section;
static volatile bool *readFinished, *decompressFinished, *exitRequested;

static void require(bool success) {
    if (!success) {
        fprintf(stderr, "009c5170_TEST FAIL trial=%u enters=%u leaves=%u releases=%u relocks=%u freed=%u\n",
                trial, enters, leaves, releases, relocks, freed);
        exit(1);
    }
}
static bool signalled(int i) { return WaitForSingleObject(watch[i], 0) == 0; }
static bool closed(int i) { unsigned long flags; return GetHandleInformation(originals[i], &flags) == 0; }
static bool ownedHere() { return section->OwningThread == (void*)GetCurrentThreadId() && section->RecursionCount == 1; }

// The string trees are empty: their erase leaves (0x004ABA70 and its map twin) must not run.
namespace std {
template<> void _Rb_tree<CCharString, CCharString, _Identity<CCharString>, less<CCharString>, allocator<CCharString> >::_M_erase(
    _Rb_tree_node<CCharString>*) { require(false); }
template<> void _Rb_tree<CCharString, pair<const CCharString, CCharString>, _Select1st<pair<const CCharString, CCharString> >,
    less<CCharString>, allocator<pair<const CCharString, CCharString> > >::_M_erase(
    _Rb_tree_node<pair<const CCharString, CCharString> >*) { require(false); }
// 0x009C6D60: destroy each chunk.
template<> void __fastcall __destroy_aux<CFileInstaller::CBufferChunk*>(CFileInstaller::CBufferChunk* first,
    CFileInstaller::CBufferChunk* last, const __false_type&) {
    for (; first != last; ++first) first->~CBufferChunk();
}
}
// ~CBufferChunk: the body the landed 0x009C6D60 expands.
CFileInstaller::CBufferChunk::~CBufferChunk() { if (Mem) CMemoryAllocator::Deallocate(Mem); }

// CCriticalSectionLock: the landed rows' bodies, counted.
CCriticalSectionLock::CCriticalSectionLock(_RTL_CRITICAL_SECTION& cs, bool tryOnly) : CriticalSection(cs) {
    require(&cs == section && !tryOnly);
    EnterCriticalSection(&cs); Locked = true; ++enters;
}
CCriticalSectionLock::~CCriticalSectionLock() {
    require(ownedHere() && signalled(0) && signalled(1) && *readFinished && *decompressFinished);
    for (int i = 0; i < 4; ++i) require(closed(i));          // all four handles closed while the lock is held
    if (Locked) { LeaveCriticalSection(&CriticalSection); ++leaves; }
}
void CCriticalSectionLock::Release() {
    require(Locked && ownedHere() && signalled(0) && signalled(1) && *exitRequested);
    LeaveCriticalSection(&CriticalSection); Locked = false; ++leaves; ++releases;
}
void CCriticalSectionLock::Lock() {
    require(!Locked);
    EnterCriticalSection(&CriticalSection); Locked = true; ++enters; ++relocks;
}

static void FABLE_FASTCALL releasePayload(void* cookie);
CFileInstaller::CBufferChunk::CBufferChunk() : Mem(0), Used(false), IsInput(false) { }
CFileInstaller::CFileInstaller() {
    ThreadFinished = readYields == 0;
    DecompressionThreadFinished = decompressYields == 0;
    ExitThread = false;
    readFinished = &ThreadFinished;
    decompressFinished = &DecompressionThreadFinished;
    exitRequested = &ExitThread;
    section = &CriticalSection;
    InitializeCriticalSection(&CriticalSection);
    Event = CreateEventA(0, 1, 0, 0);
    DecompressionEvent = CreateEventA(0, 1, 0, 0);
    PauseStartEvent = CreateEventA(0, 1, 0, 0);
    PauseFinishEvent = CreateEventA(0, 1, 0, 0);
    originals[0] = Event; originals[1] = DecompressionEvent; originals[2] = PauseStartEvent; originals[3] = PauseFinishEvent;
    for (int h = 0; h < 4; ++h) require(originals[h] && DuplicateHandle(GetCurrentProcess(), originals[h], GetCurrentProcess(), &watch[h], 0, 0, 2));
    for (unsigned c = 0; c < chunkCount; ++c) {
        CBufferChunk chunk;
        BufferChunks.push_back(chunk);
    }
    for (unsigned c = 0; c < chunkCount; ++c) {
        chunkTokens[c] = 0;
        if ((trial + c) & 1) BufferChunks[c].Mem = &chunkTokens[c];
    }
    for (unsigned i = 0; i < payloads; ++i) {
        tokens[i] = 0;
        CCountedPointer<const CFileInfo> value;
        value.Info = new CCPPointerInfo(1, releasePayload, &tokens[i]);
        FilesToCopy.push_back(value);
        if ((trial + i) & 1) FilesToFinish.push_back(value);
    }
}
// 0x009C5110 ClearBuffers: called first, under the lock, before any signal.
void CFileInstaller::ClearBuffers() {
    require(ownedHere() && !ExitThread && !buffersCleared && !signalled(0) && !signalled(1) && enters == 1);
    ++buffersCleared;
}
// The payload deleter: members are destroyed after every handle is closed and the lock is gone.
static void FABLE_FASTCALL releasePayload(void* cookie) {
    unsigned* value = static_cast<unsigned*>(cookie);
    require(leaves == enters && value >= tokens && value < tokens + payloads && *value == 0);
    for (int i = 0; i < 4; ++i) require(closed(i));
    *value = 1;
    ++freed;
}

// A worker: wait for its event, yield a few times, then take the installer's lock (only possible while the destructor has
// released it in its wait loop) and set its finished flag.
struct Worker { int event; unsigned yields; volatile bool** flag; };
static unsigned long __stdcall workerMain(void* p) {
    Worker* w = static_cast<Worker*>(p);
    require(WaitForSingleObject(watch[w->event], 10000) == 0);
    for (unsigned i = 0; i < w->yields; ++i) Sleep(0);
    EnterCriticalSection(section);
    require(*exitRequested && !**w->flag);
    **w->flag = true;
    LeaveCriticalSection(section);
    return 0;
}

int main() {
    unsigned loops = 0, payloadTotal = 0, chunkTotal = 0;
    for (trial = 0; trial < 216; ++trial) {
        readYields = trial % 3;
        decompressYields = (trial / 3) % 3;
        payloads = (trial / 9) % 9;
        chunkCount = (trial / 4) % 6;
        enters = leaves = releases = relocks = buffersCleared = freed = releasedChunks = 0;
        allocatorHeld = false;
        Worker workers[2] = { { 0, readYields, &readFinished }, { 1, decompressYields, &decompressFinished } };
        void* threads[2] = { 0, 0 };
        CFileInstaller* heap = (trial & 1) ? new CFileInstaller : 0;
        char stackSpace[sizeof(CFileInstaller) + 8];
        CFileInstaller* installer = heap;
        if (!heap) installer = new (stackSpace) CFileInstaller;   // a stack object, destroyed by an explicit call below
        if (readYields) threads[0] = CreateThread(0, 0, workerMain, &workers[0], 0, 0);
        if (decompressYields) threads[1] = CreateThread(0, 0, workerMain, &workers[1], 0, 0);
        if (heap) {
            CTBaseSingleton<CFileInstaller>* base = heap;
            delete base;                                           // virtual: the row's scalar-deleting destructor
        } else {
            installer->~CFileInstaller();
        }
        for (int t = 0; t < 2; ++t) if (threads[t]) { require(WaitForSingleObject(threads[t], 10000) == 0); CloseHandle(threads[t]); }
        require(buffersCleared == 1 && enters == leaves && releases == relocks && enters == 1 + releases);
        require((readYields || decompressYields) ? releases >= 1 : releases == 0);
        require(signalled(0) && signalled(1) && !signalled(2) && !signalled(3));
        for (int i = 0; i < 4; ++i) { require(closed(i)); CloseHandle(watch[i]); }
        require(freed == payloads && !allocatorHeld);
        for (unsigned i = 0; i < payloads; ++i) require(tokens[i] == 1);
        for (unsigned c = 0; c < chunkCount; ++c) require(chunkTokens[c] == ((trial + c) & 1));
        loops += releases; payloadTotal += freed; chunkTotal += releasedChunks;
    }
    printf("216 shutdowns, %u lock releases in the wait loop, %u payloads released, %u buffer chunks released\n", loops, payloadTotal, chunkTotal);
    printf("009c5170_TEST PASS\n");
    return 0;
}

// Empty string trees and the empty ActiveFiles list must never reach these leaves.
CCharString::~CCharString() { require(false); }
CFileInstaller::CActiveFile::~CActiveFile() { require(false); }
CCompressorZlib::~CCompressorZlib() { abort(); }
void CACompressor::SetQuality(float) { abort(); }
void CACompressor::CompressAsImage(void*,unsigned long,void*,unsigned long,long,long,long,CCompressionInfo&) { abort(); }
void CACompressor::Compress(void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
void CACompressor::Decompress(void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
void CCompressorZlib::CompressAsImage(const void*,unsigned long,void*,unsigned long,long,long,long,CCompressionInfo&) { abort(); }
void CCompressorZlib::Compress(const void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }
void CCompressorZlib::Decompress(const void*,unsigned long,void*,unsigned long,CCompressionInfo&) { abort(); }

// Codex's CMemoryAllocator fixture (the allocator boundaries the chunk destructor reaches), folded into this TU.
CMemoryAllocator* CMemoryAllocator::PMemoryAllocator;
bool CMemoryAllocator::DestroyWhenEmpty;
void __fastcall CMemoryAllocator::EnterSynchronisation() {
    static CMemoryAllocator allocator;
    PMemoryAllocator = &allocator;
    require(!allocatorHeld && freed == payloads && leaves == enters);
    allocatorHeld = true;
}
void __fastcall CMemoryAllocator::LeaveSynchronisation() { require(allocatorHeld); allocatorHeld = false; }
void CMemoryAllocator::InternalDeallocate(void* raw) {
    unsigned char* value = static_cast<unsigned char*>(raw);
    require(allocatorHeld && value >= chunkTokens && value < chunkTokens + chunkCount && !*value);
    *value = 1;
    ++releasedChunks;
}
unsigned long CMemoryAllocator::GetNoAllocations() { abort(); return 0; }
CMemoryAllocator::~CMemoryAllocator() { }
void __fastcall CMemoryAllocator::operator delete(void*) { abort(); }

// The list clears (0x009C6CC0 / 0x009C71A0): the shared STLport _list.c body, instantiated here.
template void std::_List_base<CCountedPointer<const CFileInstaller::CFileInfo>,
    std::allocator<CCountedPointer<const CFileInstaller::CFileInfo> > >::clear();
template void std::_List_base<CFileInstaller::CActiveFile, std::allocator<CFileInstaller::CActiveFile> >::clear();