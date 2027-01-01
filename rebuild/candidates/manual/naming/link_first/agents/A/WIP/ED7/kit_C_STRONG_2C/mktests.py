"""mktests.py : writes the tests of the rows; each runs the object of the unit (PKCDefaultFileManagerFixture.h)"""
import os,re,glob
W=os.environ['W']+'/'; K=os.environ['L']+'/kit_C_STRONG_2C/u/rebuild/tests/00/c1/'
ps=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig',errors='replace').read()
T={}
def t(a,what,body,pre=''): T[a]=(what,body,pre)
TR=lambda fn,dec,args: 'extern "C" %s\n#pragma comment(linker, "/alternatename:%s=%s")\n'%(fn,args,dec)
FM='extern "C" void* g_baseTable[2];      // class table 0x012B2FB8\n#pragma comment(linker, "/alternatename:_g_baseTable=??_7PKCFileManager@@6B@")\n'
DM='extern "C" void* g_managerTable[2];      // class table 0x012B30E4\n#pragma comment(linker, "/alternatename:_g_managerTable=??_7PKCDefaultFileManager@@6B@")\n'
QT='extern "C" void* g_queueTable[4];      // class table 0x012B2FC8\n#pragma comment(linker, "/alternatename:_g_queueTable=??_7?$PKCStaticQueue@USFileRequest@@@@6B@")\n'
t('00c19f60','the destructor of the interface puts the table of the interface back and touches nothing else','''    long a[3] = { 1, 2, 3 }; Dirty((PKCFileManager*)a)->PKCFileManager::~PKCFileManager();
    CHECK(a[0] == (long)g_baseTable && a[1] == 2 && a[2] == 3); ORDER("");''',FM)
t('00c19f70','slot 1 of the table of the interface: destroys, frees only when bit 0 is set, returns the object','''    typedef void* (__fastcall* End)(void* self, int, unsigned int flags); End end = (End)g_baseTable[1]; g_watch = true;
    for (unsigned int f = 0; f < 4; ++f) { long a[2] = { 1, 2 }; g_deleted = 0; CHECK(Dirty(end)(a, 0, f) == a); CHECK(a[0] == (long)g_baseTable && a[1] == 2 && g_deleted == (f & 1 ? a : 0)); ORDER(f & 1 ? "d" : ""); }''',FM)
t('00c19f90','returns the unit size','''    memset(g_raw, 0x33, sizeof g_raw); g_m.m_unitSize = 0x89abcdef; CHECK(Dirty(&g_m)->GetUnitSize() == 0x89abcdef); g_m.m_unitSize = 0; CHECK(Dirty(&g_m)->GetUnitSize() == 0); CHECK(g_m.m_nextKey == 0x33333333); ORDER("");''')
t('00c19fa0','a file object is destroyed through its own table; no object: line 91 is traced and the program breaks','''    struct File : CAudioFile { virtual bool GetSize(unsigned long*) { return false; } virtual bool Read(unsigned long, long, void*, void*, void*, void*) { return false; } virtual unsigned long GetUnitSize() { return 0; } virtual void Close() { Step('?'); } virtual ~File() { Step('f'); Fuse(); } };
    Clear(); g_watch = true; File* f = new File; Quiet(); Dirty(&g_m)->ReleaseFileObject(f); CHECK(g_deleted == f && !g_hooks && !g_breaks); ORDER("fd");
    Dirty(&g_m)->ReleaseFileObject(0); CHECK(SAID(91, "NULL File Object") && g_hooks == 1 && g_breaks == 1 && !g_texts); ORDER("HB");
    g_pfnAssertHook = 0; Dirty(&g_m)->ReleaseFileObject(0); CHECK(g_hooks == 1 && g_breaks == 2); ORDER("B"); g_pfnAssertHook = Sink;
    SWEEP(Clear(), Dirty(&g_m)->ReleaseFileObject(0), !g_texts, 8); LATE(Clear(), Dirty(&g_m)->ReleaseFileObject(0), !g_texts && !g_breaks, 1);''')
MAPT='static unsigned long Pick(int n, bool known) { Node* o[64]; Walk(g_map.Root, 0, o, 0); unsigned long k = known ? o[Random(n)]->Key : NewKey(); return k; } static Node* At(unsigned long key) { Node* n = g_map.Root; while (n != g_nil && n->Key != key) n = key < n->Key ? n->Left : n->Right; return n; }\n'
t('00c1a070','under the lock: unknown file false and nothing stored; known file: the size of its handle is stored, 0xFFFFFFFF is stored too and answered with false','''    Import("GetFileSize", Size); int seen = 0;
    for (int run = 0; run < 300; ++run) {
        int n = run % 20; bool known = n && run % 3; Tree(n); unsigned long key = Pick(n, known), size = 77; g_file_ = known ? At(key)->Value->m_hFile : 0; g_size_ = run % 4 == 1 ? 0xffffffff : run * 1000003u; Take(0);
        bool ok = Dirty(&g_m)->GetFileSize(key, &size); CHECK(ok == (known && g_size_ != 0xffffffff)); CHECK(size == (known ? g_size_ : 77)); CHECK(g_lastLock == &g_m.m_lock && !g_locks); ORDER(known ? "LgU" : "LU"); seen += known;
        if (known) { CHECK(g_map.LastFound == At(key)); g_map.LastFound = ((Shot*)g_shots[0])->map.LastFound; } Take(1); CHECK(Same(0, 1));
    }
    CHECK(seen > 100); unsigned long s; Tree(3); SWEEP(Quiet(), Dirty(&g_m)->GetFileSize(1, &s), !g_locks, 1);''',MAPT+'static void* g_file_; static unsigned long g_size_; static unsigned long __stdcall Size(void* h, unsigned long* high) { CHECK(h == g_file_ && !high && g_locks == 1); Step(\'g\'); return g_size_; }\n')
