import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/tools')
from portlib import *
p=P('R2P3.orig','C_R2PLAIN_3')
B='#define FABLE_RETAIL_CAISTATEGROUPBASE\n#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS\n'
p('00944690',('((CAIStateGroupBase*)this)->DestroyItem','((CAIStateGroupItems*)this)->DestroyItem'),('#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CIntelligentPointer.h"\n','#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CIntelligentPointer.h"\n'+B+'#define FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29\n#include "engine/CAIStateGroupBase.h"\n'),
 cuts=[('class CAIStateGroupBase {','struct CAIStateGroupItems : public CAIStateGroupBase {           // the base of the flattened class; DestroyItem is protected\n    using CAIStateGroupBase::DestroyItem;                      // 0x008FD1B0\n};\n')])
p('00961550',('((CAIStateGroupBase*)this)->GetPlayerManager()','GetPlayerManager()'),('struct CAIStateGroup_BanditKingThrowWeapons\n{\n    virtual void v00();\n    CAIBrain* PBrain;                               // +0x04\n    unsigned char _pad08[0x0c];                     // +0x08\n','struct CAIStateGroup_BanditKingThrowWeapons : public CAIStateGroupBase\n{\n'),
 cuts=[('class CAIStateGroupBase {',B+'#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS\n#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH\n#include "engine/CAIStateGroupBase.h"\n')])
p('00abfcd0',('#include "engine/C3DMeshFileMaterialChunk.h"','#define FABLE_RETAIL_CCHUNKEDFILECHUNK\n#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK\n#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER\n#include "engine/CCountedPointer.h"\n#include "engine/CChunkedFileSuperChunk.h"\n#include "engine/C3DMeshFileMaterialChunk.h"'),cuts=[('class CChunkedFileSuperChunk {',)])
for r,o,b,s in (('00a0a840','00a0a880','_List_base','clear the nodes (out-of-line clear @ 0x00A0A720), then free the sentinel node'),('00a0a880','00a0a840','list','the implicit destructor, ~_List_base expanded')):
    p.write(r,f'''// std::{b}<CMeshBankManager::CMeshDataBankInfo>::~{b}() -- STLport 4.6 _list.h: {s}
// Leaf: X
// Retail: Fable.exe (TLC, VC7.1) @ 0x{r.upper()}, 25 bytes; unreferenced in retail (no call, no data).
// Identity: it calls 0x00A0A720, _List_base<CMeshBankManager::CMeshDataBankInfo>::clear. The twin 0x{o.upper()} has the same body: the lower one is
//   ~_List_base, the higher one ~list, as in 0x00442330 / 0x00443290 (descriptive_names.tsv line).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE                  // 0x00A0A720
#define FABLE_RETAIL_CMESHBANKMANAGER_CTOR_DTOR
#include "engine/CMeshBankManager.h"
#include "engine/CMeshDataBank.h"

template std::{b}<CMeshBankManager::CMeshDataBankInfo, std::allocator<CMeshBankManager::CMeshDataBankInfo> >::~{b}();
''')
t=open(p.O+'0057eff0.cpp').read(); t=cut(t,'class CHeroMarriageInfo {','#include "engine/CHeroMarriageInfo.h"\n'); p.write('0057eff0',t)
