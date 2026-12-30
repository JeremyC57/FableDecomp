# edit5.py: 29 December, 08:56: the homes 00c4bb00 and 00c4be80 join (element type unsigned long); 00c47f10 on the text of C_NHEAD_3 (libpk/CPKDecompressedStream.h, GetLength)
s=open('SCRATCH/lanes/CD2/n2/edit3.py').read(); exec(s[:s.index('for r in (')])
def join(r):
    f=glob.glob(TR+'c?/*_%s.cpp'%r); assert len(f)==1; d=B+os.path.relpath(f[0],TR); os.makedirs(os.path.dirname(d),exist_ok=True); shutil.copy(f[0],d); os.chmod(d,0o644)
ID='T = unsigned long: Pop 0x00C4BEB0 hands the item back in eax, without a hidden pointer, so the item is no structure'
join('00c4bb00')
rep('00c4bb00',("fixed-capacity queue, T = SReadRequest: re-store the queue's vtable 0x012B8364 and free the one-word read-request records at +0x08","fixed-capacity queue, T = unsigned long: re-store the queue's vtable 0x012B8364 and free the array of request ids at +0x08"),
 ('// Leaf: ??1?$PKCStaticQueue@USReadRequest@@@@QAE@XZ','// Leaf: ??1?$PKCStaticQueue@K@@QAE@XZ'),
 ('FINDINGS chunk 439 "C4BB00 = the PKCReadRequestQueue dtor"','FINDINGS chunk 439'),
 ('so this is PKCStaticQueue<SReadRequest> (descriptive; no PDB covers libpk). Owner: the PKCBufferedReader (0x00C4B36F).','so this is PKCStaticQueue<T> (descriptive; no PDB covers libpk).\n//   '+ID+'.\n//   Owner: the PKCBufferedReader (its destructor 0x00C4B270 and the unwind funclets 0x01215DB0 and 0x01215DD8 call this one).'),
 ("the template's `delete[]` of a POD record calls","the template's `delete[]` of plain words calls"))
cut('00c4bb00','struct SReadRequest {','template<class T> PKCStaticQueue<T>::~PKCStaticQueue()\n{','#include "libpk/PKCStaticQueue.h"\n\n')
rep('00c4bb00',('    delete[] m_pRecords;','    delete[] m_pSlots;'),('template PKCStaticQueue<SReadRequest>::~PKCStaticQueue();','template PKCStaticQueue<unsigned long>::~PKCStaticQueue();'))
join('00c4be80')
rep('00c4be80',('fixed-capacity queue, T = SReadRequest (vtable','fixed-capacity queue, T = unsigned long (vtable'),('allocate the one-word records with','allocate the array of request ids with'),
 ('// Leaf: ??0?$PKCStaticQueue@USReadRequest@@@@QAE@J@Z','// Leaf: ??0?$PKCStaticQueue@K@@QAE@J@Z'),
 ('agent439 landed this as the non-template PKCReadRequestQueue::PKCReadRequestQueue. Its vtable','the first landed text had a class that is no template. Its vtable'),
 ('one class template: PKCStaticQueue<SReadRequest> (descriptive; no PDB covers libpk). Owner: 0x00C4B36F in the PKCBufferedReader code (.\\PKCBufferedReader.cpp).','one class template, PKCStaticQueue<T> (descriptive; no PDB covers libpk). '+ID+'.\n//   Owner: the constructor of PKCBufferedReader 0x00C4B300 (call at 0x00C4B36F, .\\PKCBufferedReader.cpp).'),
 ("`new T[capacity]` of a POD record calls","`new T[capacity]` of plain words calls"))
cut('00c4be80','struct SReadRequest {','template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity)\n','#include "libpk/PKCStaticQueue.h"\n\n')
rep('00c4be80',('      m_pRecords(new T[capacity]),\n      m_count(0),\n      m_head(0)\n','      m_pSlots(new T[capacity]),\n      m_used(0),\n      m_writeIndex(0)\n'),('template PKCStaticQueue<SReadRequest>::PKCStaticQueue(long);','template PKCStaticQueue<unsigned long>::PKCStaticQueue(long);'))
# --- the decoder's loop: the two classes of the shared header that C_NHEAD_3 brings
cut('00c47f10','class C16BitSamplePtr { public:','struct CDecoderCloseReplyMailbox','')
rep('00c47f10',('#include "libpk/CASyncDecoder.h"\n','#include "libpk/CASyncDecoder.h"               // the message, its arguments and the class\n#include "libpk/CPKDecompressedStream.h"       // the stream and C16BitSamplePtr\n'),
 ('CPKDecompressedStream ctor 0x00C62920 (0x14 bytes; dtor 0x00C62750,\n//   Seek 0x00C626A0),\n','CPKDecompressedStream ctor 0x00C62920, dtor 0x00C62750, Seek 0x00C626A0,\n'),
 ('long m_channels; long m_rate; long m_unitSize; };','long m_channels; long m_rate; long m_length; };'),('long unitSize = stream->GetUnitSize();','long length = stream->GetLength();'),('rate >= 1 && unitSize >= 0','rate >= 1 && length >= 0'),('reply.m_unitSize = unitSize;','reply.m_length = length;'))
# 29 December, 11:50: constructor and destructor once, in libpk/PKCStaticQueue.h behind FABLE_RETAIL_PKCSTATICQUEUE_CTOR_DTOR
SW='#define FABLE_RETAIL_PKCSTATICQUEUE_CTOR_DTOR\n'
cut('00c48db0','template<class T> PKCStaticQueue<T>::~PKCStaticQueue()\n{','template PKCStaticQueue<SDecoderMessage>','')
cut('00c48f80','template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity)\n','template PKCStaticQueue<SDecoderMessage>','')
cut('00c4bb00','template<class T> PKCStaticQueue<T>::~PKCStaticQueue()\n{','template PKCStaticQueue<unsigned long>','')
cut('00c4be80','template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity)\n','template PKCStaticQueue<unsigned long>','')
for r in('00c48db0','00c48f80'): rep(r,('#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL\n',SW+'#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL\n'))
for r in('00c4bb00','00c4be80'): rep(r,('#include "libpk/PKCStaticQueue.h"\n',SW+'#include "libpk/PKCStaticQueue.h"\n'))
rep('00c4be80',(SW,'#define FABLE_RETAIL_PKCQUEUE_NOVTABLE\n'+SW))
print('ok 5')