t('00c1a110','under the lock: unknown file false; else the request (handle, key, offset, size, buffer, context, callback) goes into the queue and the file counts one more; a full queue takes the count back','''    for (int run = 0; run < 300; ++run) {
        int n = run % 20; bool known = n && run % 3; bool full = run % 5 == 2; Tree(n); Queue& q = g_m.m_requests.m_queue; q.m_writeIndex = run % 4; q.m_used = full ? 4 : run % 4; unsigned long used = q.m_used; unsigned long key = Pick(n, known); Node* f = At(key); unsigned long refs = known ? f->Value->m_refCount = 1 + Random(5) : 0;
        bool ok = Dirty(&g_m)->QueueRead(key, 0x1111, (void*)0x2222, (void*)0x3333, (void*)0x4444, (void*)0x5555); CHECK(ok == (known && !full)); CHECK(!g_locks && !g_hooks);
        if (!known) { ORDER("LU"); CHECK(q.m_used == used); continue; }
        if (full) { ORDER("LULULU"); CHECK(f->Value->m_refCount == refs && q.m_used == 4); continue; }
        ORDER("LULRU"); SFileRequest& r = g_slots[run % 4]; CHECK(f->Value->m_refCount == refs + 1 && q.m_used == used + 1 && q.m_writeIndex == (unsigned long)(run + 1) % 4 && g_lastSemaphore == &g_m.m_requests.m_mailbox.m_available);
        CHECK(r.m_hFile == f->Value->m_hFile && r.m_key == key && r.m_offset == 0x1111 && r.m_size == 0x2222 && r.m_pBuffer == (void*)0x3333 && r.m_context == (void*)0x4444 && r.m_pCallback == (IUserCallback*)0x5555);
    }
    unsigned long key; SWEEP((Tree(5), key = Pick(5, true)), Dirty(&g_m)->QueueRead(key, 1, 0, 0, 0, 0), !g_locks, 3); LATE((Tree(5), key = Pick(5, true)), Dirty(&g_m)->QueueRead(key, 1, 0, 0, 0, 0), !g_locks, 2);
    SWEEP((Tree(5), key = Pick(5, true), g_m.m_requests.m_queue.m_used = 4), Dirty(&g_m)->QueueRead(key, 1, 0, 0, 0, 0), !g_locks, 3);''',MAPT)
DT='''static int g_naps; static void* g_closed; static void __stdcall Nap(unsigned long ms) { CHECK(ms == 100); ++g_naps; Step('z'); if (g_naps == 2) g_m.m_requests.m_queue.m_used = 3; } static int __stdcall Shut(void* h) { g_closed = h; Step('h'); return 1; }
static void Ready(bool full) { Clear(); g_naps = 0; g_m.m_hThread = (void*)0x77; g_m.m_requests.m_queue.m_pSlots = (SFileRequest*)g_block[40]; g_m.m_requests.m_queue.m_used = full ? 4 : 0; g_sections = 2; g_semaphores = 2; g_blocks = 1; }
'''
t('00c1a230','asks the reading thread to end (key -1, as often as the queue is full: line 247, 100 ms), waits for it, closes the thread and destroys the members from the last to the first','''    Import("Sleep", Nap); Import("CloseHandle", Shut); g_watch = true;
    Ready(false); Dirty(&g_m)->PKCDefaultFileManager::~PKCDefaultFileManager(); ORDER("LRUWhsscdc"); CHECK(!g_naps && ((SFileRequest*)g_block[40])[0].m_key == 0xffffffff && g_closed == (void*)0x77 && !g_sections && !g_semaphores && !g_blocks && g_deleted == g_block[40] && g_lastSection == &g_m.m_lock && *(void**)&g_m == g_baseTable);
    Ready(true); Dirty(&g_m)->PKCDefaultFileManager::~PKCDefaultFileManager(); ORDER("LUzHLUzHLRUWhsscdc"); CHECK(g_naps == 2 && g_hooks == 2 && SAID(247, "Wait to send quit command...") && !g_texts && !g_locks);
    Ready(true); g_pfnAssertHook = 0; Dirty(&g_m)->PKCDefaultFileManager::~PKCDefaultFileManager(); ORDER("LUzLUzLRUWhsscdc");
    SWEEP(Ready(true), Dirty(&g_m)->PKCDefaultFileManager::~PKCDefaultFileManager(), !g_locks && !g_texts && !g_sections && !g_semaphores && !g_blocks, 10); LATE(Ready(false), Dirty(&g_m)->PKCDefaultFileManager::~PKCDefaultFileManager(), !g_locks && !g_sections && !g_semaphores && !g_blocks, 5);''',FM+DT)
def rel(line,ret,text,call):
    return '''    Import("CloseHandle", Shut); int gone = 0, zero = 0; g_watch = true;
    for (int run = 0; run < 600; ++run) {
        int n = run %% 30; bool known = n && run %% 4; Tree(n); unsigned long key = Pick(n, known); Node* f = At(key); SOpenFile* file = known ? f->Value : 0; unsigned long refs = known ? file->m_refCount = Random(3) : 9; void* handle = known ? file->m_hFile : 0; bool hook = run %% 7 != 0; g_pfnAssertHook = hook ? Sink : 0; g_closed = 0;
        Quiet(); %s
        CHECK(g_lastLock == &g_m.m_lock && !g_locks && !g_texts); Sound(refs == 1 ? n - 1 : n);
        if (!known) { %s continue; }
        if (refs == 1) { ++gone; CHECK(!Has(g_map.Root, key) && g_closed == handle && g_deleted == file && file->m_refCount == 0 && g_map.LastFound == 0); ORDER("LdhdU"); continue; }
        CHECK(file->m_refCount == refs - 1 && Has(g_map.Root, key) && !g_closed); if (refs) ORDER("LU"); else { ++zero; CHECK(SAID(%s, "Reference count for file out of sync") && g_breaks == 1 && g_hooks == (hook ? 1 : 0)); ORDER(hook ? "LHBU" : "LBU"); }
    }
    CHECK(gone > 100 && zero > 100); unsigned long key; SWEEP((Tree(9), key = Pick(9, true), At(key)->Value->m_refCount = 0), %s, !g_locks && !g_texts, 9); LATE((Tree(9), key = Pick(9, true), At(key)->Value->m_refCount = 0), %s, !g_locks && !g_texts, 2);'''%((call%'bool ok = ' if ret else call%'')+'; '+('CHECK(ok == known);' if ret else ''),text,line,call%'',call%'')
SH='static void* g_closed; static int __stdcall Shut(void* h) { g_closed = h; Step(\'h\'); return 1; }\n'
t('00c1a370','under the lock: unknown file traces line 65; one reference less, on the last one the file leaves the map, its handle is closed and its record freed; a count of zero traces line 68 and breaks',
  rel('68',False,'CHECK(SAID(65, "something has gone wrong here") && !g_breaks && g_hooks == (hook ? 1 : 0)); ORDER(hook ? "LHU" : "LU");','%sDirty(&g_m)->CloseFile(key)')+'\n    SWEEP(Tree(3), Dirty(&g_m)->CloseFile(1), !g_locks && !g_texts, 7); LATE(Tree(3), Dirty(&g_m)->CloseFile(1), !g_locks && !g_texts, 2);',MAPT+SH)
