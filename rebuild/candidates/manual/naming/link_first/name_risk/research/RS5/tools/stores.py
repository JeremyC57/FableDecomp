"""STORES.tsv: object, table name in the object, retail table address, function: read from every place whose retail address is known
(uses.places, the generators' own reader) in all objects that have a table name of the pattern."""
from copies import *
import uses,rtti
import tabs
def setup():
    G=uses.G; r=L.read_rows(LP+'/rows.tsv')
    link,cov=L.link_set(r,LP+'/obj',selfn)
    G.update(pe=pe,self=selfn,covers=cov,rtti=tabs.T,objdir=LP+'/obj')
    ad=collections.defaultdict(set)
    for a,n in selfn.items(): ad[bl(n)].add(a)
    G['addrs']=ad
    return link
