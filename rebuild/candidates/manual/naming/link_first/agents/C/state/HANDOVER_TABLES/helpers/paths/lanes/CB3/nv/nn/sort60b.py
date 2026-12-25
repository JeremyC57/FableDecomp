import os,csv,collections
L=os.environ['L']; P=set()
for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv'): P|={t for l in open('ghidra_out/'+f,errors='replace') if l[0]!='#' for t in l.rstrip('\n').split('\t') if t[:1]=='?'}
R=[l.rstrip('\n').split('\t') for l in open(L+'/out/noname_count.tsv')][1:]
g=collections.defaultdict(lambda:collections.defaultdict(set)); out=['cause\tcalled address\tits landed name\tlanded name in a PDB\tname in the copy\tin a PDB\tline stands in\trows without holder\trows of others with the same cause']
for r in R:
    ad,_,nm=r[1].partition(' '); pl=r[5]; own=nm in P; cp=r[2] in P
    cause='line in a shared header' if pl and pl!='row' else 'line in the row' if pl else 'other'
    k=(cause,pl if cause=='line in a shared header' else '',ad,nm,own,r[2],cp); g[k][r[7]].add((r[0],r[6],r[8]))
n=set()
for k in sorted(g,key=lambda k:(k[0],k[1],k[2])):
    v=g[k]; free=sorted(x[0] for x in v.get('no line',()))
    if not free: continue
    n|=set(free); oth='; '.join(h+': '+' '.join(sorted(x[0] for x in s)) for h,s in sorted(v.items()) if h!='no line')
    out.append('\t'.join((k[0],'0x'+k[2].upper(),k[3] or '(no name read)','yes' if k[4] else 'no',k[5],'yes' if k[6] else 'no',k[1],' '.join(free),oth)))
open(L+'/out/noname_noholder.tsv','w').write('\n'.join(out)+'\n'); print(len(n),'rows',len(out)-1,'groups')
for o in out[1:]: c=o.split('\t'); print(c[0][:22],c[1],c[2][:45],c[3],'|',c[4][:60],c[5],'|',c[6][-40:],'|',c[7],'|',c[8][:60])
