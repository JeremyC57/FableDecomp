import sys,dos,tw
for k in sys.argv[1:]:
    a=int(k,16); i=dos.D['ss'].index(a); v=dos.T[k]
    print('==',k,v[0],v[1][:120],'|',v[2][6:90],'| map',dos.M.get(k)[:2], '| L',sum(len(x.bytes) for x in dos.body(a)))
    print('   raw',[(k2,hex(x),'in %x %s'%(dos.owner(x),dos.nm(dos.owner(x))[:200])) for k2,x in dos.rawx(a)[:4]],'abs',[hex(x) for x in dos.absx(a)[:4]],'vs',dos.D['vslots'].get(a,[])[:2])
    for x in dos.D['ss'][i-1:i+2]:
        if x!=a: print('   nb %x %s'%(x,dos.nm(x)[:200]))
    print('   callees',[ '%x %s'%(c,dos.nm(c)[:160]) for c in tw.callees(a)])
    t=[x for x in tw.twins(a) if x!=a] if sum(len(x.bytes) for x in dos.body(a))>7 else []; same=[x for x in t if tw.callees(x)==tw.callees(a)]
    print('   twins',len(t),'same-callee',['%x %s'%(x,dos.nm(x)[:140]) for x in same[:6]])
