from slots import *
# class (mangled scope, e.g. 'CModeSitChair@NCreatureMode') -> list of (base, mdisp, pdisp, contained count) from RTTI, by table address
secs=[(lo,pe.b[rp:rp+rs]) for nm,lo,vs,rs,rp in pe.secs if nm in('.rdata','.data')]
tds={}
for lo,b in secs:
    for m in re.finditer(rb"\.\?A[VU]([^\x00]{1,2000}?)@@\x00",b): tds[lo+m.start()-8]=m.group(1).decode('latin-1')
def chain(t):
    """RTTI of the table at t: (class, offset, [(base class, mdisp, depth-first contained)]) or None"""
    col=pe.u32(t-4)
    if t not in rstarts or not col: return None
    td=pe.u32(col+12); chd=pe.u32(col+16); n=pe.u32(chd+8); arr=pe.u32(chd+12); o=[]
    for k in range(n):
        d=pe.u32(arr+4*k); o.append((tds.get(pe.u32(d)),pe.u32(d+8),pe.u32(d+4)))
    return tds.get(td),pe.u32(col+4),o
def direct(c):
    """direct bases from the depth-first list"""
    o=[];i=1;L_=c[2]
    while i<len(L_): o.append(L_[i]);i+=1+L_[i][2]
    return o
