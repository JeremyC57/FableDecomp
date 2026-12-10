import json,sys
t=json.load(open(sys.argv[1])); ev=t['events']; k=t['k15']
pi=[i for i,e in enumerate(ev) if e[0]=='pipe']; ti=[i for i in pi if 'UpdateForeground@CEngineLandscapeMap' in (ev[i][1] or '')][0]; prev=max([i for i in pi if i<ti] or [-1])
seg=[x for x in k if prev<x[0]<=ti]
lim=int(sys.argv[2]) if len(sys.argv)>2 else 80
out=[]
for n,x in enumerate(seg[:lim]):
    s5=[s for s in x[2] if s[0]==5]
    out.append('%d:%s/L%s'%(n,hex(s5[0][2])[2:] if s5 else '?',s5[0][3] if s5 else '?'))
print(' '.join(out))
