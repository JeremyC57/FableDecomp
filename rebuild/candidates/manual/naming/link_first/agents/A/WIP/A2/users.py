"""users.py OBJDIR NAMEPART ROW... : who refers to a name in the row's object, and who refers to that user (one level up)"""
import sys,os
W=os.environ['W'];sys.path[:0]=[W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'];os.chdir(W)
import decl_check as DC
for a in sys.argv[3:]:
    s,y=DC.read(sys.argv[1]+'/'+a+'.obj')
    def users(n):
        r=set()
        for i,sc in enumerate(s):
            if sc['name'].startswith('.debug'): continue
            for o,x,t in sc['rel']:
                if y[x]['name']==n:
                    c=[z for z in y.values() if z['sec']==i+1 and z['value']<=o and z['cls'] in(2,3) and z['name']!=sc['name'] and not z['name'].startswith('$')]
                    r.add((max(c,key=lambda q:q['value'])['name'] if c else sc['name'])+'+%x'%o)
        return r
    for n in {z['name'] for z in y.values() if sys.argv[2] in z['name'] and z['sec']>0}:
        print(a,n[:110])
        for u in users(n):
            print('    <-',u[:130]); 
            for v in list(users(u.rsplit('+',1)[0]))[:4]: print('         <-',v[:130])
