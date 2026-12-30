"""Second step after used_copies_scan.py: count, per pair, the references to the copy in its own object. S=scratch, OBJ=folder of ADDR.obj, OUT=file of the first step; writes OUT + ".refs".
A class table names the deleting destructor by the weak external ??_E, whose default is the ??_G copy: that counts as a reference to the copy."""
import os,struct,collections,csv
S=os.environ['S']; O=os.environ['OBJ']+'/'
R=list(csv.DictReader(open(os.environ['OUT']),delimiter='\t',quoting=csv.QUOTE_NONE))
by=collections.defaultdict(list)
for r in R: by[r['copy_row']].append(r)
def refs(p,want):
    d=open(p,'rb').read(); ps,ns=struct.unpack_from('<II',d,8); st=ps+18*ns; idx={};i=0;sec={};nam={};weak={}
    while i<ns:
        e=d[ps+18*i:ps+18*i+18]
        if e[:4]!=b'\0\0\0\0': nm=e[:8].rstrip(b'\0').decode('latin1')
        else: o=st+struct.unpack_from('<I',e,4)[0]; nm=d[o:d.index(b'\0',o)].decode('latin1')
        nam[i]=nm
        if e[16]==105 and e[17]: weak[i]=struct.unpack_from('<I',d,ps+18*i+18)[0]
        if nm in want: idx[i]=nm; sec[nm]=struct.unpack_from('<h',e,12)[0]
        i+=1+e[17]
    for k,v in weak.items():      # a weak external stands for its default: the ??_E of a class table's slot 0 is a use of the ??_G copy (as in pk_all.py)
        if nam.get(v) in want: idx[k]=nam[v]
    n=collections.Counter()
    for s in range(struct.unpack_from('<H',d,2)[0]):
        h=20+40*s
        if d[h:h+6]==b'.debug': continue
        ptr=struct.unpack_from('<I',d,h+24)[0]
        for r in range(struct.unpack_from('<H',d,h+32)[0]):
            k=struct.unpack_from('<I',d,ptr+10*r+4)[0]
            if k in idx and sec[idx[k]]!=s+1: n[idx[k]]+=1
    return n
c=collections.Counter(); w=open(os.environ['OUT']+'.refs','w'); w.write('home\tcopy_row\tfunction\tbehaviour\tresult\tplaces\treferences_in_object\n')
fn=collections.defaultdict(set)
for row,L in by.items():
    p=O+row+'.obj'
    try: n=refs(p,{r['function'] for r in L}) if os.path.exists(p) else None
    except (struct.error,ValueError,IndexError): n=None           # an empty or cut object: the count is unknown
    for r in L:
        k='?' if n is None else n[r['function']]; r['n']=k
        u='used' if k!='?' and k>0 else ('no ref' if k==0 else '?'); c[(r['result'],u)]+=1; fn[(r['result'],u)].add(r['function'])
        if r['behaviour']=='differs': c[('BEH differs',u)]+=1
        w.write('\t'.join([r['home'],r['copy_row'],r['function'],r['behaviour'],r['result'],r['places'] or '',str(k)])+'\n')
for k,v in sorted(c.items()): print(v,len(fn.get(k,())),k)
