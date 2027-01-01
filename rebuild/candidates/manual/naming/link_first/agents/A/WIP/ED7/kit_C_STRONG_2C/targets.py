"""targets.py OBJ : every address field of the unit's functions: the name in our object against the address in Fable.exe. Names come from the unit itself (order.py's table), rebuild/oracles/reloc_bindings.tsv, or text/constant contents"""
import sys,os; P=sys.argv[1]; sys.argv=['order.py']; exec(open(os.environ['L']+'/kit_C_STRONG_2C/trial/order.py').read().split('for p in A:')[0])
W=os.environ['W']+'/'; B={}
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and re.fullmatch('[0-9a-f]{8}',p[1]): B.setdefault(p[0],set()).add(int(p[1],16))
Y,sec=parse(P); loc={x:(s,v) for x,v,s,c,i in Y if s>0}; own_={}
for x in loc:
    va=next((a for q,k,a in AD if k in x and q in x),0)
    if va and sec[loc[x][0]][0].startswith('.text') and not x.startswith(('.','__','$')): own_[x]=va
unk={}; bad=n=0
for x,va in own_.items():
    s,v=loc[x]; b=sec[s][1]
    for o,t,nm in sec[s][2]:
        n+=1; r=struct.unpack('<I',rd(va+o,4))[0]; add=struct.unpack_from('<I',b,o)[0]; tg=(va+o+4+r)&0xffffffff if t==20 else (r-add)&0xffffffff
        if nm in own_: good=own_[nm]==tg
        elif nm in B: good=tg in B[nm]
        elif nm.startswith('??_C@'): z=sec[loc[nm][0]][1]; good=rd(tg,len(z))==z
        elif nm.startswith('$L') and nm in loc and loc[nm][0]==s: good=tg==va+loc[nm][1]
        else: unk.setdefault((nm,tg),[]).append(x[:40]); continue
        if not good: bad+=1; print('WRONG',x[:60],hex(o),nm[:70],hex(tg))
print('functions',len(own_),'address fields',n,'wrong',bad,'unknown names:'); [print('  %-90s %08x  %d'%(a[:90],t,len(v))) for (a,t),v in sorted(unk.items())]
