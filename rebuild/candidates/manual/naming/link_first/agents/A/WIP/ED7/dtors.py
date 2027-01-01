"""dtors.py ROW... : on a row that carries RS3's hunk: (1) the local CAnimFilterBase becomes engine/CAnimFilterBase.h with the size switch; a local filter without a base gets it; (2) RS3's declared destructors of filters and modes
(`virtual ~X();  // slot N  0x...`) go, so that the compiler makes them, as in retail; ~CModeBase and ~CAnimFilterBase are not touched here."""
import sys,os,re,glob
os.chdir(os.environ['W'])
INC='#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // its deleting destructor as 0x0041CCE4\n#include "engine/CAnimFilterBase.h"\n'
for a in sys.argv[1:]:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0];raw=open(f,newline='').read();crlf='\r\n' in raw;t=raw.replace('\r\n','\n');n=[]
    m=re.search(r'(?ms)^class CAnimFilterBase\s*\{.*?^\};[^\n]*\n|^class CAnimFilterBase \{[^\n]*\};\n',t)
    if m: t=t[:m.start()]+INC+t[m.end():];n.append('header')
    for c in('CAnimFilterOfGroup','CAnimFilterOf2Groups'):
        k=re.search(r'(?m)^(class|struct) %s\s*\{'%c,t)
        if k:
            t=t[:k.start()]+('' if n and 'header' in n else INC)+t[k.start():].replace('%s %s'%(k.group(1),c),'%s %s : public CAnimFilterBase'%(k.group(1),c),1)
            if 'header' not in n:n.append('header')
            n.append('base of '+c)
    def r(m):
        if m.group(1) in('CModeBase','CAnimFilterBase'): return m.group(0)
        n.append('implicit ~'+m.group(1)); return '    // %s: the implicit destructor, %s\n'%(m.group(2),m.group(3))
    t=re.sub(r'(?m)^    virtual ~(\w+)\(\)(?:;| \{ \}) *// (slot \d+)  (0x[0-9A-F]{8})\n',r,t)
    open(f,'w',newline='').write(t.replace('\n','\r\n') if crlf else t);print(a,', '.join(n))
