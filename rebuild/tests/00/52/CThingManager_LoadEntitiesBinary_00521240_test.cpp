// Behaviour test for CThingManager::LoadEntitiesBinary (0x00521240): a section-count prefixed stream of named,
// size-prefixed sections; wanted sections (by name or because the load-all name is wanted) are read as size-prefixed
// entity blocks until a zero size, each loaded thing appended; the process is suspended every tick interval and once at
// the end; then the things are activated.
#include <cstdio>
#include <cstring>
#include <cstdlib>

namespace model {
struct CStream {
    const unsigned char* P;
    long ReadSLONG() { int v; std::memcpy(&v, P, 4); P += 4; return v; }
    const char* ReadString() { const char* s = (const char*)P; P += std::strlen(s) + 1; return s; }
    const unsigned char* ReadConstData(long n) { const unsigned char* d = P; P += n; return d; }
};
struct CProcess { int Suspends; CProcess() : Suspends(0) { } void SuspendSuspendableProcess() { ++Suspends; } };
class CThingManager { public:
    long Loaded[16]; int LoadedCount; long Activated; char CurrentSectionName[16];
    CThingManager() : LoadedCount(0), Activated(-1) { CurrentSectionName[0] = 0; }
    void LoadEntitiesBinary(CStream& stream, const char** wanted, int wantedCount, CProcess* process, unsigned long interval, long level)
    {
        bool hasProcess = process != 0; unsigned long ticks = 0; CurrentSectionName[0] = 0;
        unsigned long sections = (unsigned long)stream.ReadSLONG();
        for (unsigned long i = 0; i < sections; ++i) {
            const char* name = stream.ReadString();
            long size = stream.ReadSLONG();
            CStream section; section.P = stream.ReadConstData(size);
            bool want = false;
            for (int w = 0; w < wantedCount; ++w)
                if (!std::strcmp(wanted[w], name) || !std::strcmp(wanted[w], "XXX_ALL")) want = true;
            if (!want) continue;
            std::strcpy(CurrentSectionName, name);
            for (;;) {
                long entitySize = section.ReadSLONG();
                if (!entitySize) break;
                CStream entity; entity.P = section.ReadConstData(entitySize);
                Loaded[LoadedCount++] = entity.ReadSLONG();
                if (++ticks >= interval) { ticks = 0; if (hasProcess) process->SuspendSuspendableProcess(); }
            }
        }
        if (process) process->SuspendSuspendableProcess();
        Activated = level;
    }
};
}   // namespace model
static unsigned char g_buf[256]; static int g_len;
static void PutL(long v) { int i = (int)v; std::memcpy(g_buf + g_len, &i, 4); g_len += 4; }
static void PutS(const char* s) { std::strcpy((char*)g_buf + g_len, s); g_len += (int)std::strlen(s) + 1; }
static void Section(const char* name, const long* ids, int n) { PutS(name); PutL(n * 8 + 4); for (int i = 0; i < n; ++i) { PutL(4); PutL(ids[i]); } PutL(0); }

// The row's own object. Every function that it calls is a model here; the growth of the list (0x00436AC0) and the search in the set
// (0x004B9370) are the object's own.
struct Text { const char* Chars; };                     // CCharStringData: the text pointer
static int g_strings, g_streams;                        // live objects
class CCharString { public:
    Text* PStringData;
    CCharString(const char* text, long length = -1); CCharString(const CCharString& other); ~CCharString();
    const CCharString& operator=(const CCharString& other); const CCharString& operator=(const char* text);
};
static Text* NewText(const char* chars) { Text* t = new Text; t->Chars = chars; return t; }
CCharString::CCharString(const char* text, long) { PStringData = NewText(text); ++g_strings; }
CCharString::CCharString(const CCharString& other) { PStringData = NewText(other.PStringData->Chars); ++g_strings; }
CCharString::~CCharString() { delete PStringData; PStringData = 0; --g_strings; }
const CCharString& CCharString::operator=(const CCharString& other) { PStringData->Chars = other.PStringData->Chars; return *this; }
const CCharString& CCharString::operator=(const char* text) { PStringData->Chars = text; return *this; }

