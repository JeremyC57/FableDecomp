import json,sys,os
W=os.environ['W']
d=json.load(open(sys.argv[1]))
ev=d['functions'][0]['events']
REG={1:'a',2:'c',3:'d',4:'b',6:'p',7:'s',8:'i'}
order={}; lines={}; depth={}
passes=[]; cur=None
reg={}   # id -> reg at time
state=[]
for e in ev:
    k=e['e']
    if k=='blk':
        b=e['blk']
        if b not in order:
            order[b]=len(order)+1; lines[b]=e['lines']; depth[b]=e['depth']
        if order[b]==1:
            cur={'blocks':{}, 'reg':None, 'splits':[]}; passes.append(cur)
    elif k=='blkend':
        refs={x[0]:x for x in e['refl']}; live={x[0]:x for x in e['live']}
        cur['blocks'][order[e['blk']]]=(refs,live,e['wK'])
    elif k=='chosen':
        reg[e['id']]=REG.get(e['reg'],'?'); 
    elif k=='split':
        if cur is not None: cur['splits'].append((e['ids'], dict(reg)))
pi=int(sys.argv[2])   # pass index whose block data to use (before the split)
p=passes[pi]
ids,regs=p['splits'][-1]
print('split',ids,'using pass',pi)
lo,hi=[int(x) for x in sys.argv[3].split('-')]
for b in range(lo,hi+1):
    if b not in p['blocks']: continue
    refs,live,wk=p['blocks'][b]
    occ={}
    for i in list(refs)+list(live):
        if i in regs and regs[i] in 'sibp': occ.setdefault(regs[i],[]).append(i)
    inv={v:k for k,v in order.items()}
    ls=lines[inv[b]]
    print(b,'d%d'%depth[inv[b]], 'K%-3d'%wk, 'L%s'%((min(ls)+187,max(ls)+187) if ls else '-',), ' '.join(f"{r}:{occ[r]}" for r in 'sibp' if r in occ), '| this', 'R' if 87 in refs or (87 in live and live[87][2]) else ('L' if 87 in live else '-'))
