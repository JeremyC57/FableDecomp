"""incusers.py OUT HEADER...: landed rows whose source or test reaches one of the headers through #include lines, conditions ignored (so a superset); by file name, thin rows followed too"""
import os,re,sys,collections
R='/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/rebuild/'; rev=collections.defaultdict(set)
for d in ('src','include','tests'):
    for p,_,fs in os.walk(R+d):
        for f in fs:
            if f.endswith(('.cpp','.h','.inl','.hpp','.c','.inc')):
                for i in re.findall(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^">]+)',open(p+'/'+f,encoding='latin-1').read(),re.M): rev[i.replace('\\','/').split('/')[-1].lower()].add(f.lower())
seen=set(h.lower() for h in sys.argv[2:]); st=list(seen)
while st:
    for f in rev[st.pop()]:
        if f not in seen: seen.add(f); st.append(f)
rows=sorted({m.group(1) for f in seen for m in [re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$',f)] if m}); other=[f for f in seen if f.endswith('.cpp') and not re.search(r'_[0-9a-f]{8}(_test)?\.cpp$',f)]
open(sys.argv[1],'w').write('\n'.join(rows)+'\n'); print(len(rows),'rows',sum(f.endswith('.h') for f in seen),'headers; .cpp without address:',other[:5])
