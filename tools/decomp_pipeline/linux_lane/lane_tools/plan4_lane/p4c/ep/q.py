import json,re,sys,glob
d=json.load(open(sys.argv[1]))
def st(a): r=d.get(a,{}); return f"{a}:{r.get('status')}:[{r.get('spellings')}]"
for a in sys.argv[2:]:
    r=d[a]; src='rebuild/src/compiled/'+r['source']; t=open(src,errors='replace').read()
    m=re.search(r'Retail bytes:(.*)',t); rb=m.group(1) if m else ''
    hx=[h[2:].zfill(8) for h in re.findall(r'0x([0-9a-f]+)',rb) and re.findall(r'0x[0-9a-f]+',rb)]
    hx=[h for h in hx if h not in('004012bc',) and int(h,16)>0x1200000]
    print(st(a)); [print('   ',st(h)) for h in hx]
