from common import *
pe=L.PE(EXE); slf=L.read_self(LP+'self.tsv'); rows=L.read_rows(LP+'rows.tsv')
claims=L.library_claims(W); lib={'%08x'%t:c['symbol'] for t,c in claims.items()}
rnames,rstarts=rtti.tables(pe)
va={}
for q in R(O+'vft/vft_names.tsv'): va[q['table']]=q['retail'].split()
stored=rtti.stored(pe); allt=stored|set(rstarts)|{int(x,16) for v in va.values() for x in v}
known={int(r,16) for r in rows}
def retail(t):
    n=rtti.length(pe,t,allt,known)
    return ['%08x'%pe.u32(t+4*k) for k in range(n)]
def rowname(a): return lib.get(a) or slf.get(a,'')
def owner(sym):
    m=re.match(r'\?\?(?:_[A-Z]|[0-9A-Z])((?:[^@]+@)+)@',sym) if sym.startswith('??') and not sym.startswith('??$') else re.match(r'\?[^@?]\w*@((?:[^@]+@)+)@',sym)
    return m.group(1)[:-1] if m else None
