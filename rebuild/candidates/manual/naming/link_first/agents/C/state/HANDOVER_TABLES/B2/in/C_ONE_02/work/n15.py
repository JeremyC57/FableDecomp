"""n15.py : 30 Dec, C's stricter reading of local_models.py: every REVIEW class that a shared header has gets one real try on that header (7 rows)"""
from n10h import *
def head(a): return '\n'.join(l for l in rd(p(a)).split('\n') if l.startswith('//'))+'\n'
def cut(a,b,e,new):
    t=rd(p(a)); i=t.index(b); j=t.index(e,i)+len(e); assert t.count(b)==1; wr(p(a),t[:i]+new+t[j:])
# list
cut('0082b750','namespace std {\n','};\n}\n','''#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
''')
# pair
cut('0086a9d0','namespace std {\n','};\n}\n','#include "stlport/fable_containers.h"\n')
# _List_base
t=rd(p('007c4e80')); i=t.index('namespace std { template <class T0> class allocator; }'); wr(p('007c4e80'),t[:i]+'''#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingCreatureBase;

template void std::_List_base<CIntelligentPointer<CThingCreatureBase>, std::allocator<CIntelligentPointer<CThingCreatureBase> > >::clear();
''')
# CTextureMorphEntry
t=rd(p('00819320')); i=t.index('class CPixelFormat {'); L=[l for l in t[:i].split('\n') if l.startswith('//')]
k=next(n for n,l in enumerate(L) if l.startswith('// Identity:')); m=next(n for n,l in enumerate(L) if l.startswith('// Shape:'))
L=L[:k]+['// Identity: the only calls stand in vector<CTextureMorphEntry>::_M_fill_insert 0x0081D0B0; the five dwords are the members of engine/CTCHeroMorph.h (Ego_r.pdb).',
 '// Shape: STLport `fill` -- `for (; first != last; ++first) *first = val;` -- the implicit assignment is a five-dword block copy through esi/edi.']
L=[l.replace('20-byte texture-pool descriptors','20-byte entries') for l in L]
wr(p('00819320'),'\n'.join(L)+'''
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
template void __fastcall std::fill(CTextureMorphEntry*, CTextureMorphEntry*, const CTextureMorphEntry&);
''')
# vector
t=rd(p('00dfde30')); i=t.index('class CCPPointerInfo;'); wr(p('00dfde30'),t[:i]+'''#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY           // calls 0x00DFDE90
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL           // calls 0x008AC120
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"

template std::vector<CScriptThing>::vector(const std::vector<CScriptThing>&);
''')
# _Deque_base
cut('007b2db0','namespace std { template <class T> class allocator; }','std::_Deque_base<CCrimeWaitingForBribe> PendingCrimes;','%%CUT%%')
t=rd(p('007b2db0')); x=rd('w/C_ONE_02.bk15/src/compiled/'+ent['007b2db0']['Source'])
t=t.replace('%%CUT%%','''#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY   // the constructor does not call it; its home is another object
#include "stlport/fable_deque.h"
#include "engine/CCrimeWaitingForBribe.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
'''+x[x.index('class CThing;\nclass CDefPointeeBase;'):x.index('    std::_Deque_base<CCrimeWaitingForBribe> PendingCrimes;')]+'    std::deque<CCrimeWaitingForBribe>   PendingCrimes;')
t=t.replace('std::deque<CCrimeWaitingForBribe>   PendingCrimes;              //','std::deque<CCrimeWaitingForBribe>   PendingCrimes;              //'); wr(p('007b2db0'),t)
# IsOriginatorAlive
s=rd(W+'rebuild/src/compiled/'+ent['00910df0']['Source']); d=[l for l in s.split('\n') if l.startswith('#') and not re.search('CanBeSeen|AIACTIONS|SPEECH|PERFORMACTION|DeclarePlayerACriminal|MinionGuardHeard|EMovementType|FILTER_BIND3|CFilter_Bind3|MANAGER_FINDRECENT$',l)]
k=[i for i,l in enumerate(d) if l.startswith('#include')][0]
d[k:k]=['#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL','#define FABLE_RETAIL_GUARD_PLAYER_WEAPON_PASS32','#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOPLAYERWITHWEAPON_UPDATE']; j=next(i for i,l in enumerate(d) if 'CAIBrain.h' in l); d[j:j]=['#include "engine/CAIStateGroup_MinionGuardReactToPlayerWithWeapon.h"']; d+=['#include "engine/CFilter_Bind2.h"']
H='''// CAIStateGroup_MinionGuardReactToPlayerWithWeapon::IsAnotherGuardAdmonishingPlayer() -- is there a current
// Leaf: ?IsAnotherGuardAdmonishingPlayer@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@AAE_NXZ
// "guard warning" message (type 0x1b) that did NOT originate from this creature; on a hit adopt its id and its extra data.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00939D00, length 104 bytes (+ int3 padding).
// Callees: CAIStateGroupBase::PeekWorld @ 0x008FCFA0, CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<CMessageEventFilter_IsOfType,
//   CMessageEventFilter_IsOriginatorAlive> > @ 0x00939C60 (declared by the header).
// Text: the shared headers, as in the landed sibling CAIStateGroup_MinionGuardHeardYellForHelp::Update 0x00910DF0. The originator test is the 64-bit
//   comparison of the ids.'''
wr(p('00939d00'),H+'\n'+'\n'.join(d)+'''

bool CAIStateGroup_MinionGuardReactToPlayerWithWeapon::IsAnotherGuardAdmonishingPlayer()
{
    const CMessageEvent* event = PeekWorld().GetMessageEventManager().FindMostRecentMessage(
        GFFilter_Bind2(CMessageEventFilter_IsOfType((EMessageEventType)0x1b), CMessageEventFilter_IsOriginatorAlive()));
    if (event) {
        if (event->OriginatorUID != GetCreature().GetUniqueID()) {
            LastMessageHeard = event->MessageID;
            NumberOfTimesPlayerTold = event->ExtraData;
            return true;
        }
    }
    return false;
}
''')
