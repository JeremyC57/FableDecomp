# forms.py : the local classes derived from CBaseIntelligentPointer (or standing for it) in the rows of cut.tsv: name, body (comments off), rows
import re,collections
I='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_IPFAM/'
C=collections.defaultdict(list); names=collections.Counter()
for l in open(I+'cut.tsv'):
    r=l.split('\t')[1]; t=open(I+'head/%s.cpp'%r,errors='replace').read(); t=re.sub(r'//[^\n]*','',t); t=re.sub(r'/\*.*?\*/','',t,flags=re.S)
    for m in re.finditer(r'(?:template\s*<\s*(?:class|typename)\s+\w+\s*>\s*)?(?:struct|class)\s+(?:__declspec\(\w+\)\s*)?(C(?:Base)?IntelligentP\w*|\w*Pointer\w*)\s*(:[^{;]*)?\{',t):
        i=m.end(); d=1
        while d: d+= {'{':1,'}':-1}.get(t[i],0); i+=1
        b=re.sub(r'\s+',' ',t[m.start():i]); names[m[1]]+=1; C[re.sub(re.escape(m[1]),'X',b)].append((r,m[1]))
print(len(C),'bodies',names.most_common(20))
for b,q in sorted(C.items(),key=lambda x:-len(x[1]))[:45]: print(len(q),q[0],b[:420])
