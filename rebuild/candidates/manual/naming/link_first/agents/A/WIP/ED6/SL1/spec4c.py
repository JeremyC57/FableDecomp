@reg('00418c3b')
def f():
    V='ABVCWideString@@'; gen('00418c3b','CMainGameComponent::GenerateMetFilesFromLugFiles()',('?GenerateMetFilesFromLugFiles@CMainGameComponent@@SIXXZ','@target@0'),
    {'??0CWideString@@QAE@XZ':'@wide_empty@4','??0CWideString@@QAE@PBG@Z':'@wide_make@12','??1CWideString@@QAE@XZ':'@wide_end@4','??H@YI?AVCWideString@@ABV0@0@Z':'@wide_plus@12','??H@YI?AVCWideString@@ABV0@PBG@Z':'@wide_plus_text@12',
     '?GetSoundDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ':'@sound_dir@4','?StartFileScan@CAFile@@SI_NABVCWideString@@AAVCFileScanInfo@1@PAG@Z':'@scan_start@12','?ScanNextFile@CAFile@@SI_NABVCWideString@@AAVCFileScanInfo@1@PAG@Z':'@scan_next@12',
     '?SplitPath@CAFile@@SIXABVCWideString@@PAV2@111@Z':'@split_path@20','??0CMemoryFile@@QAE@ABVCWideString@@W4FileAccessType@@K@Z':'@file_make@20','??1CMemoryFile@@UAE@XZ':'@file_end@4','?DumpToFile@CMemoryFile@@QAEXXZ':'@file_dump@4','?GFGetSystemManager@@YIPAVCSystemManager@@XZ':'@system_manager@0'},'''// A wide string is one word; here it leads to a text of chars. gAlive counts the strings that are constructed and not yet destroyed.
static char gTexts[256][64]; static int gUsed, gAlive, gFiles, gMade; static char gLog[2048];
static char* text_of(const char* a, const char* b) { char* t = gTexts[gUsed++ & 255]; std::strcpy(t, a); std::strcat(t, b); ++gAlive; return t; }
static char* narrow(const unsigned short* w) { static char t[64]; int i = 0; for (; w[i]; ++i) t[i] = (char)w[i]; t[i] = 0; return t; }
static void widen(unsigned short* w, const char* t) { while ((*w++ = (unsigned char)*t++) != 0) { } }
static void log(const char* a, const char* b) { std::strcat(gLog, a); std::strcat(gLog, b); std::strcat(gLog, ";"); }
extern "C" void* __fastcall wide_empty(char** self) { *self = text_of("", ""); return self; }        // 0x0099AED0
extern "C" void* __fastcall wide_make(char** self, int, const unsigned short* w) { *self = text_of(narrow(w), ""); return self; }        // 0x0099B6B0
extern "C" void __fastcall wide_end(char** self) { --gAlive; *self = 0; }        // 0x0099B510
extern "C" void* __fastcall wide_plus(char** r, char** a, char** b) { *r = text_of(*a, *b); return r; }        // 0x0099BE70
extern "C" void* __fastcall wide_plus_text(char** r, char** a, const unsigned short* b) { *r = text_of(*a, narrow(b)); return r; }        // 0x0099BF30
extern "C" void* __fastcall sound_dir(char** r) { *r = text_of("Data\\\\Sound\\\\", ""); return r; }        // 0x0041A2B0
static const char* const kFile[] = { "town.lug", "cave.lug", "x.lug" };
extern "C" bool __fastcall scan_start(char** pattern, void*, unsigned short* name) { log("scan ", *pattern); gMade = 0; if (!gFiles) return false; widen(name, kFile[gMade++]); return true; }        // 0x00999760
extern "C" bool __fastcall scan_next(char** pattern, void*, unsigned short* name) { log("next ", *pattern); if (gMade == gFiles) return false; widen(name, kFile[gMade++]); return true; }        // 0x00999850
extern "C" void __fastcall split_path(char** path, void* drive, void* dir, char** name, char** ext)        // 0x00997620
{
    if (drive || dir) log("drive", ""); char* dot = std::strrchr(*path, '.'); std::strcpy(*ext, dot); std::strncpy(*name, *path, dot - *path); (*name)[dot - *path] = 0;
}
extern "C" void* __fastcall file_make(unsigned int* self, int, char** path, unsigned int mode, unsigned int flags) { log("file ", *path); if (mode != 3 || flags != 2) log("mode", ""); self[0] = 0x4D454D46u; return self; }        // 0x009E97B0
extern "C" void __fastcall file_end(unsigned int* self) { log("end", self[0] == 0x4D454D46u ? "" : "?"); }        // 0x00412020
extern "C" void __fastcall file_dump(unsigned int* self) { log("dump", self[0] == 0x4D454D46u ? "" : "?"); }        // 0x009E9330
extern "C" void* writer_table[];
static bool __fastcall compile_lug(void* self, int, char** path, unsigned int* writer)        // slot 51 of the sound interface: the writer is the class table and the file
{
    log("compile ", *path); if (writer[0] != (unsigned int)writer_table || *(unsigned int*)writer[1] != 0x4D454D46u) log("writer", ""); return true;
}
static void* gSoundTable[52]; static void* gSound[1] = { gSoundTable }; static void* gSystem[0x80 / 4];
extern "C" void* __fastcall system_manager() { return gSystem; }        // 0x009A4EC0
extern "C" void __fastcall target();
''','''    for (int i = 0; i < 51; ++i) gSoundTable[i] = (void*)not_called; gSoundTable[51] = (void*)compile_lug; gSystem[0x7C / 4] = gSound;
    static const char* const kWant[] = { "scan Data\\\\Sound\\\\*.lug;", "file Data\\\\Sound\\\\town.met;compile Data\\\\Sound\\\\town.lug;dump;next Data\\\\Sound\\\\*.lug;end;",
        "file Data\\\\Sound\\\\cave.met;compile Data\\\\Sound\\\\cave.lug;dump;next Data\\\\Sound\\\\*.lug;end;", "file Data\\\\Sound\\\\x.met;compile Data\\\\Sound\\\\x.lug;dump;next Data\\\\Sound\\\\*.lug;end;" };
    for (gFiles = 0; gFiles < 4; ++gFiles) {
        char want[2048] = ""; for (int k = 0; k <= gFiles; ++k) std::strcat(want, kWant[k]);
        gLog[0] = 0; gAlive = 0; target(); ok &= std::strcmp(gLog, want) == 0 && gAlive == 0;
    }
''',{'??_7CBinaryFileDataWriter@@6B@':'writer_table'},delete=False)
def strings4(a,title,sym,cls):
    def f():
        gen(a,title,(sym,'@target@4'),{'??1CCharString@@QAE@XZ':'@string_end@4'},'''extern "C" void* root_table[];
static unsigned int* gObj;
extern "C" void __fastcall string_end(void* self) { note('E', self, gObj[0] == (unsigned int)root_table); }        // ~CCharString 0x0099EAE0
extern "C" void __fastcall target(void* self);
''','''    unsigned int o[8]; for (int w = 0; w < 8; ++w) o[w] = 0x600 + w;
    gObj = o; gN = 0; target(o);            // the four names from the last to the first, then the table of the root class
    ok &= gN == 4 && is(0, 'E', o + 5) && is(1, 'E', o + 4) && is(2, 'E', o + 3) && is(3, 'E', o + 2) && o[0] == (unsigned int)root_table;
    for (int w = 1; w < 8; ++w) ok &= o[w] == (unsigned int)(0x600 + w);
'''+RDD,{'??_7CIVCountedPointeeBase@@6B@':'root_table'})
    return f
