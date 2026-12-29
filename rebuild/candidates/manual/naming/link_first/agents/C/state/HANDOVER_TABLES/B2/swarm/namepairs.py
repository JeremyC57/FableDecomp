# namepairs.py KITINPUT TREE: new names in HAND.tsv whose home is not a row of the kit and whose landed Leaf is another name; FIT_AT_HEAD = the old name was the home's name
import sys,os,glob,re,csv
I,T=sys.argv[1:3]
rows={os.path.basename(f)[:8] for f in glob.glob(I+'/src/*.cpp')}
home={}
for f in glob.glob(T+'/rebuild/src/compiled/*/*/*.cpp'):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
    if m: home[m.group(1)]=f
def leaf(a):
    f=home.get(a)
    if not f: return None
    for l in open(f,errors='replace').read(6000).splitlines():
        m=re.match(r'//\s*Leaf:\s*(\S+)',l)
        if m: return m.group(1)
    return ''
seen={}
for r in csv.DictReader(open(I+'/HAND.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
    o,old,new,t=r['owner'],r.get('old') or '',r.get('new') or '',(r.get('target') or '').lower()
    if t in rows or not new: continue
    L=leaf(t)
    if not L or L==new or new.startswith(L) or not L.startswith('?') or '?A0x' in L: continue
    seen.setdefault((t,new,L,'FITTED_AT_HEAD' if old==L else 'other_at_HEAD'),[]).append(o)
for k,v in sorted(seen.items(),key=lambda x:x[0][3]): print(k[3],k[0],'new',k[1],'home',k[2],'rows',' '.join(v[:6]),sep='\t')
print('pairs',len(seen),'fitted at HEAD',sum(k[3][0]=='F' for k in seen))
