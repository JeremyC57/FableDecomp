"""seq.py OBJ.. : where each function stands inside the object: section, offset, in the order the linker lays them out, against the order in Fable.exe"""
import sys; AA=sys.argv[1:]; sys.argv=['order.py']; exec(open('order.py').read().split('for p in A:')[0]); A=AA
for p in A:
    Y,sec=parse(p); L=[]
    for x,v,s,c,i in Y:
        if s>0 and sec[s][0].startswith('.text') and c in(2,3) and not x.startswith(('.','$')):
            va=next((a for q,k,a in AD if k in x and q in x),0); L.append((s,v,va,sec[s][3],x))
    L.sort(); print('##',p); last=0
    for s,v,va,sel,x in L: print('  sec %3d +%04x sel %-4s %08x %-4s %s'%(s,v,sel,va,'' if not va else 'up' if va>last else 'DOWN',x[:70])); last=va or last
