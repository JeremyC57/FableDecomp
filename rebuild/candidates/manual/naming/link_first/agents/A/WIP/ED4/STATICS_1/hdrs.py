"""0x0053D970 and 0x012289B0 on the shared headers, no new local class (run after hov.py and k5.py)"""
import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
def one(t,a,b): assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
t,n=rd(path('0053d970')); i=t.index('#define FABLE_RETAIL_STLP_FIND_INPUT'); j=t.index('void CMenuEntry::OnUnhovered()\n{'); k=t.index('// (observer slot 4'); h=t.index('// Name: Ego_r.pdb')
t=t[:k]+'''// (observer slot 4, +0x10 on this+4), free 0x00BFEA14 (MSVCR71 import) for the list node. The hovered list at 0x013B8AD4 is
// std::list<CHoverable*> CHoverable::GAlreadyHovered (Ego_r.pdb, protected static): find(this), then erase.
// Classes: engine/NUISystem_CMenuEntry.h and engine/NUISystem_CUIDef.h.
'''+t[h:i]+'''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_FIND_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CMENUENTRY_OVERRIDES
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "stlport/fable_algorithm.h"
#include "engine/NUISystem_CMenuEntry.h"

namespace NUISystem {
'''+t[j:]
wr(path('0053d970'),t,n)
t,n=rd(path('012289b0')); i=t.index('extern "C" void __cdecl free')
t=t[:i]+'''#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CArray.h"

CArray<CCharString> GForcedStaticMapUpdateList;   // 0x013B8678
'''
t=t.replace('`std::vector<CCharString> GForcedStaticMapUpdateList;`','`CArray<CCharString> GForcedStaticMapUpdateList;`'); wr(path('012289b0'),t,n)
