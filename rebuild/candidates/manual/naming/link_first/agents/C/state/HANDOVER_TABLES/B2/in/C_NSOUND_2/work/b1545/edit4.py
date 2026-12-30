# edit4.py: 29 December, 05:06: the queue's members come from libpk/PKCStaticQueue.h of C_NTEXT_10 (switches _BODIES and _PUSH_POP); the buffered reader's queue is PKCStaticQueue<unsigned long>
s=open('SCRATCH/lanes/CD2/n2/edit3.py').read(); exec(s[:s.index('for r in (')])
BO='#define FABLE_RETAIL_PKCSTATICQUEUE_BODIES\n#include "libpk/PKCStaticQueue.h"\nstruct SDecoderMessage;\n\n'
cut('00c48de0','#include "libpk/PKCStaticQueue.h"','template unsigned long',BO); cut('00c48df0','#include "libpk/PKCStaticQueue.h"','template long',BO); cut('00c48f20','#include "libpk/PKCStaticQueue.h"','template int',BO)
# Pop: the strings of the trace come with the header
cut('00c48e00','#include "fable_compiler.h"','// Inline-budget: FABLE_RETAIL_SDECODERMESSAGE_COPY_EXPANDED','#include "fable_compiler.h"\n')
rep('00c48e00',('#define FABLE_RETAIL_SDECODERMESSAGE_COPY_EXPANDED\n','#define FABLE_RETAIL_PKCSTATICQUEUE_PUSH_POP\n#define FABLE_RETAIL_SDECODERMESSAGE_COPY_EXPANDED\n'))
cut('00c48e00','template<class T> T PKCStaticQueue<T>::Pop()','template SDecoderMessage PKCStaticQueue','')
# --- the buffered reader
rep('00c4b270',('struct SReadRequest { unsigned long m_id; };            // one word: the request id (the landed 0x00C4BB00)\n\n',''),
 ('PKCStaticQueue<SReadRequest> m_requests;            // +0x34; constructor','PKCStaticQueue<unsigned long> m_requests;           // +0x34: the request ids; constructor'),
 ('PKCStaticQueue<SReadRequest>(count) 0x00C4BE80','PKCStaticQueue<unsigned long>(count) 0x00C4BE80'))
cut('00c4b300','#include "libpk/PKCProtectionInstance.h"\n','struct SStreamSegment {','''#define FABLE_RETAIL_PKCMAILBOX_BUFFEREDREADER_PASS23
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#include "libpk/PKCMailbox.h"
#include "libpk/PKCStaticQueue.h"
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
void* __cdecl operator new(unsigned int size);  // 0x00BFEA1A

''')
rep('00c4b300',('PKCStaticQueue<SReadRequest> m_requests;   // +0x34','PKCStaticQueue<unsigned long> m_requests;   // +0x34: the request ids'),
 ('Callees: PKCStaticQueue<SReadRequest>(long) 0x00C4BE80 (+0x34), PKCMailbox<SReadRequest>(PKCQueue<SReadRequest>*, long)','Callees: PKCStaticQueue<unsigned long>(long) 0x00C4BE80 (+0x34), PKCMailbox(void* queue, long)'))
print('ok 4')
