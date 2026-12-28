# norefs.py EXE FOLDER...: sources whose text says that nothing refers to the row; every direct call / jump / stored address of Fable.exe to it
import sys,struct,re,os
from collections import defaultdict
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',d,o+i*40) for i in range(n)]
P=re.compile(r'(nothing (in [\w. ]+ )?(refers|calls|reaches|points)|no (direct )?(callers?|reference)\b|not called|never called|no one calls|nobody calls|unreferenced)',re.I)
want={}
for top in sys.argv[2:]:
    for r,_,fs in os.walk(top):
        for f in fs:
            m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
            if m and '/tests/' not in r+'/':
                t=open(os.path.join(r,f),errors='replace').read()
                L=[x.strip() for x in t.split('\n') if P.search(x) and '//' in x]
                if L: want[int(m.group(1),16)]=(f,L)
ref=defaultdict(list)
t=secs[0]; tva=0x400000+t[2]; txt=d[t[4]:t[4]+t[3]]
for op,k in ((b'\xe8','call'),(b'\xe9','jmp')):
    i=txt.find(op)
    while i>=0 and i+5<=len(txt):
        x=tva+i+5+struct.unpack_from('<i',txt,i+1)[0]
        if x in want: ref[x].append((k,'%08x'%(tva+i)))
        i=txt.find(op,i+1)
for a in want:
    b=struct.pack('<I',a)
    for s in secs:
        q=d[s[4]:s[4]+s[3]]; i=q.find(b)
        while i>=0: ref[a].append(('addr','%08x'%(0x400000+s[2]+i))); i=q.find(b,i+1)
print('rows with such a sentence',len(want))
for a,(f,L) in sorted(want.items()): print('%08x'%a, 'REFS '+str(ref[a][:4]) if ref[a] else 'none', '|', L[0][:190])