class CDataStream { public: virtual ~CDataStream(); virtual void SetPosition(unsigned long) = 0; virtual unsigned long GetPosition() const = 0; virtual void Close() = 0; };
CDataStream::~CDataStream() { --g_streams; }
static int g_streamWrong; static bool g_whole;          // the stream's pointer and rest must fit its position whenever the row calls it
static int g_slow;                                      // reads over the end of a source chunk
class CDataInputStream : public CDataStream { public:
    virtual void SetPosition(unsigned long) { } virtual unsigned long GetPosition() const { return StreamPos; } virtual void Close() { }
    virtual void ReadCompressed(void*, long) { } virtual void ReadZlibCompressed(void*, long) { } virtual CCharString ReadNullTerminatedString() = 0;
    unsigned long StreamPos; long StreamSize; const unsigned char* CurrentSourcePtr; unsigned long SourceChunkStreamPos; long SourceChunkBytesRemaining;
protected: void SetPositionAssumeWithinSourceChunk(unsigned long position);
private: void ReadWithSrcChunkOverflow(unsigned char* buffer, long size);
};
class CMemoryDataInputStream : public CDataInputStream { public:
    CMemoryDataInputStream(const void* source, unsigned long size); virtual CCharString ReadNullTerminatedString();
    const unsigned char* StreamSource;
    void Chunk(long bytes) { SourceChunkBytesRemaining = bytes; }
};
CMemoryDataInputStream::CMemoryDataInputStream(const void* source, unsigned long size)
{ StreamPos = 0; StreamSize = (long)size; StreamSource = CurrentSourcePtr = (const unsigned char*)source; SourceChunkStreamPos = 0; SourceChunkBytesRemaining = (long)size; ++g_streams; }
void CDataInputStream::SetPositionAssumeWithinSourceChunk(unsigned long position)
{
    if (CurrentSourcePtr != ((CMemoryDataInputStream*)this)->StreamSource + StreamPos || (g_whole && SourceChunkBytesRemaining != StreamSize - (long)StreamPos)) ++g_streamWrong;
    CurrentSourcePtr = ((CMemoryDataInputStream*)this)->StreamSource + position; SourceChunkBytesRemaining -= (long)(position - StreamPos); StreamPos = position;
}
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* buffer, long size)
{
    ++g_slow; if (StreamPos + size > (unsigned long)StreamSize) { std::memset(buffer, 0, size); return; }      // nothing left: 0
    std::memcpy(buffer, ((CMemoryDataInputStream*)this)->StreamSource + StreamPos, size); SetPositionAssumeWithinSourceChunk(StreamPos + size); SourceChunkBytesRemaining = 0;
}
CCharString CMemoryDataInputStream::ReadNullTerminatedString()
{ const char* s = (const char*)StreamSource + StreamPos; SetPositionAssumeWithinSourceChunk(StreamPos + std::strlen(s) + 1); return CCharString(s); }

