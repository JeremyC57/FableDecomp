import subprocess,sys
p='respell_batch.py'; t=open(p,newline='').read(); M=[
("if x and q != o and n(x)","if x and n(x)"),("n(x) == n(y) != n(p)","n(x) == n(y)"),(" and unit_of(q, ent) == unit_of(o, ent) != ''), None)","), None)"),
("    if not u or x not in hs or u[1] not in ns: return mp\n","    if not u or u[1] not in ns: return mp\n"),("    if not u or x not in hs or u[1] not in ns: return mp\n","    if not u or x not in hs: return mp\n"),
("    return [(a, b, l) for a, b, l in mp if (a, b) != (x, u[1])] + ","    return list(mp) + "),("    return [(a, b, l) for a, b, l in mp if (a, b) != (x, u[1])] + ","    return "),
("dict(owner=o, target='', X=x, P=u[1], self='y', unit=u[0])","dict(owner=o, target=o, X=x, P=u[1], self='y', unit=u[0])"),
("    if bad: sys.exit(STALE + ","    if 0: sys.exit(STALE + "),("        if u: own[o] = u[1]\n",""),("            if old == P_.get(o + '#self'): d[o] = (old, new)\n","            pass\n"),
("        for q in (o, par) if par else ():","        for q in (o,) if par else ():"),("        for q in (o, par) if par else ():","        for q in (par,) if par else ():"),("        for q in (o, par) if par else ():","        for q in (o, par):"),
("            if (p, q) not in got: got","            if 1: got"),("    out = [tuple(x) for x in have]; got","    out = []; got"),(" and l['X'] != '-'}\n    for o in rows:","}\n    for o in rows:"),
("    stop_stale(ok, leaf_, selfs, ent)","    #"),("; stop_stale(rows, pl_[0], pl_[1], ent)",""),("        if o in fun_: mp = unwind_self(","        if 0: xx = unwind_self("),("'Unwind@' + o if o in fun else p","p"),("if ln.get('maponly') or ln.get('unit'): continue","if ln.get('maponly'): continue"),
("        if not m: break\n        s = m.group(1)\n    return s","        if not m: break\n        s = m.group(1); break\n    return s"),("re.sub(r'\\?A0x[0-9a-f]{8}', '?A0x', s or ''); return" if 0 else "    n = lambda s: re.sub(r'\\?A0x[0-9a-f]{8}', '?A0x', s or '')\n    return next","    n = lambda s: s or ''\n    return next"),
]
miss=0
try:
    for a,b in M:
        if t.count(a)!=1: print('COUNT',t.count(a),a[:70]); miss+=1; continue
        open(p,'w',newline='').write(t.replace(a,b)); r=subprocess.run([sys.executable,'test_unwind_self.py'],capture_output=True,text=True)
        if r.returncode==0: miss+=1; print('NOT CAUGHT',a[:80],'->',b[:60])
finally: open(p,'w',newline='').write(t)
print(len(M),'mutants,',miss,'not caught')
