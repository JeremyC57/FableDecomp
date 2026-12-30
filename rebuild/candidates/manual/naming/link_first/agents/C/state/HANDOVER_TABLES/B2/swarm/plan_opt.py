from plan_sim import *
J=[(('C_NENGINE_1','C_NENGINE_2','C_NENGINE_3'),15),(('C_NHARD_6','C_NHARD_10'),0),(('C_NHARD_7','C_NHARD_12'),0),(('C_NHARD_1','C_NHARD_18'),0),(('C_NHARD_3','C_NHARD_19'),0)]
W=[x.strip().split(': ')[1].replace(' ','').split(',') for x in open('WAVES_C.md') if x[:2] in('1:','2:','3:','4:','5:','6:','7:')]
wc=[y.split('+')[0] for w in W for y in w]
KJ,AL=join(K,J)
if __name__=='__main__':
    miss=set(k for k in KJ if KJ[k]['lane']>2)-set(wc);print('not in C waves',miss,set(wc)-set(KJ))
    wo=['C_NMIX_1'] and wc
    ev=lambda K,o,al={},**kw:run(K,o,alias=al,**kw)
    for tr in(1,2):
        for nm,KK,o,al in(('order file',K,seqo(K),{}),('order file + joins',KJ,[k for k in seqo(KJ)],AL),('C waves',KJ,wo,AL)):
            r=ev(KK,o,al,trials=tr);print(tr,nm,'end %.1f M1 %.1f mean %.1f'%(r['end'],r['end1'],r['mean']))
    # local search from the C waves
    rnd=random.Random(1);best={}
    for tr in(1,2):
        b=list(wo);f=lambda o:(lambda r:r['end']+.3*r['mean']+.1*r['end1'])(ev(KJ,o,AL,trials=tr));v=f(b)
        for i in range(700):
            o=list(b);x=o.pop(rnd.randrange(len(o)));o.insert(rnd.randrange(len(o)+1),x);w=f(o)
            if w<v:v,b=w,o
        r=ev(KJ,b,AL,trials=tr);print(tr,'searched end %.1f M1 %.1f mean %.1f'%(r['end'],r['end1'],r['mean']));print(b);best[tr]=b
    json.dump(best,open('plan_best.json','w'))
