import sys,re,csv,collections
sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator')
import claims_of
C='/home/user/FableDecomp/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'
new=claims_of.newest([C]); g,note=sys.argv[2],sys.argv[3]; rows=set(); hd=set(); skipped=[]
for r in csv.DictReader(open(sys.argv[1]),delimiter='\t',quoting=csv.QUOTE_NONE):
    if r['group']!=g: continue
    t=r['file_or_row']
    for it in claims_of.ITEM.findall(t)+['rebuild/include/'+x for x in re.findall(r'(?<![\w/])(?:engine|libpk|stlport)/[\w.]+\.h',t)]:
        k=claims_of.norm(it); v=new.get(k)
        if v and v[1] in 'AB' and v[4].strip()=='claimed': skipped.append(k); continue
        (hd if '/' in k else rows).add(k)
d='2026-12-23\tC\t%s\tnaming\tclaimed\t%s\n'
out=(d%(','.join(sorted(rows)),note) if rows else '')+''.join(d%(h,note) for h in sorted(hd))
sys.stderr.write('%s rows %d headers %d skipped %s\n'%(g,len(rows),len(hd),skipped)); sys.stdout.write(out)
