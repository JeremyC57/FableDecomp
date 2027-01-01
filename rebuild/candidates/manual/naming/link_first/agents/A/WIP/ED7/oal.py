"""oal.py : stage $L/w/OAL = engine/CCombatActionBase.h, where the `public:` of FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30 no longer reaches OnAnimationLoaded (protected in all three PDBs)"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *
st=L7+(sys.argv[1] if len(sys.argv)>1 else 'w/OAL')+'/'; p='rebuild/include/engine/CCombatActionBase.h'; t=open(W+p,encoding='latin1',newline='').read()
a=''' CDefPointer<CMeleeCombatAbilityDef const > GetPMeleeAbility() const;
#endif
#ifndef FABLE_RETAIL_VT_CCOMBATACTIONBASE
 virtual void OnAnimationLoaded();
#endif
 CIntelligentPointer<CThing> PTarget;'''
b=''' CDefPointer<CMeleeCombatAbilityDef const > GetPMeleeAbility() const;
#endif
#ifndef FABLE_RETAIL_VT_CCOMBATACTIONBASE
#ifdef FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
protected:
#endif
 virtual void OnAnimationLoaded();   // protected: ?OnAnimationLoaded@CCombatActionBase@@MAEXXZ in the PDBs
#ifdef FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
public:
#endif
#endif
 CIntelligentPointer<CThing> PTarget;'''
crlf='\r\n' in t; a,b=(x.replace('\n','\r\n') if crlf else x for x in(a,b)); assert t.count(a)==1,t.count(a)
q=st+p; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t.replace(a,b))