t('00c1a870','under the lock: unknown file false; one reference less, on the last one the file leaves the map, its handle is closed and its record freed; a count of zero traces line 145 and breaks',
  rel('145',True,'ORDER("LU"); CHECK(!g_hooks);','%sDirty(&g_m)->ReleaseFile(key)'),MAPT+SH)
OF='''static const unsigned short g_name[] = { 'a', 0 }; static unsigned long g_attributes; static void* g_handle; static char g_want[200];
static unsigned long __stdcall Attributes(const unsigned short* n) { CHECK(n == g_name && g_locks == 1); Step('a'); return g_attributes; } static unsigned long __stdcall Error() { return 5; }
static void* __stdcall Create(const unsigned short* n, unsigned long access, unsigned long share, void* sec, unsigned long how, unsigned long flags, void* tmpl) { CHECK(n == g_name && access == 0x80000000 && share == 3 && !sec && how == 4 && !flags && !tmpl && g_locks == 1); Step('o'); return g_handle; }
static void Win() { Import("GetFileAttributesW", Attributes); Import("GetLastError", Error); Import("CreateFileW", Create); g_attributes = 0x20; g_handle = (void*)0x99; g_watch = true; }
'''
t('00c1a510','under the lock: a missing file and a refused handle are traced and answered with false; else handle and count 1 stand in a new record in the map under the next key; no memory and a taken key are only traced','''    Win(); unsigned long key = 7;
    Tree(5); g_m.m_nextKey = 6; g_attributes = 0xffffffff; Quiet(); CHECK(!Dirty(&g_m)->OpenFile(g_name, &key) && key == 7 && g_m.m_nextKey == 6 && !g_breaks); sprintf(g_want, ".\\\\PKCDefaultFileManager.cpp(101) : GetFileAttributes for file '[%lx]' failed: 5u\\n", (unsigned long)g_name); CHECK(!strcmp(g_line, g_want)); ORDER("LaHU"); Sound(5); g_attributes = 0x20;
    g_handle = (void*)-1; CHECK(!Dirty(&g_m)->OpenFile(g_name, &key) && key == 7 && g_m.m_nextKey == 6 && !g_breaks); sprintf(g_want, ".\\\\PKCDefaultFileManager.cpp(116) : CreateFile '[%lx]' failed: 5u\\n", (unsigned long)g_name); CHECK(!strcmp(g_line, g_want)); ORDER("LaoHU"); g_handle = (void*)0x99; CHECK(g_lastLock == &g_m.m_lock);
    for (int run = 0; run < 200; ++run) {
        int n = run % 20; Tree(n); unsigned long next = NewKey(); g_m.m_nextKey = next; Quiet(); g_map.LastFound = g_nil; CHECK(Dirty(&g_m)->OpenFile(g_name, &key) && key == next && g_m.m_nextKey == next + 1 && !g_hooks); ORDER("LaonnU"); Sound(n + 1); SOpenFile* f = 0; CHECK(g_map.LastFound == 0);
        for (Node* w = g_map.Root; w != g_nil; w = next < w->Key ? w->Left : w->Right) if (w->Key == next) { f = w->Value; break; } CHECK(f && f->m_hFile == (void*)0x99 && f->m_refCount == 1 && f == (SOpenFile*)g_block[0]);
        g_m.m_nextKey = next; CHECK(Dirty(&g_m)->OpenFile(g_name, &key) && key == next && g_hooks == 1 && g_breaks == 1 && SAID(132, "Inserting tree item failed (EMEM or duplicate)")); ORDER("LaonHBU"); Sound(n + 1);
    }
    Tree(5); g_none = true; Quiet(); CHECK(Faults(&key)); CHECK(g_hooks == 1 && g_breaks == 1 && SAID(122, "EMEM"));      // without memory: the trace, then the store through the null pointer, as in Fable.exe
    SWEEP((Tree(5), g_m.m_nextKey = 6), Dirty(&g_m)->OpenFile(g_name, &key), !g_locks && !g_texts, 2); g_attributes = 0xffffffff; SWEEP((Tree(5), g_attributes = 0xffffffff), Dirty(&g_m)->OpenFile(g_name, &key), !g_locks && !g_texts, 9); LATE(Tree(5), Dirty(&g_m)->OpenFile(g_name, &key), !g_locks && !g_texts, 2); g_attributes = 0x20;
    SWEEP((Tree(5), g_handle = (void*)-1), Dirty(&g_m)->OpenFile(g_name, &key), !g_locks && !g_texts, 9); g_handle = (void*)0x99; SWEEP((Tree(5), g_m.m_nextKey = g_map.Root->Key), Dirty(&g_m)->OpenFile(g_name, &key), !g_locks && !g_texts, 9); 
    for (int k = 1; k < 10; ++k) { Tree(5); g_none = true; int caught = 0; g_fuse = k; try { Dirty(&g_m)->OpenFile(g_name, &key); } catch (int) { caught = 1; } CHECK(caught && !g_fuse && !g_locks && !g_texts); g_none = false; }''',OF+'static bool Faults(unsigned long* key) { __try { Dirty(&g_m)->OpenFile(g_name, key); } __except (1) { return true; } return false; }\n')
