# mkin_fn2.py: in/C_TABFN_2 from the drafts nv/fn2 (24 rows), the nine tests, HAND/KIT/MODEL/rows
import os,re,glob
W=os.environ['W']; L=os.environ['L']; I=L+'/in/C_TABFN_2/'; D=L+'/nv/fn2/'
R='006b01d0 006b14b0 00702b10 00705c30 007234c0 00725000 00726700 00744f90 007b2800 007f2410 007feaf0 007ffd50 00842c00 00842c20 00842c30 00842c40 00842c50 00865b40 00870c40 00870c80 008717a0 0087fe60'.split()
for k in('src','tests'): os.makedirs(I+k,exist_ok=True)
slot={}
for l in open(os.environ['S']+'/wt_cb4_t/rebuild/manifest/rtti-vtables-full.tsv'):
    c=l.split('\t'); slot.setdefault(c[3],[]).append((c[0],c[1],c[2]))
S={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    c=l.rstrip('\n').split('\t'); S[c[0]]=c[1]
P='CCreatureAction_PerformExpression'
S.update({'00842c00':f'?PreventSneaking@{P}_Methods@@QAEXXZ','00842c50':f'?PreventSneaking@{P}Extended_Methods@@QAEXXZ','00842c20':f'?{P}_IsToHaveEmptyHands@@YIEPAUS@@@Z','00842c30':f'?{P}_IsToReplaceItemIfRemoved@@YIEPAUS@@@Z','00842c40':f'?{P}Extended_IsToReplaceItemIfRemoved@@YIEPAUS@@@Z',
 '00865b40':'?CCombatAction_GenericStrikeResponseKnockdownRecoverBase_IsOverrideableByActionOfSamePriority@@YI_NPAVCCombatAction_GenericStrikeResponseKnockdownRecoverBase@@@Z'})
H=[];K=[]
for r in R:
    t=open(D+r+'.cpp').read(); s=slot[r]; t=t.replace('slot SLOT of the class table TABLE',f'slot {s[0][2]} of the class table 0x{s[0][1].upper()}').replace('class table TABLE',f'class table 0x{s[0][1].upper()}')
    if r=='00865b40': t=t.replace('slot 60 of the class tables','slot 24 of four class tables (its own class 0x01271BAC, and three derived ones)')
    assert not re.search(r'\bTABLE\b|\bSLOT\b|"XX"',t),r
    open(I+f'src/{r}.cpp','w').write(t); n=re.search(r'^// Leaf: (\?\S+)',t,re.M)[1]; assert S[r]!=n,r
    H.append((r,S[r],n,r)); K.append((r,'NAMES','self','self','hand_port',n,r,''))
b=[h[2] for h in H if h[0]=='006b01d0'][0]
H.append(('00726700','?ResetPosition@CTCPhysicsBase_Calls@@QAEXABVC3DVector@@@Z',b,'006b01d0'))
w=lambda f,h,x:open(I+f,'w').write(h+'\n'+''.join('\t'.join(y)+'\n' for y in x))
w('HAND.tsv','owner\told\tnew\ttarget',H); w('KIT.tsv','address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags',K); w('MODEL.tsv','row',[(r,) for r in R]); open(I+'rows.txt','w').write('\n'.join(R)+'\n')
def T(r,*subs):
    t=open(glob.glob(f'{os.environ["S"]}/wt_cb4_t/rebuild/tests/*/*/*_{r}_test.cpp')[0]).read().replace('\r\n','\n')
    for a,b in subs: assert a in t,(r,a); t=t.replace(a,b)
    open(I+f'tests/{r}.cpp','w').write(t)
T('006b14b0',('long HasPositiveMass()','bool IsGravityEnabled()'),('b.HasPositiveMass() != 1','!b.IsGravityEnabled()'),('b.HasPositiveMass() != 0','b.IsGravityEnabled()'))
T('00702b10',('vfunc_6','OnInitialActivate'))
T('00705c30',('vfunc_6','OnInitialActivate'))
T('00725000',('SetForcedMoveToPos','SetForcedToMovePos'))
T('00744f90',('class C3DAnimationStateAlpha { public: int tag; };\n\n',''),('C3DAnimationStateAlpha* lastArg','bool lastArg'),('helperA','ResetPerceptionVariables'),('helperB(C3DAnimationStateAlpha* a)','BaseOnSetInLimbo(bool a)'),('this->helperB(a)','this->BaseOnSetInLimbo(in_limbo)'),
  ('AddCombinationBlend(C3DAnimationStateAlpha* a)','OnSetInLimbo(bool in_limbo)'),('{0,0,0,0}','{0,0,false,0}'),('    C3DAnimationStateAlpha alpha = {42};\n',''),('s.AddCombinationBlend(&alpha)','s.OnSetInLimbo(true)'),('s.lastArg==&alpha','s.lastArg'))
T('007feaf0',('IsActionPointOccupied','IsActionPointIndexBlocked'),('(CThing* user, C3DVector* position, CRightHandedSet* orientation, long index)','(CThing& user, C3DVector& position, CRightHandedSet& orientation, long index)'),
  ('index, 0, position, orientation, 1.0f)','index, 0, &position, &orientation, 1.0f)'),('(long)position->X, (long)position->Y','(long)position.X, (long)position.Y'),('CThingFilter_IsNot(user), CThingFilter_In2DRange(*position','CThingFilter_IsNot(&user), CThingFilter_In2DRange(position'),
  ('(&user, &pos, orient, 2)','(user, pos, *orient, 2)'),('(&user, &pos, orient, 0)','(user, pos, *orient, 0)'))
for r,x in(('00842c00',''),('00842c50','Extended')):
    c=P+x; row=open(I+f'src/{r}.cpp').read(); sw=row[row.index('#define'):row.index('#include "fable_string.h"')]
    T(r,(f'#include "engine/{c}.h"\n#include "rebuild_abi.h"\n',sw+f'#include "fable_string.h"\n#include "engine/CIntelligentPointer.h"\n#include "engine/{c}.h"\n#include "engine/CExpressionDef.h"\n'),
      (f'struct CExprField {{ void Assign(const char *name); }};\nstruct {c}_Methods : {c} {{\n    void PreventSneaking();\n}};\n',''),
      ('Assign("Expression_Picklock")','PExpressionDef->ScriptName != "Expression_Picklock"'),(' on the field at PExpressionDef_Object + 0x78.','; the ScriptName stands at +0x78 of the def, the def pointer at +0xa8.'),
      ('void CExprField::Assign(const char *name) { g_dst = this; g_name = name; ++g_calls; }','bool CDefString::operator!=(const char *name) const { g_dst = (void*)this; g_name = name; ++g_calls; return true; }'),
      (f'{c}_Methods* o = ({c}_Methods*)g_obj;',f'{c}* o = ({c}*)g_obj;'),('o->PExpressionDef_Object = (CDefPointeeBase*)g_holder;','*(void**)(g_obj + 0xa8) = g_holder;'),('o->PreventSneaking();',f'o->{c}::PreventSneaking();'))
