"""objdelta.py CMPDIR ROW..: does <row>.new.obj differ from <row>.head.obj beyond debug sections: symbol list with sizes and relocation targets"""
import sys,os,subprocess
D=sys.argv[1]; L=os.environ['L']
g=lambda p: sorted(subprocess.run(['python3',L+'/tools/objsym.py',p,'.'],capture_output=True,text=True).stdout.splitlines())
for a in sys.argv[2:]:
    h,n=g('%s/%s.head.obj'%(D,a)),g('%s/%s.new.obj'%(D,a)); d=[x for x in n if x not in h]; e=[x for x in h if x not in n]
    print(a,'same' if not d and not e else 'DIFFERS +%d -%d %s'%(len(d),len(e),(d or e)[0][:200]))