AR='''static SFileRequest g_want; static int g_case; static void* g_moved; static int g_answers;
static unsigned long __stdcall Seek(void* h, long distance, long* high, unsigned long method) { CHECK(h == g_want.m_hFile && (unsigned long)distance == g_want.m_offset && !high && !method); Step('p'); return 0; }
static int __stdcall Reading(void* h, void* buffer, unsigned long size, unsigned long* read, void* overlapped) { CHECK(h == g_want.m_hFile && buffer == g_want.m_pBuffer && size == g_want.m_size && !overlapped); Step('r'); *read = g_case == 2 ? size - 1 : size; return g_case != 1; }
static int __stdcall Shut(void*) { Step('h'); return 1; }
struct Answer : IUserCallback { virtual void ReplyToUser(bool success, void* context) { ++g_answers; CHECK(success == (g_case == 0) && context == g_want.m_context); Step(success ? 'y' : 'x'); } }; static Answer g_answer;
static Node* Post(unsigned long refs) { Node* f = &g_node[Random(g_nodes)]; f->Value->m_refCount = refs; SFileRequest r = { f->Value->m_hFile, f->Key, 0x80001234, 500, (void*)0x3333, (void*)0x4444, &g_answer }; g_want = r; g_slots[0] = r; SFileRequest q = { 0, 0xffffffff, 0, 0, 0, 0, 0 }; g_slots[1] = q; Queue& k = g_m.m_requests.m_queue; k.m_used = 2; k.m_writeIndex = 2; return f; }
static void Win() { Import("SetFilePointer", Seek); Import("ReadFile", Reading); Import("CloseHandle", Shut); g_watch = true; }
'''
t('00c1a9c0','takes requests until the key -1: seeks, reads, answers the callback (a refused read traces line 40, a short one line 45) and releases the file; at the end it reports itself done','''    Win(); static const char* order[3] = { "WLUprLyLUWLUR".length_, 0, 0 };''',AR)
T['00c1a9c0']=(T['00c1a9c0'][0],'''    Win();
    for (g_case = 0; g_case < 3; ++g_case) for (int last = 0; last < 2; ++last) {
        Tree(9); Node* f = Post(last ? 1 : 3); unsigned long key = f->Key; SOpenFile* file = f->Value; Quiet(); Dirty(&g_m)->AsyncReadThread(); CHECK(g_m.m_requests.m_queue.m_used == 0 && g_lastSemaphore == &g_m.m_done && !g_breaks && !g_locks && !g_texts);
        static const char* order[3][2] = { { "WLUpryLUWLUR", "WLUpryLdhdUWLUR" }, { "WLUprHxLUWLUR", "WLUprHxLdhdUWLUR" }, { "WLUprHxLUWLUR", "WLUprHxLdhdUWLUR" } }; ORDER(order[g_case][last]); CHECK(file->m_refCount == (unsigned long)(last ? 0 : 2)); CHECK(Has(g_map.Root, key) == !last);
        if (g_case == 1) CHECK(SAID(40, "win32 error")); if (g_case == 2) CHECK(SAID(45, "asked for 500bytes, only read 499u bytes")); CHECK(g_hooks == (g_case != 0));
    }
    CHECK(g_answers == 6); Tree(1); Post(1); g_m.m_requests.m_queue.m_used = 1; Quiet(); Dirty(&g_m)->AsyncReadThread(); ORDER("WLUR"); CHECK(g_answers == 6);
    for (g_case = 1; g_case < 3; ++g_case) { SWEEP((Tree(4), Post(3)), Dirty(&g_m)->AsyncReadThread(), !g_locks && !g_texts, 9); LATE((Tree(4), Post(3)), Dirty(&g_m)->AsyncReadThread(), !g_locks && !g_texts, 3); }''',AR)
t('00c1ac30','runs the reading loop of the manager it gets and returns 0','''    Win(); g_case = 0; Tree(5); Post(3); Quiet(); CHECK(Dirty(PKCDefaultFileManager::ThreadProc)(&g_m) == 0); ORDER("WLUpryLUWLUR"); CHECK(g_answers == 1 && g_lastSemaphore == &g_m.m_done);''',AR)
t('00c1abb0','opens the file and returns a new handle object for its key; 0 when the file does not open or there is no memory','''    Win(); Tree(5); unsigned long next = NewKey(); g_m.m_nextKey = next; Quiet(); CAudioFile* f = Dirty(&g_m)->PKCDefaultFileManager::Open(g_name); CHECK(f == (CAudioFile*)g_block[2] && g_handleManager == &g_m && g_handleKey == next && g_size == sizeof(CDefaultAudioFile)); ORDER("LaonnUnA"); Sound(6);
    g_attributes = 0xffffffff; CHECK(Dirty(&g_m)->PKCDefaultFileManager::Open(g_name) == 0); ORDER("LaHU"); g_attributes = 0x20;
    Tree(5); next = NewKey(); SWEEP((Tree(5), g_m.m_nextKey = 6), Dirty(&g_m)->PKCDefaultFileManager::Open(g_name), !g_locks && !g_texts && g_blocks != 3, 4);''',OF)
CT='''static void* g_manager; static void* g_thread; static void* __stdcall Start(void* sec, unsigned long stack, unsigned long (__stdcall* run)(void*), void* arg, unsigned long flags, unsigned long* id) { CHECK(!sec && stack == 0x3000 && run == PKCDefaultFileManager::ThreadProc && arg == g_manager && !flags && !id); CHECK(g_semaphores == 2 && ((PKCDefaultFileManager*)arg)->m_nextKey == 0); Step('t'); return g_thread; } static void __stdcall Nap(unsigned long ms) { CHECK(ms == 20); Step('z'); }
extern "C" void* __fastcall Make(void* self, int, unsigned long unitSize);
#pragma comment(linker, "/alternatename:@Make@12=??0PKCDefaultFileManager@@QAE@K@Z")
static void Blank() { memset(g_raw, 0x33, sizeof g_raw); g_nextBlock = g_hooks = g_breaks = 0; Quiet(); }
'''
t('00c1ac40','makes the lock, the map on its own allocator, a queue of 40 requests with its mailbox and the semaphore (0, 1), starts the reading thread and waits 20 ms; no thread: line 234 and break','''    Import("CreateThread", Start); Import("Sleep", Nap); g_watch = true; g_manager = &g_m; g_thread = (void*)0x88; Blank(); CHECK(Dirty(Make)(&g_m, 0, 0x8000) == &g_m); ORDER("CnCSStz"); CHECK(!g_hooks && !g_breaks);
    CHECK(*(void**)&g_m == g_managerTable && *(void**)&g_m.m_allocator == g_heapTable && *(void**)&g_m.m_requests == g_queueTable); CHECK(g_map.PAllocator == &g_m.m_allocator && g_map.Root == g_nil && g_map.LastFound == g_nil && g_nil->Left == g_nil && g_nil->Right == g_nil && !g_nil->Parent && !g_nil->Colour);
    Queue& q = g_m.m_requests.m_queue; CHECK(q.m_capacity == 40 && q.m_pSlots == (SFileRequest*)g_block[0] && !q.m_used && !q.m_writeIndex && g_size == 40 * sizeof(SFileRequest)); CHECK(g_m.m_requests.m_mailbox.m_pQueue == &q && g_lastSemaphore == &g_m.m_done && g_initial == 0 && g_maximum == 1); CHECK(g_m.m_hThread == (void*)0x88 && g_m.m_nextKey == 0 && g_m.m_unitSize == 0x8000);
    g_thread = 0; Blank(); Dirty(Make)(&g_m, 0, 1); ORDER("CnCSStHBz"); CHECK(SAID(234, "Could not create thread") && g_hooks == 1 && g_breaks == 1 && g_m.m_hThread == 0); Blank(); g_pfnAssertHook = 0; Dirty(Make)(&g_m, 0, 1); ORDER("CnCSStBz"); g_pfnAssertHook = Sink;
    SWEEP(Blank(), Dirty(Make)(&g_m, 0, 1), !g_sections && !g_semaphores && !g_blocks && !g_texts, 12); LATE(Blank(), Dirty(Make)(&g_m, 0, 1), !g_sections && !g_semaphores && !g_blocks && !g_texts, 1);''',DM+QT+CT)