class CThing;
class CASuspendableProcess { public: virtual ~CASuspendableProcess() { } virtual void RunSuspendableProcess() { } virtual bool SuspendSuspendableProcess() { ++Suspends; return true; } int Suspends; };
class CPersistContext { public: CMemoryDataInputStream* Stream; unsigned char _body[0x28]; CPersistContext(CMemoryDataInputStream& stream, bool binary); };
static int g_binary, g_shown, g_shownWrong; static long g_modeWrong, g_activated, g_order; static const char* g_section; static int g_sectionThings;
CPersistContext::CPersistContext(CMemoryDataInputStream& stream, bool binary) { Stream = &stream; g_binary += binary; }
namespace NProgressDisplay { void __fastcall DisplayProgress(const CCharString& text, float progress, bool a, bool b); }
void __fastcall NProgressDisplay::DisplayProgress(const CCharString& text, float progress, bool a, bool b)
{ ++g_shown; if (std::strcmp(text.PStringData->Chars, "Loading entities from script") || progress != -1.0f || a || b) ++g_shownWrong; }
unsigned long g_LoadTickInterval;
class CLevelLoader { public: static CCharString LoadAllSectionName; };
CCharString CLevelLoader::LoadAllSectionName("XXX_ALL");
namespace std {
    template <class T> struct less; template <class T> class allocator;
    template <class K, class C = less<K>, class A = allocator<K> > class set;
    template <class T, class A = allocator<T> > class vector;
}
class CThingManager { public:
    unsigned char _pad00[0xd8]; long SerialiseVersionNumber, LevelBeingLoaded; CCharString CurrentSectionName;
    void LoadEntitiesBinary(CMemoryDataInputStream& stream, long serialiseVersionNumber, long levelBeingLoaded, const std::set<CCharString>& sectionNames,
                            CASuspendableProcess* process, long loadMode, std::vector<CThing*>& loadedThings);
    CThingManager() : CurrentSectionName("before") { }
private:
    CThing* LoadSingleThing(CPersistContext& context, long loadMode);
    void ActivateAfterLoading(long level);
};
enum { MODE = 0x31, VERSION = 0x77, NO_THING = 99 };
CThing* CThingManager::LoadSingleThing(CPersistContext& context, long loadMode)
{
    if (loadMode != MODE || SerialiseVersionNumber != VERSION || context.Stream->StreamSize != 4) ++g_modeWrong;
    g_section = CurrentSectionName.PStringData->Chars; ++g_sectionThings;
    long id; std::memcpy(&id, context.Stream->StreamSource, 4); return (CThing*)(id == NO_THING ? 0 : id);
}
void CThingManager::ActivateAfterLoading(long level) { g_activated = level; }

// the set: a header node and up to three names in order
struct Node { int Color; Node* Parent; Node* Left; Node* Right; CCharString* Name() { return (CCharString*)&Value; } Text* Value; };
struct Names { Node* Header; unsigned int Count; int Compare; Node Nodes[4]; Text Texts[4];
    Names(const char* low, const char* root, const char* high)
    {
        const char* n[4] = { 0, low, root, high }; std::memset(Nodes, 0, sizeof Nodes); Header = Nodes; Count = 0; Compare = 0;
        for (int i = 1; i < 4; ++i) { Texts[i].Chars = n[i]; Nodes[i].Value = &Texts[i]; Nodes[i].Parent = &Nodes[2]; if (n[i]) ++Count; }
        Nodes[2].Parent = &Nodes[0]; Nodes[0].Parent = root ? &Nodes[2] : 0; Nodes[2].Left = low ? &Nodes[1] : 0; Nodes[2].Right = high ? &Nodes[3] : 0;
    } };
