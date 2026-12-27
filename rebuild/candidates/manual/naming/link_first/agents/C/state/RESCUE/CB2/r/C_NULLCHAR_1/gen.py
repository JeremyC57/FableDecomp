# gen.py : b/ROW.cpp + linker lines (@T name symbol = the function under test, @S symbol name = a stand-in, @K = taken from the C library; every other outside symbol of e/ROW.obj -> Unexpected) -> et/ROW.cpp
import re,subprocess,os
N='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_NULLCHAR_1/'
for f in sorted(os.listdir(N+'b')):
    a=f[:-4]; t=open(N+'b/'+f).read()
    if '//@T' not in t: open(N+'et/'+f,'w').write(t); print(a,'as it is'); continue
    o=subprocess.run(['python3','/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_PGUI_1/unres.py',N+'e/%s.obj'%a],capture_output=True,text=True,check=True).stdout.split('held:')[0].split('\n')[1:]
    O=[x.strip() for x in o if x.startswith('   ')]
    st=re.findall(r'(?m)^//@S (\S+) (\S+)$',t); assert all(s in O for s,_ in st),[s for s,_ in st if s not in O]
    keep=set((re.search(r'(?m)^//@K (.*)$',t) or [0,''])[1].split())|{'__fltused'}
    L=[(n,s) for n,s in re.findall(r'(?m)^//@T (\S+) (\S+)$',t)]+st+[(s,'_Unexpected') for s in O if s not in keep and s not in dict(st)]
    t=re.sub(r'(?m)^//@[TSK] .*\n','',t); i=re.search(r'(?m)^(?!//)',t).start()
    head='#include <cstdio>\n#include <cstdlib>\n#include <cstring>\n\n'+''.join('#pragma comment(linker, "/alternatename:%s=%s")\n'%x for x in L)+'\nextern "C" void Unexpected() { std::printf("FAIL unexpected call\\n"); std::exit(2); }\n'
    open(N+'et/%s.cpp'%a,'w').write(t[:i]+head+t[i:]); print(a,'outside',len(O),'stand-ins',len(st),'traps',sum(n=='_Unexpected' for _,n in L))