t('00c1adb0','destroys the semaphore, then the lock','''    Clear(); g_sections = g_semaphores = 1; Mailbox* m = &g_m.m_requests.m_mailbox; Dirty(EndMailbox)(m); ORDER("sc"); CHECK(g_lastSemaphore == &m->m_available && g_lastSection == &m->m_lock);
    LATE((Clear(), g_sections = g_semaphores = 1), Dirty(EndMailbox)(m), !g_sections && !g_semaphores, 2);''')
t('00c1ae20','an empty tree on the allocator it gets: root and last hit are the sentinel, whose links go to itself and which is black and without a parent','''    memset(g_raw, 0x33, sizeof g_raw); CHECK(Dirty(MakeMapR)(&g_map, 0, (void*)0x1234) == &g_map); CHECK(g_map.PAllocator == (void*)0x1234 && g_map.Root == g_nil && g_map.LastFound == g_nil && g_nil->Left == g_nil && g_nil->Right == g_nil && g_nil->Parent == 0 && g_nil->Colour == 0);
    CHECK(g_nil->Key == 0x33333333 && g_nil->Value == (SOpenFile*)0x33333333); CHECK(((long*)&g_map)[-1] == 0x33333333 && ((long*)(&g_map + 1))[0] == 0x33333333);''','''extern "C" void* __fastcall MakeMapR(void* self, int, void* allocator);
#pragma comment(linker, "/alternatename:@MakeMapR@12=??0?$PKCTRRedblackMap@KPAUSOpenFile@@@@QAE@PAV?$IMapNodeAllocator@U?$PKCTRRedblackMapNode@KPAUSOpenFile@@@@@@@Z")
''')
t('00c1ae50','finds the value of a key (unsigned order), remembers the node and returns 0; an unknown key returns 3 and changes nothing','''    for (int run = 0; run < 500; ++run) {
        int n = run % 40; bool known = n && run % 3; Tree(n); Node* f = known ? &g_node[Random(n)] : 0; unsigned long key = known ? f->Key : NewKey(); unsigned long asked = key; SOpenFile* value = (SOpenFile*)0x77; Node* before = g_map.LastFound = n ? &g_node[0] : 0; Take(0);
        long r = Dirty(&g_map)->Find(&asked, &value); CHECK(r == (known ? 0 : 3) && asked == key && value == (known ? f->Value : (SOpenFile*)0x77) && g_map.LastFound == (known ? f : before)); g_map.LastFound = before; Take(1); CHECK(Same(0, 1)); ORDER("");
    }''')
t('00c1aea0','frees the slots; the object keeps the table of the queue','''    Clear(); g_watch = true; Queue& q = g_m.m_requests.m_queue; q.m_pSlots = (SFileRequest*)g_block[9]; *(void**)&q = 0; Quiet(); Dirty(EndQueue)(&q); ORDER("d"); CHECK(g_deleted == g_block[9] && *(void**)&q == WANT_TABLE); q.m_pSlots = 0; Dirty(EndQueue)(&q); CHECK(g_deleted == 0);''',QT)
RQ='static SFileRequest Make(unsigned long i) { SFileRequest r = { (void*)(i + 1), i + 2, i + 3, i + 4, (void*)(i + 5), (void*)(i + 6), (IUserCallback*)(i + 7) }; return r; } static bool Is(const SFileRequest& r, unsigned long i) { SFileRequest w = Make(i); return !memcmp(&r, &w, sizeof w); }\n#define QSAID(line, text) (strcmp(g_line, "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCStaticQueue.h(" #line ") : " text "\\n") == 0)\n'
t('00c1aec0','copies the item into the next slot, goes round at the end and returns the new count; a full queue traces line 57 and breaks, and writes all the same','''    for (unsigned long cap = 1; cap < 8; ++cap) for (unsigned long at = 0; at < cap; ++at) for (unsigned long used = 0; used <= cap; ++used) {
        Clear(); Ring(cap); Queue& q = g_m.m_requests.m_queue; q.m_writeIndex = at; q.m_used = used; SFileRequest r = Make(at * 100); CHECK(Dirty(&q)->Queue::Push(&r) == (long)used + 1); CHECK(q.m_used == used + 1 && q.m_writeIndex == (at + 1) % cap && q.m_capacity == cap && q.m_pSlots == g_slots);
        for (unsigned long i = 0; i < 8; ++i) CHECK(i == at ? Is(g_slots[i], at * 100) : g_slots[i].m_key == 0x11111111); bool full = used == cap; CHECK(g_hooks == full && g_breaks == full); ORDER(full ? "HB" : ""); if (full) CHECK(QSAID(57, "This queue is full!"));
    }
    SFileRequest r = Make(0); Clear(); g_m.m_requests.m_queue.m_used = 4; g_pfnAssertHook = 0; Dirty(&g_m.m_requests.m_queue)->Queue::Push(&r); ORDER("B"); SWEEP((Clear(), g_m.m_requests.m_queue.m_used = 4), Dirty(&g_m.m_requests.m_queue)->Queue::Push(&r), !g_texts && g_m.m_requests.m_queue.m_used == 4, 8); LATE((Clear(), g_m.m_requests.m_queue.m_used = 4), Dirty(&g_m.m_requests.m_queue)->Queue::Push(&r), !g_texts, 1);''',RQ)
