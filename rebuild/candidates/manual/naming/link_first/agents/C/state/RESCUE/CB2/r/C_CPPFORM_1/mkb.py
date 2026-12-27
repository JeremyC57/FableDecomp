import os
B=os.environ['L']+'/r/C_CPPFORM_1/b/'
def w(a,head,sub,body): open(B+a+'.cpp','w').write('// Behaviour test for 0x%s, %s. It links the row\'s object.\n%s\n%s\n'%(a.upper(),head,sub,body.strip('\n').replace('END','    std::printf("%s_TEST PASS\\n");\n    return 0;\n}'%a).replace('FAILS','{ std::printf("%s_TEST FAIL line %%d\\n", __LINE__); return 1; }'%a)))
region='''struct Region { int Id; };
struct Quest { unsigned char Before[0x10]; const Region** First; const Region** Last; const Region** End; unsigned char Between[0x14]; struct Text* Name; };
struct Node { Node* Next; Node* Prev; Quest* Data; void* Info; };
struct Text { const char* Characters; int Length; long References; };
struct Manager { unsigned char Before[0x38]; Node* Quests; unsigned char Between[0x10]; Text** FirstName; Text** LastName; Text** EndNames; };
typedef char QuestLayout[sizeof(Quest) == 0x34 && sizeof(Manager) == 0x58 ? 1 : -1];
'''
w('004afd80','CQuestManager::CActiveQuest::ContainsRegion(region)','// A region is in the list when its address is, not when its contents are the same; the search stops at the end of the list.\n//@T @ContainsRegion@12 ?ContainsRegion@CActiveQuest@CQuestManager@@QBE_NABVCRegion@@@Z\n//@K _malloc _free _memmove',region+'''extern "C" bool __fastcall ContainsRegion(const Quest* quest, int, const Region* region);

int main()
{
    static Region regions[12];   // all with the same contents
    const Region* list[12];
    for (int i = 0; i < 12; ++i) list[i] = &regions[i];
    for (int count = 0; count < 12; ++count) {
        Quest quest, same;
        std::memset(&quest, 0xCD, sizeof quest);
        quest.First = list; quest.Last = list + count; quest.End = list + 12; same = quest;
        for (int i = 0; i < 12; ++i) if (ContainsRegion(&quest, 0, &regions[i]) != (i < count)) FAILS
        if (std::memcmp(&quest, &same, sizeof same)) FAILS
    }
END''')
w('004afdd0','CQuestManager::IsActiveQuestInRegion(region)','// It is true when any quest of the list of active quests has the region, wherever that quest stands, and false for an empty list.\n//@T @IsActiveQuestInRegion@12 ?IsActiveQuestInRegion@CQuestManager@@QBE_NABVCRegion@@@Z\n//@K _malloc _free _memmove',region+'''extern "C" bool __fastcall IsActiveQuestInRegion(const Manager* manager, int, const Region* region);

int main()
{
    static Region regions[7];
    const Region* list[7];
    for (int i = 0; i < 7; ++i) list[i] = &regions[i];
    Quest quests[3];
    std::memset(quests, 0xCD, sizeof quests);
    quests[0].First = list; quests[0].Last = list + 2;           // regions 0 and 1
    quests[1].First = quests[1].Last = list + 2;                 // none
    quests[2].First = list + 2; quests[2].Last = list + 6;       // regions 2 to 5
    for (int count = 0; count <= 3; ++count) {
        Node head, nodes[3]; Manager manager;
        std::memset(&manager, 0xCD, sizeof manager); std::memset(&head, 0, sizeof head);
        manager.Quests = &head;
        Node* last = &head;
        for (int i = 0; i < count; ++i) { nodes[i].Data = &quests[i]; nodes[i].Info = 0; nodes[i].Prev = last; last->Next = &nodes[i]; last = &nodes[i]; }
        last->Next = &head; head.Prev = last;
        for (int r = 0; r < 7; ++r) if (IsActiveQuestInRegion(&manager, 0, &regions[r]) != ((count > 0 && r < 2) || (count > 2 && r > 1 && r < 6))) FAILS
    }
END''')
w('004b01b0','CQuestManager::IsRegionValidInRegionLockingMode(region)','// The quests are those named in the list of quests between their start and end screens. A region is valid when one of them has it, or when none of them\n// has any region; a name that belongs to no active quest counts for nothing.\n//@T @IsRegionValid@12 ?IsRegionValidInRegionLockingMode@CQuestManager@@QBE_NABVCRegion@@@Z\n//@K _malloc _free _memmove',region+'''extern "C" bool __fastcall IsRegionValid(const Manager* manager, int, const Region* region);

int main()
{
    static Region regions[4];
    const Region* list[4] = { &regions[0], &regions[1], &regions[2], &regions[3] };
    // Active quests: "One" with region 0, "Two" with none, "Six" with regions 1 and 2. The names in the manager's list are other objects with the same text.
    Text names[3] = { { "One", 3, 1 }, { "Two", 3, 1 }, { "Six", 3, 1 } }, asked[4] = { { "One", 3, 1 }, { "Two", 3, 1 }, { "Six", 3, 1 }, { "Gone", 4, 1 } };
    Quest quests[3];
    std::memset(quests, 0xCD, sizeof quests);
    quests[0].First = list; quests[0].Last = list + 1;
    quests[1].First = quests[1].Last = list;
    quests[2].First = list + 1; quests[2].Last = list + 3;
    Node head, nodes[3];
    std::memset(&head, 0, sizeof head);
    for (int i = 0; i < 3; ++i) { quests[i].Name = &names[i]; nodes[i].Data = &quests[i]; nodes[i].Info = 0; nodes[i].Next = i < 2 ? &nodes[i + 1] : &head; nodes[i].Prev = i ? &nodes[i - 1] : &head; }
    head.Next = &nodes[0]; head.Prev = &nodes[2];
    for (int mask = 0; mask < 16; ++mask) {          // every choice of the four names
        Text* asks[4]; int count = 0;
        for (int i = 0; i < 4; ++i) if (mask & (1 << i)) asks[count++] = &asked[i];
        Manager manager;
        std::memset(&manager, 0xCD, sizeof manager);
        manager.Quests = &head; manager.FirstName = asks; manager.LastName = asks + count; manager.EndNames = asks + 4;
        bool one = (mask & 1) != 0, six = (mask & 4) != 0;
        for (int r = 0; r < 4; ++r) {
            bool expected = (one && r == 0) || (six && (r == 1 || r == 2)) || (!one && !six);
            if (IsRegionValid(&manager, 0, &regions[r]) != expected) FAILS
        }
    }
END''')
chunk='''struct Chunk { const void* Table; char Type[5]; char Pad[3]; void* Parent; unsigned long Rest[8]; };   // Rest: +0x10, the members of the derived class
typedef char ChunkLayout[sizeof(Chunk) == 0x30 ? 1 : -1];
'''
base='''static Chunk* g_base;
static int g_bases;
extern "C" void* __fastcall BaseConstruct(Chunk* chunk) { g_base = chunk; ++g_bases; return chunk; }
'''
ctor='//@S ??0CBaseClassNonCopyable@@IAE@XZ @BaseConstruct@4\n//@K _malloc _free __purecall ??2@YAPAXI@Z ??3@YAXPAX@Z ??_V@YAXPAX@Z ___security_cookie @__security_check_cookie@4'
types='    static const char* const types[4] = { "VERT", "AOBJXYZ", "A\\0BC", "" };   // four characters are taken, whatever stands behind them\n    static char text[4][8];\n    for (int i = 0; i < 4; ++i) std::memcpy(text[i], i == 2 ? "A\\0BCDEF" : i == 1 ? "AOBJXYZ" : i == 0 ? "VERTEX" : "\\0\\0\\0\\0abc", i == 0 ? 7 : 8);\n'
types='    static const char texts[4][9] = { "VERTEX", "AOBJ", "A\\0BCDEF", "\\0\\0\\0\\0abc" };   // four characters are taken, whatever they are\n'
w('00aa7590','CChunkedFileChunk::CChunkedFileChunk(type)','// The base is made once; the four characters of the type are copied and a zero stands behind them; there is no parent.\n//@T @Construct@12 ??0CChunkedFileChunk@@IAE@PBD@Z\n//@T _Table ??_7CChunkedFileChunk@@6B@\n'+ctor,chunk+'extern "C" Chunk* __fastcall Construct(Chunk* chunk, int, const char* type);\nextern "C" const void* const Table[];\n\n'+base+'''
int main()
{
'''+types+'''    for (int i = 0; i < 4; ++i) {
        Chunk chunk, before;
        std::memset(&chunk, 0xCD, sizeof chunk); before = chunk; g_base = 0; g_bases = 0;
        if (Construct(&chunk, 0, texts[i]) != &chunk || g_bases != 1 || g_base != &chunk || chunk.Table != Table) FAILS
        if (std::memcmp(chunk.Type, texts[i], 4) || chunk.Type[4] || chunk.Parent) FAILS
        if (std::memcmp(chunk.Pad, before.Pad, 3) || std::memcmp(chunk.Rest, before.Rest, sizeof before.Rest)) FAILS   // nothing else is written
    }
END''')
w('00aa76d0','CChunkedFileRawDataChunk::CChunkedFileRawDataChunk(type)','// A chunk of that type with the class table of the raw data chunk, without data.\n//@T @Construct@12 ??0CChunkedFileRawDataChunk@@QAE@PBD@Z\n//@T _Table ??_7CChunkedFileRawDataChunk@@6B@\n'+ctor,chunk+'extern "C" Chunk* __fastcall Construct(Chunk* chunk, int, const char* type);\nextern "C" const void* const Table[];\n\n'+base+'''
int main()
{
'''+types+'''    for (int i = 0; i < 4; ++i) {
        Chunk chunk, before;
        std::memset(&chunk, 0xCD, sizeof chunk); before = chunk; g_base = 0; g_bases = 0;
        if (Construct(&chunk, 0, texts[i]) != &chunk || g_bases != 1 || g_base != &chunk || chunk.Table != Table) FAILS
        if (std::memcmp(chunk.Type, texts[i], 4) || chunk.Type[4] || chunk.Parent || chunk.Rest[0] || chunk.Rest[1]) FAILS
        if (std::memcmp(chunk.Pad, before.Pad, 3) || std::memcmp(chunk.Rest + 2, before.Rest + 2, sizeof before.Rest - 8)) FAILS
    }
END''')
w('00aa8360','CChunkedFileSuperChunk::CChunkedFileSuperChunk(type)','// A chunk of that type with the class table of the super chunk, two empty arrays, and the search index at zero.\n//@T @Construct@12 ??0CChunkedFileSuperChunk@@IAE@PBD@Z\n//@T _Table ??_7CChunkedFileSuperChunk@@6B@\n'+ctor,chunk+'extern "C" Chunk* __fastcall Construct(Chunk* chunk, int, const char* type);\nextern "C" const void* const Table[];\n\n'+base+'''
int main()
{
'''+types+'''    for (int i = 0; i < 4; ++i) {
        Chunk chunk, before;
        std::memset(&chunk, 0xCD, sizeof chunk); before = chunk; g_base = 0; g_bases = 0;
        if (Construct(&chunk, 0, texts[i]) != &chunk || g_bases != 1 || g_base != &chunk || chunk.Table != Table) FAILS
        if (std::memcmp(chunk.Type, texts[i], 4) || chunk.Type[4] || chunk.Parent) FAILS
        for (int j = 0; j < 7; ++j) if (chunk.Rest[j]) FAILS      // both arrays (+0x10, +0x1C) and CurrentChunkIndex (+0x28)
        if (std::memcmp(chunk.Pad, before.Pad, 3) || chunk.Rest[7] != before.Rest[7]) FAILS
    }
END''')
w('00aa83b0','CChunkedFileSuperChunk::CChunkedFileSuperChunk(const CChunkedFileSuperChunk&)','// The copy has the type of the source and nothing else of it: no parent and two empty arrays; the search index is not written.\n//@T @Construct@12 ??0CChunkedFileSuperChunk@@AAE@ABV0@@Z\n//@T _Table ??_7CChunkedFileSuperChunk@@6B@\n'+ctor,chunk+'extern "C" Chunk* __fastcall Construct(Chunk* chunk, int, const Chunk* source);\nextern "C" const void* const Table[];\n\n'+base+'''
int main()
{
'''+types+'''    for (int i = 0; i < 4; ++i) {
        Chunk chunk, before, source, same;
        std::memset(&source, 0x5A, sizeof source); std::memcpy(source.Type, texts[i], 4);
        static int objects[2]; static unsigned long infos[2][3] = { { 1, 0, 0 }, { 1, 0, 0 } };          // both arrays of the source hold two chunks
        const void* held[2][4] = { { &objects[0], infos[0], &objects[1], infos[1] }, { &objects[1], infos[1], &objects[0], infos[0] } };
        for (int a = 0; a < 2; ++a) { source.Rest[3 * a] = (unsigned long)&held[a][0]; source.Rest[3 * a + 1] = source.Rest[3 * a + 2] = (unsigned long)(&held[a][0] + 4); }
        same = source;
        std::memset(&chunk, 0xCD, sizeof chunk); before = chunk; g_base = 0; g_bases = 0;
        if (Construct(&chunk, 0, &source) != &chunk || g_bases != 1 || g_base != &chunk || chunk.Table != Table) FAILS
        if (std::memcmp(chunk.Type, texts[i], 4) || chunk.Type[4] || chunk.Parent) FAILS
        for (int j = 0; j < 6; ++j) if (chunk.Rest[j]) FAILS      // both arrays (+0x10, +0x1C)
        if (chunk.Rest[6] != before.Rest[6] || chunk.Rest[7] != before.Rest[7] || std::memcmp(&source, &same, sizeof same)) FAILS
        if (infos[0][0] != 1 || infos[1][0] != 1) FAILS
    }
END''')
dt='//@S ??1CBaseClassNonCopyable@@MAE@XZ @BaseDestroy@4\n'
w('00aa75c0','CChunkedFileChunk::~CChunkedFileChunk()','// The object is a CChunkedFileChunk again, then the base is destroyed, once; nothing else is written.\n//@T @Destroy@4 ??1CChunkedFileChunk@@UAE@XZ\n//@T _Table ??_7CChunkedFileChunk@@6B@\n'+dt+'//@K _malloc _free __purecall ??2@YAPAXI@Z ??3@YAXPAX@Z ??_V@YAXPAX@Z ___security_cookie @__security_check_cookie@4',chunk+'''extern "C" void __fastcall Destroy(Chunk* chunk);
extern "C" const void* const Table[];

static Chunk* g_base;
static const void* g_table;
static int g_bases;
extern "C" void __fastcall BaseDestroy(Chunk* chunk) { g_base = chunk; g_table = chunk->Table; ++g_bases; }

int main()
{
    Chunk chunk, before;
    std::memset(&chunk, 0xCD, sizeof chunk); before = chunk;
    Destroy(&chunk);
    if (g_bases != 1 || g_base != &chunk || g_table != Table) FAILS
    before.Table = chunk.Table;
    if (std::memcmp(&chunk, &before, sizeof chunk)) FAILS
END''')
w('00aa8490','CChunkedFileSuperChunk::~CChunkedFileSuperChunk()','// First the sub-chunks are taken out, while both arrays are whole; then every element of both arrays lets go of its chunk, both blocks are freed,\n// and the base is destroyed as that of a CChunkedFileChunk.\n//@T @Destroy@4 ??1CChunkedFileSuperChunk@@UAE@XZ\n//@T _Table ??_7CChunkedFileSuperChunk@@6B@\n//@T _BaseTable ??_7CChunkedFileChunk@@6B@\n'+dt+'//@S ?RemoveAllSubChunks@CChunkedFileSuperChunk@@QAEXXZ @RemoveAll@4\n//@K _malloc _free __purecall ??2@YAPAXI@Z ??3@YAXPAX@Z ??_V@YAXPAX@Z ___security_cookie @__security_check_cookie@4','''struct Info { unsigned long References; void (__fastcall* Delete)(void* data); void* Data; };
struct Pointer { void* Data; Info* Count; };
struct Super { const void* Table; char Type[8]; void* Parent; Pointer* First[2][3]; unsigned long Index; };   // First[i]: begin, end and end of the block of array i, 0x0C bytes each
typedef char SuperLayout[sizeof(Super) == 0x2C ? 1 : -1];
extern "C" void __fastcall Destroy(Super* chunk);
extern "C" const void* const Table[];
extern "C" const void* const BaseTable[];

static Super g_chunk;
static Pointer g_arrays[2][3];
static Info g_infos[4];
static int g_objects[4], g_deleted[4], g_infoFrees[4], g_frees[2], g_step, g_bad;
static void __fastcall DeleteObject(void* data)
{
    if (g_step != 1) g_bad = 1;
    for (int i = 0; i < 4; ++i) if (data == &g_objects[i]) { ++g_deleted[i]; return; }
    g_bad = 1;
}
extern "C" void __fastcall RemoveAll(Super* chunk)
{
    if (chunk != &g_chunk || g_step != 0 || chunk->Table != Table || g_infos[1].References != 2 || g_frees[0] || g_frees[1]) g_bad = 1;
    g_step = 1;
}
extern "C" void __fastcall BaseDestroy(Super* chunk)
{
    if (chunk != &g_chunk || g_step != 1 || chunk->Table != BaseTable) g_bad = 1;
    g_step = 2;
}
void operator delete(void* block) { for (int i = 0; i < 4; ++i) if (block == &g_infos[i]) { ++g_infoFrees[i]; return; } }
extern "C" void __cdecl free(void* block)
{
    for (int i = 0; i < 2; ++i) if (block == g_arrays[i]) { ++g_frees[i]; if (g_step != 1) g_bad = 1; }
}

static bool Run(int counts, bool blocks)
{
    std::memset(&g_chunk, 0xCD, sizeof g_chunk); std::memset(g_frees, 0, sizeof g_frees); g_step = g_bad = 0;
    // Object 0 is held once; 1 twice by the arrays; 2 by one array and by somebody else; element 2 of both arrays is empty.
    for (int i = 0; i < 4; ++i) { Info info = { i == 1 ? 2 : i == 2 ? 2 : 1, DeleteObject, &g_objects[i] }; g_infos[i] = info; g_deleted[i] = g_infoFrees[i] = 0; }
    int held[2][3] = { { 0, 1, -1 }, { 1, 2, -1 } };
    for (int a = 0; a < 2; ++a) {
        for (int i = 0; i < 3; ++i) { g_arrays[a][i].Data = held[a][i] < 0 ? 0 : &g_objects[held[a][i]]; g_arrays[a][i].Count = held[a][i] < 0 ? 0 : &g_infos[held[a][i]]; }
        g_chunk.First[a][0] = blocks ? g_arrays[a] : 0; g_chunk.First[a][1] = blocks ? g_arrays[a] + counts : 0; g_chunk.First[a][2] = blocks ? g_arrays[a] + 3 : 0;
    }
    g_chunk.Table = Table;
    Destroy(&g_chunk);
    bool full = blocks && counts == 3;
    for (int i = 0; i < 4; ++i) if (g_deleted[i] != (full && i < 2) || g_infoFrees[i] != (full && i < 2)) return false;
    return !g_bad && g_step == 2 && g_frees[0] == blocks && g_frees[1] == blocks && g_infos[2].References == (full ? 1u : 2u) && g_infos[3].References == 1;
}

int main()
{
    if (!Run(3, true)) FAILS
    if (!Run(0, true)) FAILS     // empty arrays that own a block
    if (!Run(0, false)) FAILS    // arrays that never had one
END''')
