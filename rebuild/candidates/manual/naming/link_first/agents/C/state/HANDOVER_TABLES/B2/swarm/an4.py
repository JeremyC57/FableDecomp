from an2 import *
KOF=C.defaultdict(set)
for k in ORD:
    for t,i in IT[k]:KOF[i].add(k)
for k in ALL:
    for f in ED[k]:
        if isrc(f):KOF[fa(f)].add(k)
print('== ASK / NOHOME / KITNOTE lines that name an address of another kit')
for fn in('ASK.tsv','NOHOME.tsv'):
    for l in open(O+fn,errors='replace').read().split('\n')[1:]:
        if not l:continue
        r=l[:8]
        for x in set(re.findall(r'(?<![0-9a-f])0[01][0-9a-f]{6}(?![0-9a-f])',l[8:].lower())):
            for b in KOF[r]:
                a=KOF[x]-LANDED
                if a and b not in a and (LANE[b] in '34' or any(LANE[q] in '34' for q in a)):print(fn,r,b,'names',x,sorted(a),'|',l[9:170])
print('== W cures whose answer needs/names an address in another kit')
seen=set()
for b in ME:
    for t,i in IT[b]:
        if t=='W':
            for d in W.get(i,[]):
                for x in set(re.findall(r'(?<![0-9a-f])0[01][0-9a-f]{6}(?![0-9a-f])',(str(d.get('needs') or '')+' '+str(d.get('names') or '')).lower())):
                    a=KOF[x]-LANDED
                    if a and b not in a and x!=i and (i,x) not in seen:seen.add((i,x));print(i,b,'->',x,sorted(a),'| needs',str(d.get('needs'))[:120],'| names',str(d.get('names'))[:120])
print('== FAULTS naming another kit')
for r in tsv(O+'read/FAULTS.tsv'):
    for k in set(re.findall(r'C_[A-Z0-9]+_\d+',r['what'])):
        if k!=r['kit']:print(r['row'],r['kit'],'<-',k,r['what'][:150])
print('== DECISIONS addresses')
for x in '00749280 0077b860 006f9640 0092e950 00cd344a 00cd27b4 00cd3d2e 00d45060 00cdbfb0 0067cdd0 0067c520 005bacec 005bbc4e 00708600 0075f3e0 007092b0 007094d0 00a5e0a0 00ab3b40 00a4b1d0 00a90fc0 008adf90 0056f03d 00507c30 006b7760 007fd580 00c28870 00cbfb7d 00f3e120 00ef8d30 00ef71e0 00ef7600 0053e880 0053e4e0 00c120a0 00c20840'.split():print(x,sorted(KOF[x]),end='; ')
print()
print('== users of homes, GETSUBDEF_2 needs')
import subprocess
g2=set(rd(S+'lanes/CB3/in/C_GETSUBDEF_2/rows.txt').split());g3=set(rd(S+'lanes/CB3/in/C_GETSUBDEF_3/rows.txt').split())
for b,ax in (('C_NTEXT_6','C_GETSUBDEF_2'),('C_NMIX_11','C_GETSUBDEF_2'),('C_NMIX_24','C_GETSUBDEF_2'),('C_NHARD_17','C_GETSUBDEF_2'),('C_NHARD_17','C_GETSUBDEF_3'),('C_NTEXT_6','C_WEATHER_1'),('C_NMIX_11','C_WEATHER_1'),('C_NMIX_24','C_WEATHER_1'),('C_NMIX_24','C_ONEFILE_2'),('C_NHARD_17','C_ONEFILE_2'),('C_NMIX_24','C_GETSUBDEF_3')):
    rows={fa(f) for f in ED[ax] if isrc(f)}
    for t,i in IT[b]:
        if t=='N' and ax in str(D[i].get('needs')):
            u=subprocess.run(['grep','-rliE','0x%s|_%s'%(i,i),H+'rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
            us={fa(p) for p in u}-{i};print(b,i,D[i]['right'][:60],'named in rows',sorted(us)[:10],'| in',ax,':',sorted(us&rows),'| dropped from it:',sorted(us&DROPPED.get(ax,[set()])[0]))