t('00c1b370','takes the oldest item out and returns it; an empty queue traces line 67 and breaks','''    for (unsigned long cap = 1; cap < 8; ++cap) for (unsigned long at = 0; at < cap; ++at) for (unsigned long used = 1; used <= cap; ++used) {
        Clear(); Ring(cap); for (unsigned long i = 0; i < 8; ++i) g_slots[i] = Make(i * 100); Queue& q = g_m.m_requests.m_queue; q.m_writeIndex = at; q.m_used = used; SFileRequest r = Dirty(&q)->Queue::Pop(); CHECK(Is(r, (at + cap - used) % cap * 100)); CHECK(q.m_used == used - 1 && q.m_writeIndex == at && !g_hooks && !g_breaks); ORDER("");
    }
    Clear(); g_slots[2] = Make(5); g_m.m_requests.m_queue.m_writeIndex = 2; SFileRequest r = Dirty(&g_m.m_requests.m_queue)->Queue::Pop(); ORDER("HB"); CHECK(Is(r, 5) && g_m.m_requests.m_queue.m_used == 0xffffffff && QSAID(67, "Nothing in this queue - you should have checked first!"));
    Clear(); g_pfnAssertHook = 0; Dirty(&g_m.m_requests.m_queue)->Queue::Pop(); ORDER("B"); SWEEP(Clear(), Dirty(&g_m.m_requests.m_queue)->Queue::Pop(), !g_texts && g_m.m_requests.m_queue.m_used == 0, 8); LATE(Clear(), Dirty(&g_m.m_requests.m_queue)->Queue::Pop(), !g_texts, 1);''',RQ)
t('00c1afb0','returns the count','''    Clear(); g_m.m_requests.m_queue.m_used = 0x80000003; CHECK(Dirty(&g_m.m_requests.m_queue)->Queue::GetCount() == 0x80000003); g_m.m_requests.m_queue.m_used = 0; CHECK(Dirty(&g_m.m_requests.m_queue)->Queue::GetCount() == 0); CHECK(g_m.m_requests.m_queue.m_capacity == 4);''')
t('00c1afc0','1 when the count has reached the capacity, unsigned, else 0','''    static const unsigned long v[] = { 0, 1, 3, 4, 5, 0x7fffffff, 0x80000000, 0xffffffff }; for (int i = 0; i < 8; ++i) for (int j = 0; j < 8; ++j) { Clear(); g_m.m_requests.m_queue.m_used = v[i]; g_m.m_requests.m_queue.m_capacity = v[j]; CHECK(Dirty(&g_m.m_requests.m_queue)->Queue::IsFull() == (long)(i >= j)); }''')
t('00c1b460','index of the oldest item: write index minus count, one capacity more when that is negative','''    for (unsigned long cap = 1; cap < 9; ++cap) for (unsigned long at = 0; at < cap; ++at) for (unsigned long used = 0; used <= cap; ++used) { Clear(); Queue& q = g_m.m_requests.m_queue; q.m_capacity = cap; q.m_writeIndex = at; q.m_used = used; int i = Dirty(&q)->Queue::OldestIndex(); CHECK(i == (used <= at ? (int)(at - used) : (int)(at + cap - used)) && q.m_used == used && q.m_writeIndex == at); }''')
t('00c1afd0','a lock, the queue it gets and a semaphore (0, capacity)','''    Mailbox* m = &g_m.m_requests.m_mailbox; Clear(); m->m_pQueue = 0; CHECK(Dirty(MakeMailboxR)(m, 0, (void*)0x1230, 17) == m); ORDER("CS"); CHECK(m->m_pQueue == (void*)0x1230 && g_initial == 0 && g_maximum == 17 && g_lastSection == &m->m_lock && g_lastSemaphore == &m->m_available);
    SWEEP(Quiet(), Dirty(MakeMailboxR)(m, 0, 0, 1), !g_sections && !g_semaphores, 2);''','''extern "C" void* __fastcall MakeMailboxR(void* self, int, void* queue, long capacity);
#pragma comment(linker, "/alternatename:@MakeMailboxR@16=??0?$PKCMailbox@USFileRequest@@@@QAE@PAV?$PKCQueue@USFileRequest@@@@J@Z")
''')
QU='''struct Other : PKCQueue<SFileRequest> { unsigned long count; long full; const SFileRequest* pushed; virtual SFileRequest Pop() { CHECK(g_locks == 1); Step('o'); Fuse(); return Make(40); } virtual long Push(const SFileRequest* r) { CHECK(g_locks == 1); pushed = r; Step('i'); Fuse(); return 1; } virtual unsigned long GetCount() { CHECK(g_locks == 1); Step('#'); return count; } virtual long IsFull() { CHECK(g_locks == 1); Step('?'); Fuse(); return full; } }; static Other g_queue;
'''
t('00c1b030','waits for the semaphore, then takes an item under the lock; an empty queue at that point traces line 63 and breaks','''    Clear(); Mailbox* m = &g_m.m_requests.m_mailbox; m->m_pQueue = &g_queue; g_queue.count = 1; SFileRequest r = Dirty(m)->Receive(); ORDER("WL#oU"); CHECK(Is(r, 40) && g_lastSemaphore == &m->m_available && g_lastLock == &m->m_lock && !g_hooks); g_queue.count = 0x80000000; Dirty(m)->Receive(); ORDER("WL#oU");
    g_queue.count = 0; r = Dirty(m)->Receive(); ORDER("WL#HBoU"); CHECK(Is(r, 40) && !strcmp(g_line, "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCMailbox.h(63) : the queue is out of step with the mailbox handler\\n")); g_pfnAssertHook = 0; Dirty(m)->Receive(); ORDER("WL#BoU"); g_pfnAssertHook = Sink;
    SWEEP((g_breaks = 0, Quiet()), Dirty(m)->Receive(), !g_locks && !g_texts, 11); LATE((g_breaks = 0, Quiet()), Dirty(m)->Receive(), !g_locks && !g_texts, 2);''',RQ+QU)
t('00c1b130','under the lock: a full queue 1; else the semaphore counts on, then the item goes in, 0','''    Clear(); Mailbox* m = &g_m.m_requests.m_mailbox; m->m_pQueue = &g_queue; SFileRequest r = Make(3); g_queue.full = 0; CHECK(Dirty(m)->Send(&r) == 0); ORDER("L?RiU"); CHECK(g_queue.pushed == &r && g_lastSemaphore == &m->m_available && g_lastLock == &m->m_lock);
    g_queue.full = -1; CHECK(Dirty(m)->Send(&r) == 1); ORDER("L?U"); g_queue.full = 0; SWEEP(Quiet(), Dirty(m)->Send(&r), !g_locks, 4); LATE(Quiet(), Dirty(m)->Send(&r), !g_locks, 1);''',RQ+QU)
