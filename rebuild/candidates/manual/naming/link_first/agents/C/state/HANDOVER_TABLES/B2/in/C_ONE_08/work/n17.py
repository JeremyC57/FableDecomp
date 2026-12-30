from hx import *
# casts that say nothing: doubled brackets and a cast to the type the member has
def R(a,*s):
    t=text(ST+src(a)).replace('\r\n','\n')
    for o,n,k in s: assert t.count(o)==k,(a,o,t.count(o)); t=t.replace(o,n)
    put(a,t)
R('00698c30',('Thing(((CThing*)((CBaseIntelligentPointer*)&PObservedThing)->GetPItem()),*PDef','Thing((CThing*)((CBaseIntelligentPointer*)&PObservedThing)->GetPItem(),*PDef',2))
R('00687d50',('reinterpret_cast<const CPlayer*>(MyPlayer)->','MyPlayer->',1))
t=text(ST+src('0064e0da')).replace('\r\n','\n'); o="// STLport's pair constructor, expanded"; assert t.count(o)==1
put('0064e0da',t.replace(o,'// Inline-budget: forceinline -- Fable.exe builds the pair in place in this size-mode unit; an ordinary inline constructor is called instead.\n'+o))
