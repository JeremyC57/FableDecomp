"""newhdr.py: shared headers for base classes that have none (FableWin.pdb class record, members and sizes of Ego_r.pdb); adds them to the overlay and to recipes.pkl"""
import os,pickle,edit,virt
S=os.environ['S']; R=S+'/research/RS2/work/'; V=virt.V()
N={'CCreatureAction_CastWillDrainLifeSpell':('CCombatActionBase',['long Level;                                          // Ego_r.pdb +0x12C','long DrainDefIndex;                                  // Ego_r.pdb +0x130']),
 'CTCCarriedActionUseGive':('CTCCarriedActionUseBase',[]),'CAIStateGroup_CreatureIdleUnderground':('CAIStateGroupBase',[]),
 'CTCDiceGame':('CTCBase',['long NumberOfPlayers;                                // Ego_r.pdb +0x0C','CIntelligentPointer<CThing> CurrentPlayer;           // Ego_r.pdb +0x10'])}
def main():
    rc=pickle.load(open(R+'recipes.pkl','rb'))
    for c,(b,mem) in N.items():
        g='FABLE_ENGINE_%s_H'%c.upper(); ctor=[m['text'] for m in V.rec(c)[1] if m['name']==c and not m['artificial'] and 'const '+c+' &' not in m['text']]
        t='class %s : public %s {\npublic:\n%s%s};\n'%(c,b,''.join('    %s;\n'%x for x in ctor),''.join('    %s\n'%x for x in mem))
        t,no=edit.rewrite(t,c,V); inc,fwd,_=edit.forwards(V,[c])
        pre=['#include "%s"'%rc[b][1]]+(['#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CIntelligentPointer.h"'] if 'CIntelligent' in ''.join(mem) else [])
        t='#ifndef %s\n#define %s\n// %s: base class and virtual functions of FableWin.pdb\'s class record, members of Ego_r.pdb. Includers define what %s needs first.\n'%(g,g,c,rc[b][1])+'\n'.join(pre+inc+fwd)+'\n'+t+'#endif\n'
        open(R+'ov/engine/'+c+'.h','w').write(t); rc[c]=(list(rc[b][0])+['#include "engine/%s.h"'%c],'engine/%s.h'%c); print(t)
    pickle.dump(rc,open(R+'recipes.pkl','wb'))
if __name__=='__main__': main()
