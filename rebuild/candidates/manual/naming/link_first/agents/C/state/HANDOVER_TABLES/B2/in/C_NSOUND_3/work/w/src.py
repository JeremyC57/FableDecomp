# src.py: the rows on the three shared descriptions. TEXT[row]; edit3.py takes them at its end
import re
exec(open('SCRATCH/lanes/CD2/n3/w/hdr3.py').read())
B='SCRATCH/lanes/CD2/n3/old_pass1/src/'; T=lambda r: open(B+r+'.cpp').read()
def cut(t,a,b,new): assert t.count(a)==1,(a[:50],t.count(a)); i=t.index(a); return t[:i]+new+t[t.index(b,i):]
MI='#include "libpk/PKCTRRedblackMap.h"\n\n'; X={}
for r in('00c1b200','00c1b250','00c1b470'): X[r]=cut(T(r),'struct PKCTRRedblackMapNode {','void PKCTRRedblackMap::',MI)
X['00c1b470']=sub(X['00c1b470'],('// Layout: local model (no engine header; the container is not in the PDB type set).\n',''))
MM='#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS\n#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS\n'
t=T('00c1a510'); t=cut(t,'struct SOpenFile_00c1a370 {','// Insert 0x00C1B720 has its one body here',MM+'#include "libpk/PKCDefaultFileManager.h"\n\n'); t=cut(t,'struct PKCDefaultFileManager {','bool PKCDefaultFileManager::OpenFile','')
X['00c1a510']=sub(t.replace('SOpenFile_00c1a370','SOpenFile'),('#include "libpk/PKCProtectionInstance.h"\n','#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE\n#include "libpk/PKCProtectionInstance.h"\n'))
t=T('00c1ac40'); t=cut(t,'struct SFileRequest {','inline CRequestQueue::CRequestQueue','''// Table (kit C_PKTABLES_1, 2026-12-25): the interface 0x012B2FB8 and this class 0x012B30E4 have two slots, Open and the deleting destructor; the row had only
//   the destructor, in slot 0. The interface comes from the shared header now.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_PKCFILEMANAGER_INLINE_DTOR
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CTOR
'''+MM+'#include "libpk/PKCDefaultFileManager.h"\n\n')
X['00c1ac40']=sub(t,('m_80(0)','m_nextKey(0)'),('// The queue, the mailbox, the semaphore and the critical section come from libpk/PKCMailbox.h.','// The class comes from libpk/PKCDefaultFileManager.h, its map from libpk/PKCTRRedblackMap.h, its queue, mailbox, semaphore and critical section from libpk/PKCMailbox.h.'))
RD='#define FABLE_RETAIL_PKCBUFFEREDREADER_POLL_PASS23\n#define FABLE_RETAIL_PKCBUFFEREDREADER_MEMBERS\n#include "libpk/PKCBufferedReader.h"\n'
t=T('00c4b270'); t=cut(t,'#define FABLE_RETAIL_PKCMAILBOX_BUFFEREDREADER_PASS23','PKCBufferedReader::~PKCBufferedReader()\n{',RD+'\n')
X['00c4b270']=sub(t,('    delete m_pBufferMemory;\n    delete m_pBufferStates;\n','    delete m_pBufferStates;\n    delete m_pBufferMemory;\n'),('the buffer memory (+4) and the buffer-state array (+0x1c) freed','the buffer states (+4) and the buffer memory (+0x1c) freed'),('the read signal (+0x48:','the mailbox (+0x48:'),('the read signal 0x00C4BC20','the mailbox 0x00C4BC20'),("the read signal's implicit destructor","the mailbox's implicit destructor"))
t=T('00c4b300'); t=cut(t,'#define FABLE_RETAIL_PKCMAILBOX_BUFFEREDREADER_PASS23','#define FABLE_RETAIL_CSTRING_BUILDERS','#define FABLE_RETAIL_CSEGMENTFILE_PASS23\n'+RD); t=cut(t,'class PKCReadSource {','PKCBufferedReader::PKCBufferedReader(void* source','')
X['00c4b300']=sub(t,('    , m_28(0)','    , m_firstBuffer(0)'),('    , m_6c(0)','    , m_completedReadOffset(0)'),('// Layout: the landed ~PKCBufferedReader 0x00C4B270 model; +0x04 is','// Layout: libpk/PKCBufferedReader.h; +0x04 is'))
# noinline and auto_inline taken away once (29 December): both rows stay equal without
X['00c1a510']=sub(X['00c1a510'],('#pragma auto_inline(off)\n',''),('#pragma auto_inline(on)\n',''),("//   (`#pragma auto_inline(off)`; it only reads through the pointer) keeps","//   (it only reads through the pointer, and VC7.1 calls it) keeps"))
X['00c16c10']=sub(T('00c16c10'),('static __declspec(noinline) long','static long'),('as a same-TU `static __declspec(noinline)` with a same-TU caller VC7.1 /O2','as a `static` function with a caller in the same file VC7.1 /O2'))
X['00c26480']=sub(T('00c26480'),('`m_lastUse = manager->m_useStamp; ++manager->m_useStamp;`: the store','`m_lastUse = ..UseStamp; ++..UseStamp;`: the store'))
if 'OUT' in globals(): OUT.update(X)
