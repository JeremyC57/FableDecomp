#!/usr/bin/env python3
"""vtbetter.py ADDR HEAD.txt NOW.txt [VT_GONE.tsv EMITTERS]: may a landed row's vtgate2 verdict pass although it is not HEAD's? (owner, 2026-12-22)
Only when the result got better and nothing else changed. HEAD.txt / NOW.txt are vtgate2's outputs for HEAD's object and the kit's. Table by table:
  * wrong at HEAD, OK now: cured. OK now and not at HEAD: a table that was compared slot by slot;
  * wrong now: its lines are HEAD's lines of the same table, word for word. A table that is only less wrong stops: cure it or leave it;
  * at HEAD and not emitted now, OK or wrong: leaving is no cure. VT_GONE.tsv of the kit (address, head_table, emitter, emitter_table) names the row that
    emits the table, and EMITTERS/vt_<emitter>.txt (vtgate2 on that row's object, made by the gate) says OK for it, at the address HEAD compared or bound.
Prints one line per changed table and the number of tables compared at HEAD and now; exit 0 pass, 1 stop. `--emitters ADDR VT_GONE.tsv` lists the emitters a row needs."""
import os,re,sys
def mask(s): return re.sub(r'A0x[0-9a-f]{8}','A0x',s)
def read(path):
    """{table: (state, retail address or '', lines)} of one vtgate2 output; anything not understood is an error"""
    T={}; cur=None; L=[l.rstrip('\n') for l in open(path,errors='replace')]
    assert L and re.fullmatch(r'GATE2 (OK|BAD)',L[-1]),path+': no verdict line'
    for l in L[:-1]:
        l=mask(l)
        if l.startswith('VTG_EXTRA'): continue
        if l.startswith('  '):
            assert cur,path+': '+l
            if not re.match(r'\s*[0-9]+ OK ',l): T[cur][2].append(l)
            continue
        l=re.sub(r'^\S+\.obj ','',l); m=re.match(r'(\?\?_7\S+) (?:retail ([0-9a-f]{8}) slots \d+ (OK|BAD) notes \d+$|(retail vftable .*|BAD .*))',l); assert m,path+': '+l
        cur=m[1]; assert cur not in T,path+': two tables '+cur; T[cur]=(m[3] or 'UNREAD',m[2] or '',[l])
    want='OK' if all(t[0]=='OK' for t in T.values()) else 'BAD'
    assert L[-1]=='GATE2 '+want,path+': the verdict line does not follow from the tables'
    return T
def gone(path,a):
    if not path or not os.path.exists(path): return []
    r=[l.rstrip('\n').split('\t') for l in open(path) if l.strip() and not l.startswith(('address\t','#'))]
    assert all(len(q)>=4 for q in r),path+': address, head_table, emitter, emitter_table'
    return [(mask(q[1]),q[2].lower(),mask(q[3])) for q in r if q[0].lower()==a]
if sys.argv[1]=='--emitters':
    print('\n'.join(sorted({e for _,e,_ in gone(sys.argv[3],sys.argv[2].lower())}))); sys.exit(0)
a=sys.argv[1].lower(); H=read(sys.argv[2]); N=read(sys.argv[3]); G=gone(sys.argv[4] if len(sys.argv)>4 else '',a); ED=sys.argv[5] if len(sys.argv)>5 else ''
stop=[]; say=[]; b7={}
f=os.environ.get('VTG_HEAD_BINDINGS')
for l in (open(f,errors='replace') if f else ()):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[0].startswith('??_7'): b7.setdefault(mask(q[0]),set()).add(q[1].lower())
for t,(st,rv,L) in sorted(N.items()):
    h=H.get(t)
    if st=='OK':
        if h is None: say.append(f'NEW_OK {t} {rv}')
        elif h[0]!='OK': say.append(f'CURED {t} {rv}')
    elif h is None: stop.append(f'NEW_WRONG {t}: '+' | '.join(x.strip() for x in L)[:300])
    elif L!=h[2]: stop.append(f'STILL_WRONG {t}, not word for word HEAD\'s: '+' | '.join(x.strip() for x in L if x not in h[2])[:300])
used=set()
for t,(st,rv,L) in sorted(H.items()):
    if t in N: continue
    g=[x for x in G if x[0]==t]
    if len(g)!=1: stop.append(f'GONE {t} ({st} at HEAD) is not emitted any more and '+('no' if not g else 'more than one')+' VT_GONE.tsv line names the row that emits it'); continue
    used.add(g[0]); _,e,et=g[0]
    if e==a: E=N
    else:
        p=os.path.join(ED,f'vt_{e}.txt')
        if not os.path.exists(p): stop.append(f'GONE {t}: no verdict for the emitter {e}'); continue
        E=read(p)
    if E.get(et,('',))[0]!='OK': stop.append(f'GONE {t}: {et} is {E[et][0] if et in E else "not emitted"} in {e}'); continue
    want={rv} if rv else b7.get(t,set())
    if want and want!={E[et][1]}: stop.append(f'GONE {t}: HEAD has it at {",".join(sorted(want))}, {e} emits {E[et][1]}'); continue
    say.append(f'GONE_OK {t} -> {et} {E[et][1]} in {e}'+('' if want else ' (HEAD neither compared nor bound that name: the pairing is the kit\'s word, read it)'))
for x in G:
    if x not in used: stop.append(f'VT_GONE.tsv names {x[0]}, which '+('is still emitted' if x[0] in N else 'HEAD does not emit'))
c=lambda T: sum(1 for t in T.values() if t[0]!='UNREAD')
print('\n'.join(['  '+x for x in say]+['  STOP '+x for x in stop]))
print(f'VTBETTER {a} tables compared: HEAD {c(H)} of {len(H)}, now {c(N)} of {len(N)}; cured or new {sum(x[:2] in ("CU","NE") for x in say)}, gone {len(used)}, stopping {len(stop)}')
sys.exit(1 if stop else 0)
