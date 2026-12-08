import json,sys,os
d=json.load(open(sys.argv[1])); ev=d['functions'][0]['events']
upto=int(sys.argv[2])   # id whose 'chosen' ends the window
REG={1:'a',2:'c',3:'d',4:'b',6:'p',7:'s',8:'i'}
order={}; lines={}; depth={}; p0={}; first=True; reg={}; npass=0
for e in ev:
    k=e['e']
    if k=='blk':
        b=e['blk']
        if b in order and order[b]==1: npass+=1
        if b not in order: order[b]=len(order)+1; lines[b]=e['lines']; depth[b]=e['depth']
    elif k=='blkend' and npass==0:
        p0[order[e['blk']]]=({x[0] for x in e['refl']}|{x[0] for x in e['live'] if x[2]}, {x[0] for x in e['live'] if not x[2]}, e['wK'])
    elif k=='chosen':
        if e['id'] not in reg: reg[e['id']]=REG.get(e['reg'],'?')
        if e['id']==upto: break
kill=set()
for part in sys.argv[3].split(','):
    a,_,b=part.partition('-'); kill|=set(range(int(a),int(b or a)+1))
inv={v:k for k,v in order.items()}
for b in sorted(p0):
    if len(sys.argv)>4 and not (int(sys.argv[4])<=b<=int(sys.argv[5])): continue
    refs,live,wk=p0[b]
    occ={}
    for i in refs:
        if i in reg: occ.setdefault(reg[i],[]).append(str(i))
    occl={}
    for i in live:
        if i in reg: occl.setdefault(reg[i],[]).append(str(i))
    ls=lines[inv[b]]
    print(('KILL' if b in kill else '    '), b,'d%d'%depth[inv[b]], 'L%s'%((min(ls)+187,max(ls)+187) if ls else '-',), 'ref:', ' '.join(f"{r}{len(occ[r])}" for r in 'acdsibp' if r in occ), '| through:', ' '.join(f"{r}:{','.join(occl[r])}" for r in 'acdsibp' if r in occl))