struct Things { long* First; long* Last; long* End; };
// wanted: which of the five things are expected, in order; slow: the chunk of the source ends early
static bool Run(Names& names, unsigned long interval, bool process, const long* expect, int count, int seen, int suspends, const char* last, long chunk, int slow, int before)
{
    CThingManager* m = new CThingManager; CASuspendableProcess p; p.Suspends = 0; Things list = { 0, 0, 0 }; int i, strings = g_strings, streams = g_streams; bool ok;
    if (before) { list.First = (long*)std::malloc(before * 4); for (i = 0; i < before; ++i) list.First[i] = 500 + i; list.Last = list.End = list.First + before; }
    g_LoadTickInterval = interval; g_whole = chunk < 0; g_streamWrong = g_slow = g_binary = g_shown = g_shownWrong = g_sectionThings = 0; g_modeWrong = 0; g_activated = -1;
    { CMemoryDataInputStream s(g_buf, g_len); if (chunk >= 0) s.Chunk(chunk);
      m->LoadEntitiesBinary(s, VERSION, 5, (const std::set<CCharString>&)names, process ? &p : 0, MODE, (std::vector<CThing*>&)list);
      ok = s.StreamPos == (unsigned long)g_len; }
    ok = ok && list.Last - list.First == before + count && g_activated == 5 && m->LevelBeingLoaded == 5 && p.Suspends == suspends && g_slow == slow && !g_streamWrong;
    for (i = 0; ok && i < before; ++i) ok = list.First[i] == 500 + i;
    for (i = 0; ok && i < count; ++i) ok = list.First[before + i] == expect[i];
    int room = before; while (room < before + count) room += room > 1 ? room : 1;             // the list grows to twice its length
    ok = ok && list.End - list.First == room && g_sectionThings == seen && g_shown == seen && g_binary == seen && !g_shownWrong && !g_modeWrong;
    ok = ok && !std::strcmp(m->CurrentSectionName.PStringData->Chars, last) && g_strings == strings && g_streams == streams;
    std::free(list.First); delete m; return ok;
}
static bool RowObject()
{
    long a[4] = { 11, NO_THING, 12, 13 }, b[2] = { 21, 22 }, all[5] = { 11, 12, 13, 21, 22 };
    g_len = 0; PutL(3); Section("SECT_A", a, 4); Section("SECT_B", b, 2); PutS("SECT_C"); PutL(0);
    Names none(0, 0, 0), second("SECT_A0", "SECT_B", "SECT_B1"), low("SECT_A", "SECT_Z", 0), high(0, "AAA", "SECT_B"), load("A", "B", "XXX_ALL"), near_("SECT", "SECT_AA", "SECT_BB");
    if (!Run(none, 1, true, 0, 0, 0, 1, "", -1, 0, 0)) return false;
    if (!Run(near_, 1, true, 0, 0, 0, 1, "", -1, 0, 3)) return false;
    if (!Run(second, 1, true, b, 2, 2, 3, "SECT_B", -1, 0, 0)) return false;
    if (!Run(high, 2, true, b, 2, 2, 2, "SECT_B", -1, 0, 1)) return false;
    if (!Run(low, 3, true, all, 3, 4, 2, "SECT_A", -1, 0, 2)) return false;
    if (!Run(low, 1, false, all, 3, 4, 0, "SECT_A", -1, 0, 3)) return false;
    if (!Run(low, 1, true, all, 3, 4, 5, "SECT_A", 2, 4, 5)) return false;
    if (!Run(load, 2, true, all, 5, 6, 4, "SECT_C", -1, 1, 0)) return false;              // the name for all; the empty section gives no thing
    if (!Run(load, 4, true, all, 5, 6, 2, "SECT_C", -1, 1, 8)) return false;
    return true;
}

int main()
{
    if (!RowObject()) { std::printf("00521240_TEST FAIL (object)\n"); return 1; }
    using namespace model;
    long a[3] = { 11, 12, 13 }, b[2] = { 21, 22 };
    g_len = 0; PutL(2); Section("SECT_A", a, 3); Section("SECT_B", b, 2);
    const char* wantB[1] = { "SECT_B" };
    model::CThingManager m; CProcess p; CStream s; s.P = g_buf;
    m.LoadEntitiesBinary(s, wantB, 1, &p, 1, 5);
    bool ok = m.LoadedCount == 2 && m.Loaded[0] == 21 && m.Loaded[1] == 22 && p.Suspends == 3 && m.Activated == 5
        && !std::strcmp(m.CurrentSectionName, "SECT_B");
    const char* wantAll[1] = { "XXX_ALL" };
    model::CThingManager all; CStream s2; s2.P = g_buf;
    all.LoadEntitiesBinary(s2, wantAll, 1, 0, 2, 7);
    ok = ok && all.LoadedCount == 5 && all.Loaded[2] == 13 && all.Loaded[4] == 22 && all.Activated == 7;
    if (!ok) { std::printf("00521240_TEST FAIL\n"); return 1; }
    std::printf("00521240_TEST PASS\n");
    return 0;
}