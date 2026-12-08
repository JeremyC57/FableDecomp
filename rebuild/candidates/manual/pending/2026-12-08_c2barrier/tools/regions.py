import json,sys,os
W=os.environ['W']
d=json.load(open(sys.argv[1]))
ev=d['functions'][0]['events']
want=[int(x) for x in sys.argv[2].split(',')]
# block ordinals from first pass
order={}; lines={}; depth={}
passes=[]; cur=None; npass=-1
i=0
events_before=[]
for e in ev:
    k=e['e']
    if k=='blk':
        b=e['blk']
        if b not in order:
            order[b]=len(order)+1; lines[b]=e['lines']; depth[b]=e['depth']
        if order[b]==1 and (cur is None or len(cur['blocks'])>0):
            cur={'blocks':{}, 'pre':list(events_before)}; passes.append(cur); events_before=[]
        curb=b
    elif k=='blkend':
        refs={x[0]:x for x in e['refl']}; live={x[0]:x for x in e['live']}
        cur['blocks'][order[e['blk']]]=(refs,live,e['wK'])
    elif k in('split','piece','choose','chosen'):
        events_before.append(e)
def fmt(bs):
    # compress ranges
    out=[];s=None;p=None
    for b in sorted(bs):
        if s is None: s=p=b
        elif b==p+1: p=b
        else: out.append((s,p)); s=p=b
    if s is not None: out.append((s,p))
    return ' '.join(f"{a}" if a==b else f"{a}-{b}" for a,b in out)
print('passes',len(passes),'blocks',len(order))
for pi,p in enumerate(passes):
    sp=[e['ids'] for e in p['pre'] if e['e']=='split']
    print(f"== pass {pi} after splits {sp[-3:]}")
    for w in want:
        R=[b for b,(refs,live,wk) in p['blocks'].items() if w in refs]
        L=[b for b,(refs,live,wk) in p['blocks'].items() if w in live]
        Lr=[b for b in L if p['blocks'][b][1][w][2]]   # live with cost (referenced flag)
        if R or L: print(f"  #{w}: refnotlive[{fmt(R)}] live[{fmt(L)}] live&ref[{fmt(Lr)}]")
if len(sys.argv)>3:
    for b,o in sorted(order.items(), key=lambda x:x[1]):
        ls=lines[b]; print(o, depth[b], (min(ls)+187, max(ls)+187) if ls else '-')