RDD='''    for (unsigned int flags = 0; flags < 8; ++flags) {            // slot 0 of the root table: the free on bit 0 alone
        unsigned int r[2] = { 0, 5 }; gN = 0; void* q = ((void* (__fastcall*)(void*, int, unsigned int))root_table[0])(r, 7, flags);
        ok &= q == r && gN == (int)(flags & 1) && r[0] == (unsigned int)root_table && r[1] == 5; if (flags & 1) ok &= is(0, 'f', r);
    }
'''
SPEC['00abefa0']=strings4('00abefa0','C3DMeshMaterial::CFilenames::~CFilenames()','??1CFilenames@C3DMeshMaterial@@UAE@XZ','')
SPEC['00ac6210']=strings4('00ac6210','C3DMeshFileEngineMaterialChunk::CMapFilenames::~CMapFilenames()','??1CMapFilenames@C3DMeshFileEngineMaterialChunk@@UAE@XZ','')
PTE='''static void __fastcall delete_it(unsigned int* self) { note('D', self, self[1]); }        // slot 1 of a counted object, Delete
static void* gTable[2] = { (void*)not_called, (void*)delete_it };
'''
@reg('00b9c660')
def f():
    gen('00b9c660','CEngineInternalPrimitiveOcclusionBase::~CEngineInternalPrimitiveOcclusionBase()',('??1CEngineInternalPrimitiveOcclusionBase@@UAE@XZ','@target@4'),{},PTE+'''extern "C" void* root_table[];
extern "C" void __fastcall target(void* self);
''','''    for (int i = 0; i < 9; ++i) {        // each of the two pointers: none, the last holder, one of two holders
        unsigned int a[2] = { (unsigned int)gTable, i % 3 }, b[2] = { (unsigned int)gTable, i / 3 }, o[24]; for (int w = 0; w < 24; ++w) o[w] = 0x700 + w;
        o[0x48 / 4] = i % 3 ? (unsigned int)a : 0; o[0x4C / 4] = i / 3 ? (unsigned int)b : 0; gN = 0; target(o); int k = 0;
        if (i / 3 == 1) ok &= is(k++, 'D', b, 0);
        if (i % 3 == 1) ok &= is(k++, 'D', a, 0);
        ok &= gN == k && a[1] == (unsigned int)(i % 3 ? i % 3 - 1 : 0) && b[1] == (unsigned int)(i / 3 ? i / 3 - 1 : 0) && o[0] == (unsigned int)root_table && o[0x48 / 4] == 0 && o[0x4C / 4] == 0;
        for (int w = 1; w < 24; ++w) if (w != 0x48 / 4 && w != 0x4C / 4) ok &= o[w] == (unsigned int)(0x700 + w);
    }
'''+RDD,{'??_7CIVCountedPointeeBase@@6B@':'root_table'})
@reg('00bc5f50')
def f():
    gen('00bc5f50','CEngineInternalPrimitiveChanger::~CEngineInternalPrimitiveChanger()',('??1CEngineInternalPrimitiveChanger@@UAE@XZ','@target@4'),{},PTE+'''extern "C" void __cdecl free(void* p) { note('m', p); }
static void* __fastcall handle_delete(void* self, int, unsigned int flags) { note('h', self, flags); return self; }        // slot 0 of a CEnginePrimitiveHandle
extern "C" void* root_table[];
extern "C" void __fastcall target(void* self);
''','''    for (int i = 0; i < 15; ++i) {        // the effect (none, last holder, one of two holders), then the handles in order and their storage
        int n = i / 3 - 1, e = i % 3; void* handles[1] = { (void*)handle_delete }; unsigned int effect[2] = { (unsigned int)gTable, e }, list[8]; for (int w = 0; w < 8; ++w) list[w] = (unsigned int)handles;
        unsigned int o[28]; for (int w = 0; w < 28; ++w) o[w] = 0x800 + w;
        o[0x48 / 4] = n < 0 ? 0 : (unsigned int)list; o[0x4C / 4] = n < 0 ? 0 : (unsigned int)(list + 2 * n); o[0x50 / 4] = n < 0 ? 0 : (unsigned int)(list + 8); o[0x54 / 4] = e ? (unsigned int)effect : 0;
        gN = 0; target(o); int k = 0;
        if (e == 1) ok &= is(k++, 'D', effect, 0);
        for (int h = 0; h < n; ++h) ok &= is(k++, 'h', list + 2 * h, 0);
        if (n >= 0) ok &= is(k++, 'm', list);
        ok &= gN == k && effect[1] == (unsigned int)(e ? e - 1 : 0) && o[0] == (unsigned int)root_table && o[0x54 / 4] == 0;
        for (int w = 1; w < 28; ++w) if (w < 0x48 / 4 || w > 0x54 / 4) ok &= o[w] == (unsigned int)(0x800 + w);
    }
'''+RDD,{'??_7CIVCountedPointeeBase@@6B@':'root_table'})
@reg('00a3d330')
def f():
    vc='??0?$vector@VC3DAnimationStateAlpha@@V?$allocator@VC3DAnimationStateAlpha@@@std@@@std@@QAE@ABV01@@Z'
    gen('00a3d330','C3DAnimationBlendState::CSharedData::CSharedData(const CSharedData& other)',('??0CSharedData@C3DAnimationBlendState@@QAE@ABV01@@Z','@target@12'),{vc:'@vector_copy@12','??1CSharedData@C3DAnimationBlendState@@UAE@XZ':'@own_dtor@4'},'''extern "C" void* shared_table[]; extern "C" void* root_table[];
extern "C" void* __fastcall vector_copy(unsigned int* self, int, void* other) { note('v', self, (unsigned int)other); self[0] = self[1] = self[2] = 0xAB; return self; }        // vector<C3DAnimationStateAlpha>(const vector&) 0x00A3CDD0
extern "C" void __fastcall own_dtor(void* self) { note('d', self); }        // ~CSharedData 0x00A3D460
extern "C" void* __fastcall target(void* self, int, void* other);
''','''    for (int i = 0; i < 4; ++i) {        // the count is copied; the animation and the morph's count block gain a holder when there is one
        unsigned int animation[2] = { 9, 3 }, block[3] = { 7, 8, 9 }, a[9], o[9]; for (int w = 0; w < 9; ++w) { a[w] = 0x900 + w; o[w] = 0xA00 + w; }
        a[2] = i & 1 ? (unsigned int)animation : 0; a[7] = i & 2 ? (unsigned int)block : 0; gN = 0;
        ok &= target(o, 3, a) == o && gN == 1 && is(0, 'v', o + 3, (unsigned int)(a + 3)) && o[0] == (unsigned int)shared_table && o[1] == 0x901 && o[2] == a[2] && o[3] == 0xAB && o[4] == 0xAB && o[5] == 0xAB && o[6] == 0x906 && o[7] == a[7] && o[8] == 0xA08;
        ok &= animation[0] == 9 && animation[1] == (i & 1 ? 4u : 3u) && block[0] == (i & 2 ? 8u : 7u) && block[1] == 8 && block[2] == 9 && a[0] == 0x900 && a[1] == 0x901;
    }
    for (unsigned int flags = 0; flags < 8; ++flags) {            // slot 0: the destructor of the class, then the free on bit 0 alone
        unsigned int o[8]; gN = 0; void* r = ((void* (__fastcall*)(void*, int, unsigned int))shared_table[0])(o, 7, flags);
        ok &= r == o && gN == 1 + (int)(flags & 1) && is(0, 'd', o); if (flags & 1) ok &= is(1, 'f', o);
    }
'''+RDD,{'??_7CIVCountedPointeeBase@@6B@':'root_table','??_7CSharedData@C3DAnimationBlendState@@6B@':'shared_table'})
@reg('00aa7510')
def f():
    gen('00aa7510','CChunkedFileLoader::CChunkedFileLoader(const char* type)',('??0CChunkedFileLoader@@QAE@PBD@Z','@target@12'),{},'''extern "C" void* loader_table[];
extern "C" void* __fastcall target(void* self, int, const char* type);
''','''    unsigned char o[24]; std::memset(o, 0xA5, sizeof o);        // four bytes of the type and a zero; the padding stays
    ok &= target(o, 3, "3DAFxyz") == o && *(unsigned int*)o == (unsigned int)loader_table && *(unsigned int*)(o + 4) == 0 && std::memcmp(o + 8, "3DAF\\0\\xA5\\xA5\\xA5\\xA5", 9) == 0;
    for (unsigned int flags = 0; flags < 8; ++flags) {            // slot 0: the class table again, then the free on bit 0 alone
        *(unsigned int*)o = 1; gN = 0; void* r = ((void* (__fastcall*)(void*, int, unsigned int))loader_table[0])(o, 7, flags);
        ok &= r == o && gN == (int)(flags & 1) && *(unsigned int*)o == (unsigned int)loader_table; if (flags & 1) ok &= is(0, 'f', o);
    }
''',{'??_7CChunkedFileLoader@@6B@':'loader_table'})
@reg('00b493c0')
def f():
    gen('00b493c0','CEngineLightingManager::CManagerShadowedSpotLight::CManagerShadowedSpotLight(position, direction, radius, spotRadius, coneRadius, colour)',('??0CManagerShadowedSpotLight@CEngineLightingManager@@QAE@ABVC3DVector@@0MMMABVCRGBFloatColour@@@Z','@target@32'),{},'''extern "C" void* light_table[];
extern "C" void* __fastcall target(void* self, int, const float* position, const float* direction, float radius, float spot, float cone, const float* colour);
''','''    static const float p[3] = { 1, 2, 3 }, d[3] = { 4, 5, 6 }, c[4] = { 10, 11, 12, 13 }; float o[16]; for (int w = 0; w < 16; ++w) o[w] = -1.0f;
    ok &= target(o, 3, p, d, 7, 8, 9, c) == o && *(unsigned int*)o == (unsigned int)light_table && o[14] == -1.0f && o[15] == -1.0f;
    for (int w = 1; w < 14; ++w) ok &= o[w] == (float)w;
''',{'??_7CManagerShadowedSpotLight@CEngineLightingManager@@6B@':'light_table'},delete=False)
@reg('00bca4d0')
def f():
    gen('00bca4d0','CEngineVertexBufferPool::CEngineVertexBufferPool(long sizeGranularity)',('??0CEngineVertexBufferPool@@QAE@J@Z','@target@12'),{'??0CEngineTreeFilerBase@@QAE@XZ':'@filer_make@4','?Initialise@CEngineTreeFilerBase@@QAEXJ@Z':'@filer_start@12'},'''extern "C" void* pool_table[];
extern "C" void* __fastcall filer_make(unsigned int* self) { note('t', self); self[0] = self[1] = 0xBEEF; return self; }        // CEngineTreeFilerBase() 0x00BF2880
extern "C" void __fastcall filer_start(unsigned int* self, int, unsigned int depth) { note('i', self, depth, self[0]); }        // CEngineTreeFilerBase::Initialise 0x00BF3180
extern "C" void* __fastcall target(unsigned int* self, int, long granularity);
''','''    static const long kSize[] = { 0, 4096, -1 };
    for (int i = 0; i < 3; ++i) {
        unsigned int o[9]; for (int w = 0; w < 9; ++w) o[w] = 0xB00 + w;
        gN = 0; ok &= target(o, 3, kSize[i]) == o && gN == 2 && is(0, 't', o + 4) && is(1, 'i', o + 4, 3, 0xBEEF) && o[0] == (unsigned int)pool_table;
        ok &= o[1] == 0 && o[2] == 0 && o[3] == 0 && o[4] == 0xBEEF && o[5] == 0xBEEF && o[6] == (unsigned int)kSize[i] && o[7] == 0xB07 && o[8] == 0xB08;
    }
''',{'??_7CEngineVertexBufferPool@@6B@':'pool_table'},delete=False)
@reg('00c1dd50')
def f():
    gen('00c1dd50','PKCOneShotQueue<SFileReply>::PKCOneShotQueue()',('??0?$PKCOneShotQueue@USFileReply@@@@QAE@XZ','@target@4'),{},'''extern "C" void* queue_table[];
extern "C" void* __fastcall target(void* self);
''','''    unsigned char o[24]; std::memset(o, 0xA5, sizeof o); unsigned int* w = (unsigned int*)o;        // the answer is a success with the value 0, and the queue is empty
    ok &= target(o) == o && w[0] == (unsigned int)queue_table && o[4] == 1 && o[5] == 0xA5 && w[2] == 0 && w[3] == 0 && w[4] == 0xA5A5A5A5u;
''',{'??_7?$PKCOneShotQueue@USFileReply@@@@6B@':'queue_table'},delete=False)
def group(a,name,slot,arg,sym,first):
    def f():
        v=arg and ', float value' or ''; 
        gen(a,'CSoundEventGroup::%s(CSoundEventManager* manager%s)'%(name,v),(sym,'@target@%d'%(16 if arg else 12)),{},'''// An event is its class table, Next at +0x34; the group holds the first event at +8.
struct Event { void** table; unsigned char pad[0x30]; Event* next; };
static Event gEvents[4]; static struct Group { void* table; long index; Event* first; } gGroup; static int gMove;
static void __fastcall visit(Event* self, int, unsigned int manager%s)
{
    note('v', self, manager%s); self->next = (Event*)1;            // the next link was read before the call
    if (gMove) gGroup.first = gEvents + 3;                          // the group's first event changes during the walk
}
extern "C" void __fastcall target(void* self, int, unsigned int manager%s);
'''%((', unsigned int value',', value',', float value') if arg else ('','','')),'''    void* table[12]; for (int i = 0; i < 12; ++i) table[i] = (void*)(i == %d ? (void*)visit : (void*)not_called);
    for (int n = 0; n < 4; ++n) for (gMove = 0; gMove < 2; ++gMove) {
        for (int i = 0; i < 4; ++i) { gEvents[i].table = table; gEvents[i].next = i + 1 < n ? gEvents + i + 1 : 0; }
        gGroup.table = 0; gGroup.index = 5; gGroup.first = n ? gEvents : 0; gN = 0; target(&gGroup, 3, 0x77%s); ok &= gN == n && gGroup.index == 5;
        for (int i = 0; i < n; ++i) ok &= is(i, 'v', gEvents + (%s), 0x77%s);
    }
'''%(slot,', 2.0f' if arg else '','gMove && i ? 3 : 0' if first else 'i',', 0x40000000u' if arg else ''),delete=False)
    return f
