import json,sys
pend=[]
for e in json.load(open(sys.argv[1])):
    if e[0]=='d': pend.append(e[1])
    elif e[0]=='err': print('ERR',e[1][-200:])
    elif e[0]=='pipe':
        if e[1] and sys.argv[2] in e[1]:
            print(e[1],len(pend))
            for i,d in enumerate(pend): f=((d['fhi']<<32)|d['flo'])/1e8; print('%3d r=%s sz=%s g=%s pen=%s c1=%s f=%.4f sc=%s %s'%(i,d.get('r'),d.get('sz'),d.get('g'),d.get('pen'),d.get('c1'),f,d.get('sc'),d['n'][:75]))
        pend=[]