t('00c1b1e0','gives the node to slot 0 of the allocator, then clears the pointer','''    Free_ f; Node* n = &g_node[3]; f.at = &n; Dirty(&f)->IMapNodeAllocator<Node>::Release(&n); CHECK(n == 0 && f.node == &g_node[3] && f.calls == 1 && f.seen == &g_node[3]);''','struct Free_ : IMapNodeAllocator<Node> { void* node; Node** at; Node* seen; int calls; Free_() : calls(0) { } virtual void Free(void* p) { node = p; seen = *at; ++calls; } virtual void* Allocate() { CHECK(!"Allocate"); return 0; } };\n')
def rot(side): return '''    int turned = 0;
    for (int run = 0; run < 600; ++run) {
        int n = 2 + run %% 30; Tree(n); Node* x = &g_node[Random(n)]; if (x->%s == g_nil) continue; ++turned; Take(0); Turn(&g_map.Root, g_nil, x, %d); Take(1); CHECK(!Same(0, 1)); Put(0); Dirty(&g_map)->Rotate%s(x); Take(2); CHECK(Same(1, 2)); Node* o[64]; CHECK(Walk(g_map.Root, 0, o, 0) == n);
    }
    CHECK(turned > 200); ORDER("");'''%(('Right',0,'Left') if side==0 else ('Left',1,'Right'))
t('00c1b200','turns a node down to the left, on 600 random search trees, word for word as a second statement of the rule does it',rot(0))
t('00c1b250','turns a node down to the right, on 600 random search trees, word for word as a second statement of the rule does it',rot(1))
t('00c1b2a0','destroys the mailbox (semaphore, lock), then the queue with its slots','''    Clear(); g_watch = true; CRequestQueue* q = &g_m.m_requests; q->m_queue.m_pSlots = (SFileRequest*)g_block[9]; Quiet(); g_sections = g_semaphores = g_blocks = 1; Dirty(EndQueues)(q); ORDER("scd"); CHECK(g_deleted == g_block[9] && g_lastSemaphore == &q->m_mailbox.m_available && g_lastSection == &q->m_mailbox.m_lock);
    LATE((Clear(), q->m_queue.m_pSlots = (SFileRequest*)g_block[9], g_sections = g_semaphores = g_blocks = 1), Dirty(EndQueues)(q), !g_sections && !g_semaphores && !g_blocks, 2);''')
t('00c1b320','slot 0 of the table: gives the node back to the heap','''    typedef void (__fastcall* Free_)(void* self, int, void* node); Clear(); g_watch = true; Dirty((Free_)g_heapTable[0])(&g_m.m_allocator, 0, &g_node[4]); ORDER("d"); CHECK(g_deleted == &g_node[4]); Dirty((Free_)g_heapTable[0])(&g_m.m_allocator, 0, 0); CHECK(g_deleted == 0);''')
t('00c1b330','slot 1 of the table: one node of 0x18 bytes from the heap, 0 without memory','''    typedef void* (__fastcall* Allocate_)(void* self); Clear(); g_watch = true; CHECK(Dirty((Allocate_)g_heapTable[1])(&g_m.m_allocator) == g_block[0] && g_size == 0x18 && g_size == sizeof(Node)); ORDER("n"); g_none = true; CHECK(Dirty((Allocate_)g_heapTable[1])(&g_m.m_allocator) == 0);''')
t('00c1b340','an empty queue with room for the capacity it gets','''    Clear(); g_watch = true; Queue& q = g_m.m_requests.m_queue; for (long cap = 1; cap < 5; ++cap) { memset((void*)&q, 0x33, sizeof q); g_nextBlock = 0; Quiet(); CHECK(Dirty(MakeQueueR)(&q, 0, cap) == &q); ORDER("n"); CHECK(g_size == cap * 0x1c && q.m_pSlots == (SFileRequest*)g_block[0] && q.m_capacity == (unsigned long)cap && !q.m_used && !q.m_writeIndex && *(void**)&q == g_queueTable); }''',QT+'''extern "C" void* __fastcall MakeQueueR(void* self, int, long capacity);
#pragma comment(linker, "/alternatename:@MakeQueueR@12=??0?$PKCStaticQueue@USFileRequest@@@@QAE@J@Z")
''')
t('00c1b470','repairs the tree after a red node has been hung in: 1500 random trees, word for word as a second statement of the rules does it, and the result is a red-black tree','''    int turned = 0;
    for (int run = 0; run < 1500; ++run) {
        int n = run % 40; Tree(n); Node* z = Hang(NewKey(), 1); Take(0); Node* root = g_map.Root; RefInsertFix(&g_map.Root, g_nil, z); turned += root != g_map.Root; Take(1); Put(0); Dirty(&g_map)->InsertFixup(z); Take(2); CHECK(Same(1, 2)); Sound(n + 1);
    }
    CHECK(turned > 50); ORDER("");''')
RM='''// takes the node with `key` out, without the repair; returns the node whose place has been filled, and in `black` whether the tree lost a black node
static Node* Out(Node* z, bool* black, Node** freed)
{
    Node* y = z; if (z->Left != g_nil && z->Right != g_nil) for (y = z->Right; y->Left != g_nil;) y = y->Left; Node* x = y->Left == g_nil ? y->Right : y->Left;
    x->Parent = y->Parent; if (!y->Parent) g_map.Root = x; else (y == y->Parent->Left ? y->Parent->Left : y->Parent->Right) = x; z->Key = y->Key; z->Value = y->Value; *black = y->Colour == 0; *freed = y; return x;
}
'''
t('00c1b560','repairs the tree after a black node has gone: 1500 random trees, word for word as a second statement of the rules does it, and the result is a red-black tree','''    int repaired = 0;
    for (int run = 0; run < 1500; ++run) {
        int n = 1 + run % 40; Tree(n); bool black; Node* freed; Node* x = Out(&g_node[Random(n)], &black, &freed); if (!black) continue; ++repaired; Take(0); RefRemoveFix(&g_map.Root, g_nil, x); Take(1); Put(0); Dirty(&g_map)->DeleteFixup(x); Take(2); CHECK(Same(1, 2)); Sound(n - 1);
    }
    CHECK(repaired > 400); ORDER("");''',RM)
