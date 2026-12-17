import csv,glob,sys
S='/tmp/claude-0/s/998039617953/scratchpad'
op={l.split('\t')[0]:l.split('\t') for l in open(S+'/p4c/open_now/OPEN.tsv').read().splitlines()[1:]}
for f in sorted(glob.glob('rebuild/candidates/manual/naming/plan5/assign/c/*.tsv')):
    for r in csv.DictReader(open(f),delimiter='\t',quoting=csv.QUOTE_NONE):
        a=(r.get('address') or '').lower()
        if r.get('unit')==sys.argv[1] and a in op:
            o=op[a]; print(a,f.split('/')[-1][:4],o[1],o[2],'|',o[6][:70],'|',o[11][:300])
