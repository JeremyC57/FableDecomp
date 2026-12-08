import sys,re,os
W=os.environ['W']; P=sys.argv[1]
rows=[l.rstrip('\n').split('\t') for l in open(P)][1:]
for r in rows:
    a,ln,c,fam,sh=r[0],r[1],r[2],r[3],r[4]
    h=r[11] if len(r)>11 else ''
    if len(sys.argv)>2 and not re.search(sys.argv[2],c): continue
    if not h: print(a,c,sh,'NOHDR'); continue
    t=open(f"{W}/rebuild/include/{h}").read()
    first=re.search(r'#ifdef (FABLE_RETAIL_\w+)',t)
    ctor=bool(re.search(r'^\s*'+re.escape(c)+r'\(\);',t,re.M))
    alloc=len(re.findall(r'Alloc\(\)',t))
    upd=bool(re.search(r'virtual void Update\(\)',t))
    cls=bool(re.search(r'class '+re.escape(c)+r'\s*:\s*public',t))
    print(a,c,sh,h.split('/')[-1],'first='+(first.group(1) if first else '-'),'ctor=%d'%ctor,'alloc=%d'%alloc,'upd=%d'%upd,'derived=%d'%cls)
