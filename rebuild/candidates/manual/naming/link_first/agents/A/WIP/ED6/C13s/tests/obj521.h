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
{ CurrentSourcePtr = ((CMemoryDataInputStream*)this)->StreamSource + position; SourceChunkBytesRemaining -= (long)(position - StreamPos); StreamPos = position; }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* buffer, long size)
{ ++g_slow; std::memcpy(buffer, ((CMemoryDataInputStream*)this)->StreamSource + StreamPos, size); SetPositionAssumeWithinSourceChunk(StreamPos + size); SourceChunkBytesRemaining = 0; }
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
    g_LoadTickInterval = interval; g_slow = g_binary = g_shown = g_shownWrong = g_sectionThings = 0; g_modeWrong = 0; g_activated = -1;
    { CMemoryDataInputStream s(g_buf, g_len); if (chunk >= 0) s.Chunk(chunk);
      m->LoadEntitiesBinary(s, VERSION, 5, (const std::set<CCharString>&)names, process ? &p : 0, MODE, (std::vector<CThing*>&)list);
      ok = s.StreamPos == (unsigned long)g_len; }
    ok = ok && list.Last - list.First == before + count && g_activated == 5 && m->LevelBeingLoaded == 5 && p.Suspends == suspends && g_slow == slow;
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
    if (!Run(second, 1, true, b, 2, 2, 3, "SECT_B", 2, 4, 5)) return false;
    return true;
}

