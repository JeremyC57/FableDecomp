"""mkrows.py : the thin rows and the head of the unit file. Per row: signature, what it does (the text of its test), evidence for the name, callers"""
import os,re,glob,sys,runpy
W=os.environ['W']+'/'; K=os.environ['L']+'/kit_C_STRONG_2C/'; D=K+'u/rebuild/src/compiled/00/c1/'
T=runpy.run_path(K+'mktests.py')['T']
N={l.split('\t')[0]:l.split('\t') for l in open(K+'names.tsv').read().split('\n') if l}
U='PKCDefaultFileManager_PKCDefaultFileManager_00c1ac40.cpp'
SRC='class proven by the traces ".\\PKCDefaultFileManager.cpp"; '
DES='method name descriptive (libpk has no PDB and no RTTI)'
I={
'00c19f60':('PKCFileManager::~PKCFileManager()','descriptive: the interface of PKCDefaultFileManager, class table 0x012B2FB8 = Open (pure), deleting destructor 0x00C19F70'),
'00c19f70':("PKCFileManager::`scalar deleting destructor'(unsigned int flags)",'compiler-generated, slot 1 of the class table 0x012B2FB8'),
'00c19f90':('PKCDefaultFileManager::GetUnitSize()',DES+'; the constructor 0x00C1AC40 stores the value at +0x84. Called by 0x00C32F30 and through it by CDefaultAudioFile::Read 0x00C32F60'),
'00c19fa0':('PKCDefaultFileManager::ReleaseFileObject(CAudioFile* file)',SRC+DES+'. Called by CDefaultAudioFile::Close 0x00C32FA0'),
'00c1a070':('PKCDefaultFileManager::GetFileSize(unsigned long key, unsigned long* size)',DES+'; the class by its members: lock +0x04, map +0x20. Called by CDefaultAudioFile::GetSize 0x00C32F40'),
'00c1a110':('PKCDefaultFileManager::QueueRead(unsigned long key, unsigned long offset, void* size, void* buffer, void* context, void* callback)',DES+'; the class by its members. Called by CDefaultAudioFile::Read 0x00C32F60, whose untyped arguments it takes'),
'00c1a230':('PKCDefaultFileManager::~PKCDefaultFileManager()',SRC+'class table 0x012B30E4'),
'00c1a370':('PKCDefaultFileManager::CloseFile(unsigned long key)',SRC+DES+'. Called by AsyncReadThread 0x00C1A9C0 after each request'),
'00c1a510':('PKCDefaultFileManager::OpenFile(const unsigned short* name, unsigned long* key)',SRC+DES+'. Called by Open 0x00C1ABB0'),
'00c1a870':('PKCDefaultFileManager::ReleaseFile(unsigned long key)',SRC+DES+'. Called by CDefaultAudioFile::Close 0x00C32FA0'),
'00c1a9c0':('PKCDefaultFileManager::AsyncReadThread()',SRC+DES+'. Called by ThreadProc 0x00C1AC30'),
'00c1abb0':('PKCDefaultFileManager::Open(const unsigned short* name)',DES+'; slot 0 of the class table 0x012B30E4'),
'00c1ac30':('PKCDefaultFileManager::ThreadProc(void* manager)',DES+'; the constructor 0x00C1AC40 gives it to CreateThread'),
'00c1adb0':('PKCMailbox<SFileRequest>::~PKCMailbox()','class from the trace "libpk\\PKCMailbox.h" in Receive 0x00C1B030, item descriptive; compiler-generated. No caller: it is written in place in 0x00C1B2A0. Was ~SPair_00c1adb0'),
'00c1ae20':('PKCTRRedblackMap<unsigned long, SOpenFile*>::PKCTRRedblackMap(IMapNodeAllocator<Node>* allocator)','descriptive. Called by the constructor of the manager 0x00C1AC40'),
'00c1ae50':('PKCTRRedblackMap<unsigned long, SOpenFile*>::Find(const unsigned long* key, SOpenFile** value)','descriptive. Called by GetFileSize, QueueRead (twice), CloseFile and ReleaseFile'),
'00c1aea0':('PKCStaticQueue<SFileRequest>::~PKCStaticQueue()','class from the traces "libpk\\PKCStaticQueue.h" in Push and Pop, item descriptive; class table 0x012B2FC8'),
'00c1aec0':('PKCStaticQueue<SFileRequest>::Push(const SFileRequest* item)','class from its own trace "libpk\\PKCStaticQueue.h"; method and item descriptive; slot 1 of the class table 0x012B2FC8'),
'00c1afb0':('PKCStaticQueue<SFileRequest>::GetCount()','class as in Push 0x00C1AEC0; method and item descriptive; slot 2 of the class table 0x012B2FC8'),
'00c1afc0':('PKCStaticQueue<SFileRequest>::IsFull()','class as in Push 0x00C1AEC0; method and item descriptive; slot 3 of the class table 0x012B2FC8'),
'00c1afd0':('PKCMailbox<SFileRequest>::PKCMailbox(PKCQueue<SFileRequest>* queue, long capacity)','class from the trace "libpk\\PKCMailbox.h" in Receive 0x00C1B030, item descriptive'),
'00c1b030':('PKCMailbox<SFileRequest>::Receive()','class from its own trace "libpk\\PKCMailbox.h"; method and item descriptive. Called by AsyncReadThread 0x00C1A9C0'),
'00c1b130':('PKCMailbox<SFileRequest>::Send(const SFileRequest* item)','class as in Receive 0x00C1B030; method and item descriptive. Called by QueueRead and by the destructor of the manager'),
'00c1b1e0':('IMapNodeAllocator<Node>::Release(Node** node)','descriptive. Called by Remove 0x00C1B7D0'),
'00c1b200':('PKCTRRedblackMap<unsigned long, SOpenFile*>::RotateLeft(Node* x)','descriptive, by what it does. Called by InsertFixup and DeleteFixup'),
'00c1b250':('PKCTRRedblackMap<unsigned long, SOpenFile*>::RotateRight(Node* x)','descriptive, by what it does. Called by InsertFixup and DeleteFixup'),
'00c1b2a0':('CRequestQueue::~CRequestQueue()','descriptive. Called by the destructor of the manager 0x00C1A230 and by the unwind code of it and of the constructor'),
'00c1b320':('CMapNodeAllocator<Node>::Free(void* node)','descriptive; slot 0 of the class table 0x012B30EC'),
'00c1b330':('CMapNodeAllocator<Node>::Allocate()','descriptive; slot 1 of the class table 0x012B30EC'),
'00c1b340':('PKCStaticQueue<SFileRequest>::PKCStaticQueue(long capacity)','class as in Push 0x00C1AEC0, item descriptive'),
'00c1b370':('PKCStaticQueue<SFileRequest>::Pop()','class from its own trace "libpk\\PKCStaticQueue.h"; method and item descriptive; slot 0 of the class table 0x012B2FC8'),
'00c1b460':('PKCStaticQueue<SFileRequest>::OldestIndex()','class as in Push 0x00C1AEC0; method and item descriptive. Called by Pop 0x00C1B370'),
'00c1b470':('PKCTRRedblackMap<unsigned long, SOpenFile*>::InsertFixup(Node* x)','descriptive, by what it does. Called by Insert 0x00C1B720'),
'00c1b560':('PKCTRRedblackMap<unsigned long, SOpenFile*>::DeleteFixup(Node* x)','descriptive, by what it does. Called by Remove 0x00C1B7D0'),
'00c1b6b0':("PKCDefaultFileManager::`scalar deleting destructor'(unsigned int flags)",'compiler-generated, slot 1 of the class table 0x012B30E4'),
'00c1b6d0':('CRequestQueue::CRequestQueue(long capacity)','descriptive. No caller: it is written in place in the constructor of the manager 0x00C1AC40'),
'00c1b720':('PKCTRRedblackMap<unsigned long, SOpenFile*>::Insert(const unsigned long* key, SOpenFile* const* value)','descriptive. Called by OpenFile 0x00C1A510'),
'00c1b7d0':('PKCTRRedblackMap<unsigned long, SOpenFile*>::Remove(const unsigned long* key)','descriptive. Called by CloseFile and ReleaseFile'),
'00c1ac40':('PKCDefaultFileManager::PKCDefaultFileManager(unsigned long unitSize)',SRC+'class table 0x012B30E4; the unit size by GetUnitSize 0x00C19F90'),
}
sz={l.split('\t')[0]:l.split('\t')[2] for l in open(W+'rebuild/oracles/auto-re-candidates.tsv',encoding='latin1') if l.startswith('00c1')}
for a,(sig,name) in I.items():
    f=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; old,leaf=N[a][3],N[a][3]
    if old=='same': leaf=re.search(r'(?m)^// Leaf: *(\S+)',open(f,encoding='latin1').read())[1]
    else: leaf=old.split('  ->  ')[1]
    h='// %s -- %s\n// Leaf: %s\n// Flags: /EHsc /Ob1\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s bytes.\n// Name: %s.\n'%(sig,T[a][0],leaf,a.upper(),sz[a],name)
    if a=='00c1ac40':
        u=open(D+U).read(); i=u.index('extern "C" {'); h+='''// Unit: all of libpk's PKCDefaultFileManager.cpp, 0x00C19F60-0x00C1B8A5; the other 38 rows of that range include this file. The twelve ordinary functions stand
//   here in the order of Fable.exe; the templates come from libpk/PKCTRRedblackMap.h, PKCStaticQueue.h and PKCMailbox.h, CRequestQueue from libpk/PKCDefaultFileManager.h.
// /Ob1: the library was compiled without automatic inlining; under /Ob2 the compiler writes other functions in place and six of the 39 differ.
// The compiler also writes five functions of Fable.exe that have no row; each comes out equal and has no call there, because every use is written in place:
//   0x00C1ADA0 constructor of PKCFileManager (stores 0x012B2FB8), 0x00C1AE00 CRequestQueue::GetMailbox, 0x00C1AE10 constructor of IMapNodeAllocator (0x012B2FC0),
//   0x00C1B1D0 constructor of PKCQueue<SFileRequest> (0x012B3084), 0x00C1B310 constructor of CMapNodeAllocator (0x012B30EC). The names are descriptive.
'''; open(D+U,'w').write(h+u[i:])
    else: open(D+os.path.basename(f),'w').write(h+'// Option S thin row: the function stands in the unit of PKCDefaultFileManager.cpp, in the row 0x00C1AC40 included below; no code of its own.\n#include "../src/compiled/00/c1/%s"\n'%U)
print(len(I),'rows')
