import os,json
W=os.environ['W']; K=os.environ['S']+'/p9_b1c/kits/B_RTREEBASIS_1'
import importlib.util,sys
sys.argv=['x']; exec(open(os.environ['S']+'/p9_b1c/mkbasis.py').read().split("def src(a)")[0])  # E, WIT
D={l.split('\t')[0]:l.split('\t') for l in open(W+'/rebuild/oracles/descriptive_names.tsv').read().splitlines()[1:]}
S={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q=l.split('\t'); S.setdefault(q[0],q[1])
kit=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']
des=['action\taddress\tsymbol\tbasis\tnote']
hand=[]
for a in list(E)+list(WIT):
    sym=S[a]; assert D[a][1]==sym,a
    kit.append('\t'.join([a,'B1','respell','X_self','self_other',sym,a,'']))
    hand.append('\t'.join([a,sym,sym,a]))
    if a in E:
        k,c,ct,ck,lo,hi=E[a]
        basis=("best-evidence:callee spelling + elimination (pair 0x%s / 0x%s, byte-identical bodies; the container side 0x%s directly follows %s 0x%s (agree_pdb); "
               "this twin has no positive witness: not after the tree ctor, retail neighbours %s and %s; it is the remaining body, the PDB name sets, census and Ego_r layouts showing no other container over the tree; "
               "none of the three PDB name sets holds a ??1?$_Rb_tree@ name, $MAP no name)")%(a.upper(),c.upper(),c.upper(),ck,ct.upper(),lo,hi)
        note=("R-B1-2, B_RTREEDTOR_%d; basis reworded by B_RTREEBASIS_1 under A batch-3 ruling (2): placed by elimination, kept landed (EXTRA_RULES "
              "\"Tree-dtor twin placed by the tree's own member run\" would hold a new pair of this kind). was:%s")%(k,sym)
    else:
        k,ct=WIT[a]
        basis=D[a][2]
        note=D[a][3].replace('PDB name sets (no STL instance names)','PDB name sets (none holds a ??1?$_Rb_tree@ name; FableWin holds the container\'s destructor spelling)')
        assert note!=D[a][3],a
        note+=' (wording fixed by B_RTREEBASIS_1) was:%s'%sym
    des.append('\t'.join(['replace',a,sym,basis,note]))
open(K+'/KIT.tsv','w').write('\n'.join(kit)+'\n')
open(K+'/DESCRIPTIVE.tsv','w').write('\n'.join(des)+'\n')
open(K+'/HAND_ADD.tsv','w').write('\n'.join(hand)+'\n')
print(len(kit)-1)
