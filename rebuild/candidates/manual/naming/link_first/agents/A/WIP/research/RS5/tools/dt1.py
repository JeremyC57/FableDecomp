from callcls import *
c=collections.Counter()
for q in F:
    if cat(q)!='helperdtor': continue
    i=int(q[0]); a=q[3]; p=q[5]; m=re.match(r'\?\?1(\w+)@',p); X=m.group(1) if m else None
    for s in SI[i]:
        r=s[3]; t=open(src[r],errors='replace').read(); t=re.sub(r'//[^\n]*','',t)
        ins=s[6]
        mm=re.match(r'\?\?_[GE](\w+)@',ins); IX=mm.group(1) if mm else None
        loc=bool(IX and re.search(r'\b(class|struct)\s+%s\b[^;{]*\{'%IX,t)); hd=os.path.exists(W+'/rebuild/include/engine/%s.h'%IX) if IX else ''
        inc=bool(IX and re.search(r'#include\s+"engine/(\w+_)?%s\.h"'%IX,t))
        c[(IX==X and 'same' or 'other',loc and 'local' or '',inc and 'included' or '',hd and 'hdr' or '')]+=1
        if not loc or IX!=X: print(i,a,r,who(r),'X',X,'| inside',ins[:60],s[8],'local' if loc else '','inc' if inc else '','hdr' if hd else '')
print(c)
