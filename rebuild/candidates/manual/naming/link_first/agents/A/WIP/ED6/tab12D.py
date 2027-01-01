"""tab12D.py : table lines of C_ONE_12D that the builder does not write (repeatable): delete ?Compare_00411570@@ (made-up, no landed object has it), respell the line of 0085a9c0 whose hash is empty; the descriptive line of 013893ac takes the spelling that the kit binds"""
import os,re
S=os.environ['S']; KD=S+'/codex_review/kits/C_ONE_12D/'; W=S+'/wt_ed2/rebuild/oracles/reloc_bindings.tsv'
L=[l.rstrip('\n').split('\t') for l in open(W,encoding='latin1')]; T=open(KD+'TABLE_CHANGES.tsv',encoding='latin1').read(); assert T.endswith('\n'); new=''
a=[q for q in L if q[0].startswith('?Compare_00411570@@')]; assert [q[1:3] for q in a]==[['00411570','00787f29']]
b=[q for q in L if q[1:3]==['0085a9c0','0085a9c0']]; assert len(b)==1 and '?A0x@' in b[0][0]
n=b[0][0].replace('?A0x@','?A0x0932ba3a@')
for q in (['delete',*a[0][:3],'C_ONE_12D: made-up name; the row calls ?Compare@?$CBasicString@D@@KIJPBD0@Z now, which 0x004A93C0 binds; no landed object has the old name'],
          ['delete',*b[0][:3],'C_ONE_12D: the hash of this line was empty; the spelling with the hash that the row writes follows'],['add',n,*b[0][1:3],'C_ONE_12D: the same name with the hash that the object of 0085a9c0 writes']):
    if '\t'.join(q[:3])+'\t' not in T: new+='\t'.join(q)+'\n'
open(KD+'TABLE_CHANGES.tsv','w',encoding='latin1').write(T+new)
u=re.search(r'^add\t(\?UnitSet@\?A0x\w{8}@@3QBVC3DVector@@B)\t013893ac',T,re.M)[1]
for p in (KD+'DESCRIPTIVE.tsv',S+'/lanes/ED2/kit_C_ONE_12D/extra/DESCRIPTIVE.tsv'):
    t=open(p,encoding='latin1').read(); t=re.sub(r'(?m)^(add\t013893ac\t)\S+',lambda m:m[1]+u,t); open(p,'w',encoding='latin1').write(t); print([l[:70] for l in t.split('\n') if '013893ac' in l])
print(new.count('\n'),'table lines added')

# the census step greps the text of every landed source; the builder writes such answers itself for the names it deletes
r=KD+'RESIDUAL_OK.tsv'; R=open(r,encoding='latin1').read(); s='?Compare_00411570@@YIJPBD0@Z'
if s+'\t' not in R: open(r,'w',encoding='latin1').write(R.rstrip('\n')+'\n'+s+'\tthe text census greps `Compare_00411570`, which 40 other landed rows have in comments or (0x0051F070, 0x0051FBA0) in an unused operator== ; the object census (full object set of 4390cc42b0) shows that none of them binds this spelling\n'); print('residual answer written')
