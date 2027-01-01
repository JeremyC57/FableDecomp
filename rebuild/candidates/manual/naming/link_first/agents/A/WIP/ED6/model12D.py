"""model12D.py : the reasons in MODEL_TESTS.tsv of C_ONE_12D that redo.sh does not know"""
import os
S=os.environ['S']; E=set(open('/tmp/ed6_15').read().split()) if os.path.exists('/tmp/ed6_15') else set(); E|=set(open(S+'/lanes/ED2/n1/w/12E/rows').read().split()); E|={'004b0aa0','004b0c80','004b0fc0','00a37060','00cb7aa0','00cd4ff0','00cd5090','00893570','00893690','00893730','008937d0','009f83d0','00a09f20','00d6cdc0','00e245e0'}
p=S+'/lanes/ED2/kit_C_ONE_12D/extra/MODEL_TESTS.tsv'; L=open(p).read().split('\n'); n=0
for i,l in enumerate(L):
    q=l.split('\t')
    if q[0] in('0056e866','008fadb0'): q[1:]=['STAGED','names only, in the row and in its test; the test holds its own copy of the function']
    elif q[0]=='00cbbeb0': q[2]='names only: every code section has the bytes of HEAD, in another order in the object; the test holds its own copy of the function'
    elif q[0] in E: q[1:]=['HEAD','own function as at HEAD; only its copy of CBasicString::operator== or Compare changes; the test holds its own copy of the function']
    else: continue
    L[i]='\t'.join(q); n+=1
open(p,'w').write('\n'.join(L)); print('reasons set',n,'rows',sum(l[:1]=='0' for l in L))
