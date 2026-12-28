import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from r3 import *
import r1
def crate(n): return '''bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);
inline NScript::CPersonalScript_EmptyScript::CCrate%(n)d::CCrate%(n)d(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(parent.Game, me), ParentClass(parent) { PMasterData = (CEmptyData*)data; }
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CPersonalScript_EmptyScript::CCrate%(n)d::Alloc(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{ return CCountedPointer<CEntityScriptBase>(new CCrate%(n)d(parent, data, me)); }
inline void NScript::CPersonalScript_EmptyScript::CCrate%(n)d::Main()
{
    CScriptThing marker = Game.GetThingWithScriptName("CrateDeathMarker");
    SetPredicate(CIsThingAlive(Me) && CIsThingAlive(marker));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    while (!IsDistanceBetweenThingsUnder(Me, marker, 2.0f)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game.CreateExplosion("THING_EXPLOSION_BLASTBOX", Me.GetPos(), 0, "");
    Game.RemoveThing(Me, false, true);
}
'''%{'n':n}
def mk4(order,parts,crates=(1,)):
    t=mk2(order.replace('1','').replace('2',''),parts)
    a='// Fidelity: scaffolding, not retail. AUTH30'
    assert a in t
    t=t.replace(a,''.join(crate(n) for n in crates)+a)
    r=''.join('CinemaAllocator GetCrate%dAllocator() { return &CinemaScript::CCrate%d::Alloc; }\n'%(n,n) for n in crates)
    k=BW if BW in t else CM
    if order[0]=='G' : return t.replace(G,G+r)
    return t.replace(k,r+k,1)
if __name__=='__main__':
    J=[(o,p,c) for o in ('BC','GBC') for p in ('2','13','D13','y13','z13','D2','Da13') for c in ((1,),(1,2))]
    with cf.ThreadPoolExecutor(4) as e:
        for r in e.map(lambda j: run1('r4_%s_%s_%d'%(j[0],j[1],len(j[2])),mk4(*j)),J): print(short(r)[:600])
