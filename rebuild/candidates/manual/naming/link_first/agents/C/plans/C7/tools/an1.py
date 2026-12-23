from base import *
from collections import Counter
D=dem({r['name_of_the_landed_row'] for r in IN}|{r['name_used'] for r in IN})
out=open(ME+'/data/an1.tsv','w'); out.write('addr\tpl\tpu\tstL\tstU\tcl\tdesc\tusers\tuclaims\tuother\tselfother\tL\tU\tdL\tdU\n')
C=Counter()
for r in IN:
    a=r['landed_row'];L=r['name_of_the_landed_row'];U=r['name_used']; us=r['rows_that_use_it'].split()
    pl,pu=pdb(L),pdb(U); st=lambda s:'S' if NS.STANDIN.search(s) else ('d' if NS.is_std(s) else '-')
    oth=sorted(set(bind.get(U,{}))-{a}); so=sorted(sself.get(U,set())-{a})
    ucl=sorted({claim(u)+':'+u for u in us if claim(u)})
    k=(pl!='' ,pu!='',st(L),st(U),bool(claim(a)),bool(ucl),bool(oth),bool(so)); C[k[:4]]+=1
    out.write('\t'.join([a,pl or '.',pu or '.',st(L),st(U),claim(a) or '.',(desc[a]['basis'] if a in desc else '.')[:40],','.join(us),','.join(ucl) or '.',','.join(oth) or '.',','.join(so) or '.',L,U,D.get(L,L),D.get(U,U)])+'\n')
for k,v in C.most_common(): print(v,k)
an=tsv(ME+'/data/an1.tsv')
print('row held',sum(x['cl']!='.' for x in an),'user held',sum(x['uclaims']!='.' for x in an),'U elsewhere bound',sum(x['uother']!='.' for x in an),'U self elsewhere',sum(x['selfother']!='.' for x in an))
print('L mismatch self', sum(selfs.get(x['addr'],{}).get('symbol')!=x['L'] for x in an))