t('00c1b720','a known key 2, no memory 1, neither changes the tree; else a red node at its place in the unsigned order, repaired, the remembered node forgotten, 0','''    g_watch = true;
    for (int run = 0; run < 1000; ++run) {
        int n = run % 40; Tree(n); g_map.LastFound = n ? &g_node[0] : g_nil; SOpenFile file, *value = &file; unsigned long key = NewKey(); if (n && run % 4 == 1) key = g_node[Random(n)].Key; g_none = run % 9 == 4; bool known = Has(g_map.Root, key); Quiet(); Take(0);
        long r = Dirty(&g_map)->Insert(&key, &value);
        if (known || g_none) { CHECK(r == (known ? 2 : 1)); Take(1); CHECK(Same(0, 1)); ORDER(known ? "" : "n"); continue; }
        CHECK(r == 0 && g_map.LastFound == 0 && g_size == sizeof(Node)); ORDER("n"); Node* x = (Node*)g_block[0]; CHECK(x->Key == key && x->Value == &file); Sound(n + 1); CHECK(Has(g_map.Root, key));
        Put(0); memset(&g_node[n], 0x5a, sizeof(Node)); Node* z = Hang(key, 1); RefInsertFix(&g_map.Root, g_nil, z); Node* a[64]; int k = Walk(g_map.Root, 0, a, 0); char want[64][3]; for (int i = 0; i < k; ++i) { want[i][0] = (char)a[i]->Colour; want[i][1] = a[i]->Parent ? (char)(a[i]->Parent - g_node) : -1; }
        Put(0); g_nextBlock = 0; Dirty(&g_map)->Insert(&key, &value); Walk(g_map.Root, 0, a, 0); for (int j = 0; j < k; ++j) CHECK((char)a[j]->Colour == want[j][0] && (a[j]->Parent ? a[j]->Parent == x ? (char)n : (char)(a[j]->Parent - g_node) : -1) == want[j][1]); g_log[0] = 0;
    }
    SOpenFile* v = 0; unsigned long fresh = 1; SWEEP((Tree(5), fresh = NewKey(), Take(0)), Dirty(&g_map)->Insert(&fresh, &v), (Take(1), Same(0, 1)), 1);''')
t('00c1b7d0','takes the node with the key out (through the remembered node if that has the key), repairs the tree, frees the node and forgets the remembered one, 0; an unknown key 3 and nothing changes','''    g_watch = true; int two = 0, cached = 0;
    for (int run = 0; run < 2000; ++run) {
        int n = run % 40; bool known = n && run % 5; Tree(n); Node* z = known ? &g_node[Random(n)] : 0; unsigned long key = known ? z->Key : NewKey(); int mode = run % 3; g_map.LastFound = mode == 0 || !n ? 0 : mode == 1 && known ? z : &g_node[Random(n)]; cached += g_map.LastFound == z; Take(0);
        bool black; Node* freed = 0; if (known) { two += z->Left != g_nil && z->Right != g_nil; Node* x = Out(z, &black, &freed); if (black) RefRemoveFix(&g_map.Root, g_nil, x); g_map.LastFound = 0; } Take(1); Put(0); Quiet(); g_deleted = 0;
        CHECK(Dirty(&g_map)->Remove(&key) == (known ? 0 : 3)); Take(2); CHECK(Same(1, 2)); CHECK(g_deleted == freed); ORDER(known ? "d" : ""); Sound(known ? n - 1 : n);
    }
    CHECK(two > 200 && cached > 300);''',RM)
t('00c1b6b0','slot 1 of the table: destroys the manager, frees it only when bit 0 is set, returns it','''    typedef void* (__fastcall* End)(void* self, int, unsigned int flags); Import("Sleep", Nap); Import("CloseHandle", Shut); g_watch = true;
    for (unsigned int f = 0; f < 4; ++f) { Ready(false); CHECK(Dirty((End)g_managerTable[1])(&g_m, 0, f) == &g_m); ORDER(f & 1 ? "LRUWhsscdcd" : "LRUWhsscdc"); CHECK(g_deleted == (f & 1 ? (void*)&g_m : (void*)g_block[40]) && !g_sections && !g_semaphores); }''',DM+DT)
t('00c1b6d0','makes the queue, then the mailbox on it with the same capacity','''    Clear(); g_watch = true; CRequestQueue* q = &g_m.m_requests; memset((void*)q, 0x33, sizeof *q); g_nextBlock = 0; Quiet(); CHECK(Dirty(MakeQueuesR)(q, 0, 3) == q); ORDER("nCS"); CHECK(g_size == 3 * 0x1c && q->m_queue.m_capacity == 3 && q->m_queue.m_pSlots == (SFileRequest*)g_block[0] && !q->m_queue.m_used && !q->m_queue.m_writeIndex && q->m_mailbox.m_pQueue == &q->m_queue && g_maximum == 3 && !g_initial && g_lastSection == &q->m_mailbox.m_lock && g_lastSemaphore == &q->m_mailbox.m_available);
    SWEEP((Quiet(), g_nextBlock = 0), Dirty(MakeQueuesR)(q, 0, 3), !g_sections && !g_semaphores && !g_blocks, 3);''','''extern "C" void* __fastcall MakeQueuesR(void* self, int, long capacity);
#pragma comment(linker, "/alternatename:@MakeQueuesR@12=??0CRequestQueue@@QAE@J@Z")
''')
T['00c1aea0']=(T['00c1aea0'][0],T['00c1aea0'][1].replace(' && *(void**)&q == WANT_TABLE',' && *(void**)&q == g_queueTable'),T['00c1aea0'][2])
for a,(what,body,pre) in T.items():
    b=re.search(r"Address = '%s'.*?\n    \}"%a,ps,re.S)[0]; f=re.search(r"TestSource = '([^']*)'",b)[1]; p=re.search(r"PassPattern = '([^']*)'",b); p=p[1] if p else a+'_TEST PASS'
    open(K+os.path.basename(f),'w').write('// Behaviour test of 0x%s, run on the object of the unit: %s.\n#define ROW "%s"\n#define PASS "%s"\n#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"\n%sstatic void Test()\n{\n%s\n}\n'%(a.upper(),what,a,p,pre,body))
rows=open(os.environ['L']+'/kit_C_STRONG_2C/rows.txt').read().split(); print(len(T),'tests; rows without:',[r for r in rows if r not in T])
