"""namechk.py KDIR.. : homes that have one name at HEAD (status agree_*) and would get a second one through a HAND line (the home's own self is not changed to it). Base: the newest base.json of a build."""
import json,sys,glob,os
P='LANEROOT/p9_b6/'; B=max(glob.glob(P+'k*/out/_work/base.json'),key=os.path.getmtime); b=json.load(open(B)); print('base',B)
for k in sys.argv[1:]:
    H=[l.split('\t') for l in open(P+k+'/HAND.tsv').read().split('\n')[1:] if l]; own={q[0]:q[2] for q in H if q[0]==q[3]}; n=0
    for q in H:
        r=b.get(q[3]) or {}
        if r.get('status','').startswith('agree') and q[2] not in r.get('names',[]) and own.get(q[3])!=q[2]: n+=1; print('SECOND NAME',k,q[3],r['status'],'|',q[2][:120],'| has',[x[:110] for x in r['names']],'| by',q[0])
        # a home renamed while other callers keep the old name
        if q[0]==q[3] and q[1]!=q[2] and r.get('status','').startswith('agree'):
            k_=[s for s in r['spellings'].split(' || ')]
            print('RENAMED AGREE',k,q[3],r['status'],'|',q[2][:90],'|',[s[-160:] for s in k_])
    print(k,len(H),'lines',n,'second names')
