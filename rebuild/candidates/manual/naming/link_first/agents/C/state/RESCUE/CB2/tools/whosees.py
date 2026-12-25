"""whosees.py KIT : rows (sources) that reach each header of r/KIT/inc/engine, directly or through other headers or included sources, at the HEAD of wt_cb2_g -> r/KIT/sees.tsv (header, n direct, n all)"""
import sys,os,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; R=S+'/lanes/CB2/r/'+sys.argv[1]; G=S+'/wt_cb2_g'
o=subprocess.run(['git','-C',G,'grep','-ohE',r'x','HEAD','--','none'],capture_output=True)
o=subprocess.run(['git','-C',G,'grep','-oE',r'# *include *["<][^">]+','HEAD','--','rebuild/include','rebuild/src/compiled'],capture_output=True,text=True,errors='replace').stdout
U={}
for l in o.split('\n'):
    m=re.match(r'HEAD:([^:]+):# *include *["<](.+)',l)
    if m:
        f,x=m[1],m[2]
        for t in {os.path.normpath('rebuild/include/'+x),os.path.normpath(os.path.dirname(f)+'/'+x)}: U.setdefault(t,set()).add(f)
with open(R+'/sees.tsv','w') as w:
    for h in sorted(os.listdir(R+'/inc/engine')):
        t='rebuild/include/engine/'+h; seen=set(); todo=[t]
        while todo:
            for u in U.get(todo.pop(),()):
                if u not in seen: seen.add(u); todo.append(u)
        d=[f for f in U.get(t,()) if '/src/' in f]; a=[f for f in seen if '/src/' in f]
        w.write(f'{h}\t{len(d)}\t{len(a)}\n'); print(h,len(d),len(a))
