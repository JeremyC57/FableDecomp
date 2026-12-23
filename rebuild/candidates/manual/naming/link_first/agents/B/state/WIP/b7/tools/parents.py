# parents.py HEADDIR OBJDIR OWNER=member,member ... : strong function definitions of OWNER's HEAD object (HEADDIR) and of the unit object, with the landed row that owns each
import json,os,sys,re,glob
src=open('/opt/fable_lane/p9_b7/tools/objdiff.py').read().split('(a,ua)')[0]; exec(src)
base=json.load(open('/opt/fable_lane/p9_b7/k30x/out/_work/base.json')); NA=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
H={}
for a,r in base.items():
    if r.get('landed')=='y' and r.get('self_leaf'): H.setdefault(NA(r['self_leaf']),[]).append(a)
for u in sys.argv[3:]:
    o,m=(u.split('=')+[''])[:2]; m=[x for x in m.split(',') if x]
    for tag,p in (('HEAD',sys.argv[1]+'/%s.obj'%o),('UNIT',(glob.glob(sys.argv[2]+'/%s__%s_*/%s.obj'%(o,o,o)) or ['-'])[0])):
        if not os.path.exists(p): print(o,tag,'NO OBJECT',p); continue
        F,U=rd(p); print('==',o,tag,len(F),'functions')
        for s,x in sorted(F.items()):
            if x[0] in (0,1): print('   strong',len(x[1]),s[:120],'-> row',[h for h in H.get(NA(s),[])] or '-','(self)' if o in H.get(NA(s),[]) else '(unit)' if set(m)&set(H.get(NA(s),[])) else '')
