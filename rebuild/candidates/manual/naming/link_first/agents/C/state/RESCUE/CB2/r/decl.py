import sys,os; sys.path.insert(0,os.environ['R2S']+'/tools')
import virt; V=virt.V()
for c in sys.argv[1:]:
    print('==',c)
    for m in V.decl(c): print('  ',m[0]['access'],'virtual',m[0]['text'],'|',str(m[1:])[:110])
