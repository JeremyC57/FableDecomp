# vtunion.py FOLDER: BAD slot lines of FOLDER/vt.out against the new names of all kits' HAND.tsv; prints only slots no kit names so
import os,re,sys,glob
L=os.environ['L']; N={}
for f in glob.glob(L+'/k/*/HAND.tsv'):
    for l in open(f):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and q[0]==q[3]: N.setdefault(q[0],set()).add(q[2])
bad=set(); n=0; other=set()
for l in open(f'{L}/v12/{sys.argv[1]}/vt.out',errors='replace'):
    m=re.match(r'\s+(\d+) BAD (\w{8}) (\S+) want (\S*)',l)
    if m:
        n+=1
        if m[3].replace('??_E','??_G') not in N.get(m[2],()): bad.add((m[2],m[3],m[4],str(N.get(m[2]))))
    elif 'LONGER' in l or 'SHORT' in l: other.add(l.strip()[:150])
print(sys.argv[1],'BAD lines',n,'not given by a kit',len(bad)); [print('  ',*b) for b in sorted(bad)]; [print('  ',o) for o in other]
