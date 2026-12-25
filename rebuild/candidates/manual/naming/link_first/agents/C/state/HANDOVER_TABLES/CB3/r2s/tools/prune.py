"""prune.py: the headers of a run that a set of rows needs: a changed header counts only if a row (or a header kept) defines one of its new switches, a new header only if it is included."""
import os,re
def rd(p): return open(p,encoding='utf-8',errors='surrogateescape').read()
def keep(srcs,HD,H):
    """srcs: paths of the rows' sources; HD: folder with the run's headers (flat); H: include/engine of the tree -> set of header names"""
    hd=[h for h in os.listdir(HD) if h.endswith('.h')]; T={h:rd(HD+'/'+h) for h in hd}; new={h for h in hd if not os.path.exists(H+'/'+h)}
    sw={h:set(re.findall(r'\bFABLE_RETAIL_\w+',T[h]))-set(re.findall(r'\bFABLE_RETAIL_\w+',rd(H+'/'+h))) for h in hd if h not in new}
    K=set(); txt=[rd(p) for p in srcs]
    while True:
        a='\n'.join(txt+[T[h] for h in K]); d=set(re.findall(r'^[ \t]*#[ \t]*define[ \t]+(\w+)',a,re.M)); i=set(re.findall(r'^[ \t]*#[ \t]*include[ \t]*"engine/([^"]+)"',a,re.M))
        k={h for h in hd if (h in new and h in i) or (h not in new and sw[h]&d)}
        if k<=K: return K
        K|=k
