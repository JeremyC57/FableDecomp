import os,re,glob,csv
L=os.environ['L'];S=os.environ['S'];D=L+'/v12/pk1/'
K=set(open(D+'all.lst').read().split())
kits={}
for r in csv.DictReader(open(S+'/r2/R1/KITS.tsv'),delimiter='\t'):
    for a in r['row_list'].split(): kits.setdefault(a,set()).add(r['kit'])
mine={}
for f in ('C_ATMOS_1','C_BANK_CLASS_1','C_PKTABLES_2','C_PKTABLES_3'):
    p=L+'/v12/%s.lst'%f
    if os.path.exists(p):
        for a in open(p).read().split(): mine.setdefault(a,set()).add(f)
for a in open(L+'/claims_libpk/R1_HEADERS_1.rows').read().split(): mine.setdefault(a,set()).add('HDR')
def norm(n): return n.replace('??_E','??_G')
need={}
for a in sorted(K):
    out=[];why=[]
    try: ls=open(D+'obj/%s.vt'%a).read().split('\n')
    except: print(a,'NOVT'); continue
    for l in ls:
        m=re.match(r'\s+(\d+) BAD (\w{8}) (\S+) want (.*)',l)
        if m:
            h=m[2]
            if any(norm(m[3])==norm(x) for x in m[4].split(';')): continue
            why.append((h,m[3][:46],'IN' if h in K else ','.join(sorted(mine.get(h,set())|kits.get(h,set()))) or 'none',m[4][:50]))
        elif 'LONGER' in l or 'longer' in l or 'not found' in l or 'rror' in l: out.append(l.strip()[:110])
    print(a,'OK' if not out and all(w[2]=='IN' for w in why) else '--')
    for o in out: print('     !',o)
    for w in why:
        if w[2]!='IN': print('     ',*w); need.setdefault(w[0],set()).add(a)
print(len(need)); print(*sorted(need))
