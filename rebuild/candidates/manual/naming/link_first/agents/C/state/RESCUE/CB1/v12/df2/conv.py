"""conv.py ROW...: takes the row's own string / file classes out and includes fable_string.h and engine/CDiskFileWin32.h; hand edits follow in src/ (a row that stands in done.txt is not written again)"""
import sys,re,glob,os
L=os.environ['L']; F=L+'/v12/df2/'; H=sorted(glob.glob(L+'/v12/kt/head_*'))[0]
done=set(open(F+'done.txt').read().split()) if os.path.exists(F+'done.txt') else set()
def block(t,pat):
    m=re.search(pat,t,re.M)
    if not m: return None
    i=m.end(); d=1
    while d: d+={'{':1,'}':-1}.get(t[i],0); i+=1
    j=t.index('\n',i)+1; return m.start(),j
for a in sys.argv[1:]:
    if a in done: print(a,'done, kept'); continue
    t=open(glob.glob(H+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],newline='').read().replace('\r\n','\n'); first=None; gone=[]
    c=re.sub(r'(?m)//.*$',lambda m:' '*len(m[0]),t)
    for n in ('CWideString','CCharString','CBaseClassNonCopyable','CAFile','CDiskFileWin32'):
        c=re.sub(r'(?m)//.*$',lambda m:' '*len(m[0]),t); b=block(c,r'^(?:class|struct) %s\b[^;{(]*\{'%n)
        if b: t=t[:b[0]]+'\x01\n'+t[b[1]:]; gone.append(n)
    c=re.sub(r'(?m)//.*$',lambda m:' '*len(m[0]),t); m=re.search(r'(?m)^enum FileAccessType \{[^\n]*\n',c)
    if m: t=t[:m.start()]+'\x01\n'+t[m.end():]
    t=t.replace('FILE_ACCESS_WRITE','FILE_ACCESS_CREATE')
    t=re.sub(r'(?m)^class (?:CAFile|CWideString|CCharString|CDiskFileWin32);[^\n]*\n','',t)
    first=t.index('\x01\n'); t=t[:first+1].replace('\x01','\x02')+t[first+1:].replace('\x01\n','')
    sw=[x for x in('FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CWIDESTRING','FABLE_RETAIL_CDISKFILEWIN32') if '#define '+x+'\n' not in t]
    if re.search(r'\.Opened\b',t): sw.append('FABLE_RETAIL_CDISKFILEWIN32_ISOPEN_INLINE')
    if re.search(r'CDiskFileWin32 \w+;',t) or 'CDiskFileWin32()' in '': sw.append('FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR')
    t=re.sub(r'\b(\w*[fF]ile|from|to|From|To)\.Opened\b',r'\1.IsOpen()',t); t=re.sub(r'\b(\w*[fF]ile|from|to)\.Length\b',r'\1.GetLength()',t)
    inc='// Table (kit C_DISKFILE_2): CDiskFileWin32 comes from engine/CDiskFileWin32.h and the strings from fable_string.h; the class table 0x0122D06C is whole.\n'+''.join('#define %s\n'%x for x in sw)+('' if '#include "fable_string.h"' in t[:first] else '#include "fable_string.h"\n')+'#include "engine/CDiskFileWin32.h"\n'
    # never inside a class: put it at the first removed place
    t=re.sub(r'\n{3,}','\n\n',t.replace('\x02\n',inc)); open(F+'src/%s.cpp'%a,'w').write(t); print(a,gone,sw)
