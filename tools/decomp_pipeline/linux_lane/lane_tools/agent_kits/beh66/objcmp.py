# objcmp.py <head.obj> <new.obj>: every section keyed by (name, COMDAT symbol or index among same-named non-COMDAT sections), compared by
# bytes + relocations (offset -> symbol name, type). Ignores .debug$S/.debug$T/.drectve? no: compares everything except .debug$S (file paths).
# Prints ONLY_HEAD / ONLY_NEW / DIFF lines and "SUMMARY same=N only_head=[..] only_new=[..] diff=[..]".
import sys,os
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline')
import reloc_identity as RI, re
PATHLIT=re.compile(r'^\?\?_C@_0[A-P]+@[A-P]+@Z\?3\?2tmp\?2claude')
def nm(x):
    x=re.sub(r'\?A0x[0-9a-f]{8}','?A0x',x); x=re.sub(r'^\$([A-Z]+)\d+$',r'$\1#',x)
    return '??_C@PATH' if PATHLIT.match(x) else x
def load(p):
    secs,syms=RI.coff_read(p,relocation_types=True)
    first={}
    for i,s in sorted(syms.items()):
        if s['sec']>0 and s['sec'] not in first and s['cls'] in (2,3) and not s['name'].startswith('.') and not s['name'].startswith('$'):
            first.setdefault(s['sec'],None)
    # COMDAT key symbol: the first external symbol defined in the section
    key={}
    for i,s in sorted(syms.items()):
        if s['sec']>0 and s['cls'] in (2,3) and s['sec'] not in key and s['name']!=secs[s['sec']-1]['name'] and not s['name'].startswith('$'): key[s['sec']]=nm(s['name'])
    d={}; cnt={}
    for n,sec in enumerate(secs,1):
        if sec['name']=='.debug$S': continue
        if sec['chars'] & 0x1000: k=(sec['name'],key.get(n,'?'))
        else:
            c=cnt.get(sec['name'],0); cnt[sec['name']]=c+1; k=(sec['name'],'#%d'%c)
        rel=tuple(sorted((o,nm(syms[x]['name']),sec['reloc_types'].get(o)) for o,x in sec['relocs'].items()))
        if k[1]=='??_C@PATH': continue
        data=sec['data']
        if sec['name']=='.sxdata':   # symbol-table indices of the SEH handlers: compare by name, not index
            import struct
            data=tuple(nm(syms[i]['name']) if i in syms else i for i in struct.unpack('<%dI'%(len(data)//4),data[:len(data)//4*4]))
        d[k]=(data,rel)
    return d
h,n=load(sys.argv[1]),load(sys.argv[2])
oh=sorted(k for k in h if k not in n); on=sorted(k for k in n if k not in h); df=sorted(k for k in h if k in n and h[k]!=n[k])
for k in oh: print('ONLY_HEAD',*k)
for k in on: print('ONLY_NEW',*k)
for k in df: print('DIFF',*k)
print('SUMMARY same=%d only_head=%s only_new=%s diff=%s'%(len([k for k in h if k in n and h[k]==n[k]]),[k[1] for k in oh],[k[1] for k in on],['%s:%s'%k for k in df]))
