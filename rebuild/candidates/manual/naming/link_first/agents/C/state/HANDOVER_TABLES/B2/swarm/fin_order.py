from plan_mine import *
wvC={}
for i,w in enumerate(W):
    for y in w: wvC[y.split('+')[0]]=i+1
hard=[(AL.get(a,a),k) for k in KJ if KJ[k]['lane']>2 for a in KJ[k]['need'] if AL.get(a,a) in KJ and KJ[AL.get(a,a)]['lane']>2]
soft=[('C_'+a,'C_'+b) for a,b in(('WCURE_16','WCURE_3'),('WCURE_16','NHARD_1'),('NSOUND_2','NTEXT_5'),('NSOUND_2','NMIX_21'),('NHEAD_1','WCURE_4'),('NTEXT_2','WSCRIPT_3'),('NCURE_21','WSCRIPT_3'),('NMIX_24','NCURE_7'),('NMIX_1','NMIX_17'),('GETSUBDEF_3','NHARD_17'))]
so=seqo(KJ)
for nm,o in(('order file',so),('C waves',wc),('plan',mine)):
    p={k:i for i,k in enumerate(o)}
    for t,L in(('hard',hard),('soft',soft)):
        print(nm,t,[(a,b) for a,b in L if a in p and b in p and p[a]>p[b]])
print('same wave hard, C:',[(a,b) for a,b in hard if wvC.get(a)==wvC.get(b)])
