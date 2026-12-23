from src import *
_p=ME+'hdr.pkl'
def scan():
    """{plain class name: [(file, body text, base clause, namespace guess)]} over the shared headers"""
    H=C.defaultdict(list)
    for d,_,fs in os.walk(INC):
        for f in fs:
            if not f.endswith(('.h','.inl')) : continue
            p=d+'/'+f; t=clean(p)
            for m in re.finditer(r'\b(class|struct)\s+(?:__declspec\([^)]*\)\s*)?((?:\w+::)*\w+)\b(?!\s*<)([^;{}()=]*)\{',t):
                i=m.end();k=1
                while i<len(t) and k: k+=(t[i]=='{')-(t[i]=='}');i+=1
                H[m.group(2).split('::')[-1]].append((os.path.relpath(p,INC),t[m.end():i-1],m.group(3).strip()))
    return dict(H)
if os.path.exists(_p): H=pickle.load(open(_p,'rb'))
else: H=scan(); pickle.dump(H,open(_p,'wb'))