SPEC['00c29d00']=group('00c29d00','EventStop',1,0,'?EventStop@CSoundEventGroup@@UAEXPAUCSoundEventManager@@@Z',0)
SPEC['00c29d60']=group('00c29d60','SetUserPitch',3,1,'?SetUserPitch@CSoundEventGroup@@UAEXPAUCSoundEventManager@@M@Z',1)
SPEC['00c29d90']=group('00c29d90','EventRelease',4,0,'?EventRelease@CSoundEventGroup@@UAEXPAUCSoundEventManager@@@Z',0)
@reg('005151d0')
def f():
    D,U=table0(O+'/on/005151d0.obj'); sym=[n for n in D if n.startswith('?insert@?$list')][0]
    gen('005151d0','std::list<CIntelligentPointer<CThingAICreature> >::insert(iterator position, const CIntelligentPointer<CThingAICreature>& x)',(sym,'@target@20'),{CT:'@base_ctor@4',DT:'@base_dtor@4',SP:'@set_item@12',GP:'@get_item@4'},PF+PS+PG+'extern "C" void* __fastcall target(void* self, int, void** result, unsigned int* position, unsigned int* value);\n','''    static const unsigned int kItem[] = { 0, 1, 0x00401000 };
    unsigned int head[2] = { (unsigned int)head, (unsigned int)head }, pointer[2] = { 0x99, 0 }; void* result = 0; unsigned int* before[3]; gMalloc = 0;
    for (int i = 0; i < 3; ++i) {        // a node of 16 bytes: next, previous, the pointer with its class table and its item; linked in before the position
        unsigned int* at = i == 2 ? before[0] : head; unsigned int* prev = (unsigned int*)at[1]; unsigned int* node = gHeap[i]; before[i] = node;
        pointer[1] = kItem[i]; gN = 0; ok &= target(0, 3, &result, at, pointer) == &result && result == node;
        ok &= gN == 4 && is(0, 'm', node, 16) && is(1, 'b', node + 2) && is(2, 'g', pointer) && is(3, 's', node + 2, kItem[i], (unsigned int)pointer_table);
        ok &= node[0] == (unsigned int)at && node[1] == (unsigned int)prev && prev[0] == (unsigned int)node && at[1] == (unsigned int)node && node[2] == (unsigned int)pointer_table && node[3] == kItem[i];
    }
    gMalloc = -1;
'''+PD,{'??_7?$CIntelligentPointer@VCThingAICreature@@@@6B@':'pointer_table'})
