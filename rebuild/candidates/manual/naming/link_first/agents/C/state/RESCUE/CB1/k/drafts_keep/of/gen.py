# gen.py [ROW..] : b/ROW.cpp + trap lines for the other outside symbols of e/ROW.obj -> et/ROW.cpp
import re,subprocess,sys,os
N='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/of/'
for a in sys.argv[1:] or [f[:-4] for f in sorted(os.listdir(N+'b'))]:
    t=open(N+'b/%s.cpp'%a).read(); o=subprocess.run(['python3','/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/of/unres.py',N+'obj/%s.obj'%a],capture_output=True,text=True,check=True).stdout.split('held:')[0].split('\n')[1:]
    O=[x.strip() for x in o if x.startswith('   ')]; L=[]; done=set()
    for s,n in re.findall(r'(?m)^//@T (\S+) (\S+)$',t): L.append((s,n)); done.add(n)
    st=re.findall(r'(?m)^//@S (\S+) (\S+)$',t); m=re.search(r'(?m)^//@SUBDEF (\S+)$',t)
    if m: st+=[('??0CCharString@@QAE@PBDJ@Z','@StringConstructor@16'),('??1CCharString@@QAE@XZ','@StringDestructor@4'),('?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z','@GetPDefFromGlobalIndex@16')]
    for s,n in st:
        assert s in O,(a,s); L.append((s,n)); done.add(s)
    keep=set((re.search(r'(?m)^//@K (.*)$',t) or [0,''])[1].split())|{'__fltused','_free','_wcscmp','_atexit','_memmove','_abort','_puts','??3@YAXPAX@Z','??2@YAPAXI@Z'}
    tr=[s for s in O if s not in done and s not in keep and s.startswith('?')]   # a name of the C library cannot be given this way
    L+=[(s,'_Unexpected') for s in tr]
    slot0=[s for s in done if s.startswith('??_G')]; L+=[(s,'_Unexpected') for s in slot0 if (s,'_Unexpected') not in L and s not in [x for n,x in L if n.startswith('@')]]
    t=re.sub(r'(?m)^//@(?:[TSK]|SUBDEF) .*\n','',t)
    if m: t=t.replace('//@INCLUDE subdef\n','#define SUB_DEF_NAME "%s"\n'%m[1]+open(N+'subdef.inc').read())
    i=re.search(r'(?m)^(?!//)',t).start()
    head='#include <cstdio>\n#include <cstdlib>\n#include <cstring>\n\n'+''.join('#pragma comment(linker, "/alternatename:%s=%s")\n'%x for x in L)+'\n'
    if '_Unexpected' in head or 'Unexpected' in t: head+='extern "C" void Unexpected() { std::printf("FAIL unexpected call\\n"); std::exit(2); }\n'
    open(N+'et/%s.cpp'%a,'w').write(t[:i]+head+t[i:]); print(a,'outside',len(O),'stubs',len(st),'traps',len(tr),'held in the object, target:',[s for n,s in L if n.startswith('@') and s!='_Unexpected'][:1])
