import json,sys
ev=json.load(open(sys.argv[1]))
which=int(sys.argv[2]) if len(sys.argv)>2 else None
def fmt(bs):
    out=[];s=None;p=None
    for b in sorted(bs):
        if s is None: s=p=b
        elif b==p+1: p=b
        else: out.append((s,p)); s=p=b
    if s is not None: out.append((s,p))
    return ' '.join(f"{a}" if a==b else f"{a}-{b}" for a,b in out)
n=-1; last_chosen=None; i=0
while i<len(ev):
    e=ev[i]
    if e[0]=='chosen': last_chosen=(e[1],e[2])
    if e[0]=='split':
        n+=1
        pcs=[]; dfs=[]; j=i+1
        while j<len(ev) and ev[j][0] in('df_in','df_out','piece','blk'):
            if ev[j][0]=='piece': pcs.append((ev[j][1],ev[j][2]))
            elif ev[j][0] in ('df_in','df_out'): dfs.append(ev[j])
            j+=1
        print(f"== split {n} after chosen {last_chosen}: pieces(new,parent) {pcs}")
        if which is None or which==n:
            for d in dfs:
                if d[0]=='df_in':
                    rows=d[3]; print('  df_in flag',d[2],'nblocks',len(rows))
                    for name,col in (('GEN2+2c',3),('GEN+30',4),('KILL+34',5),('+24',1),('+28',2)):
                        for bit in range(32):
                            bs=[r[0] for r in rows if r[col]>>bit&1]
                            if bs: print(f"    {name} bit{bit}: {fmt(bs)}")
                else:
                    rows=d[1]
                    for name,col in (('IN',1),('OUT',2)):
                        for bit in range(32):
                            bs=[r[0] for r in rows if r[col]>>bit&1]
                            if bs: print(f"    out {name} bit{bit}: {fmt(bs)}")
        i=j; continue
    i+=1
