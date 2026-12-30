from hx import *
# shared headers instead of local models (local_models.py), and the prepared texts that need another form
PT='texts/'
def X(a,*subs):
    if a in LEFT: return
    """the prepared text (texts/), then the edits"""
    t=text(PT+src(a)).replace('\r\n','\n')
    for o,n in subs:
        if hasattr(o,'sub'): t,k=o.subn(lambda m:n,t); assert k,(a,o.pattern[:60])
        else: assert o in t,(a,o[:80]); t=t.replace(o,n)
    put(a,t)
T('0062e2b0',d('BASE_OBJECT CINTELLIGENTPOINTER CCREATUREACTIONBASE CCOMBATACTIONBASE_STRIKEEVENT STLP_LIST')+i('stlport/fable_containers.h CCombatActionBase')+'''
template void std::_List_base<CCountedPointer<CCombatActionBase::CStrikeEvent>, std::allocator<CCountedPointer<CCombatActionBase::CStrikeEvent> > >::clear();
''')
X('00789900',(B('class CTCMoneyReceiver { public:','};\n'),'#include "engine/CTCMoneyReceiver.h"\n'),('m_defaultBribeAmount','AmountOfMoneyWanted'),('m_pThing','ParentThing'))
