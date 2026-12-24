"""guardcheck.py: in every header with a class-table switch, the declarations that the switch hides must be repeated by the switch's own block with the same parameters and const"""
import re,sys,glob
def norm(d):
    d=re.sub(r'//.*','',d); d=re.sub(r'\{.*','',d,flags=re.S); m=re.search(r'([~\w]+)\s*\((.*)\)\s*(const)?',d,re.S)
    if not m: return None
    ps=[]
    dep=0;cur=''
    for ch in m.group(2):
        if ch in'<(': dep+=1
        if ch in'>)': dep-=1
        if ch==',' and dep==0: ps.append(cur);cur=''
        else: cur+=ch
    if cur.strip(): ps.append(cur)
    def p(x):
        x=re.sub(r'\b(class|struct|enum|union)\b','',x); x=re.sub(r'=.*','',x).strip()
        x=re.sub(r'(?<=[&*\s>])\w+\s*$','',x) if re.search(r'[&*>]\s*\w+$|\w\s+\w+$',x) and not re.fullmatch(r'(const\s+)?(unsigned\s+)?(long|int|char|short|unsigned|float|bool|double)(\s+(long|int|char|short))?',x) else x
        return re.sub(r'\s+','',x)
    return m.group(1),tuple(p(x) for x in ps if x.strip()!='void'),bool(m.group(3))
bad=0
for f in sorted(glob.glob('rebuild/include/engine/**/*.h',recursive=True)):
    t=open(f,encoding='utf-8',errors='replace').read()
    if 'FABLE_RETAIL_VT_' not in t: continue
    L=t.split('\n'); st=[]; own={};hid=[]
    for i,l in enumerate(L):
        s=l.strip(); m=re.match(r'#\s*(ifdef|ifndef|if|else|elif|endif)\b\s*(.*)',s)
        if m:
            k,c=m.groups()
            if k in('if','ifdef','ifndef'): st.append([k,c.split('//')[0].strip()])
            elif k in('else','elif'): st[-1]=[{'ifdef':'ifndef','ifndef':'ifdef'}.get(st[-1][0],'if'),st[-1][1]]
            else: st.pop()
            continue
        if '(' not in s or s.startswith('//'): continue
        for k,c in st:
            if c.startswith('FABLE_RETAIL_VT_'):
                n=norm(s)
                if not n: continue
                if k=='ifdef': own.setdefault(n[0],[]).append(n)
                elif k=='ifndef': hid.append((i+1,n,s))
    for i,n,s in hid:
        if n not in own.get(n[0],[]): bad+=1; print('%s:%d hides %s | block has %s'%(f.split('engine/')[1],i,s[:130],[x[1:] for x in own.get(n[0],[])][:3]))
print('mismatches',bad)
