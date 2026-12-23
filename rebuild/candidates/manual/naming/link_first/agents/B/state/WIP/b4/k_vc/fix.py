import shutil,os
for f in ('CATALOG_EDITS.tsv','MANIFEST_RELABEL.tsv','DIFFCOPY_OK.txt','DIFFCOPY_REF.tsv'): shutil.copy(os.environ['S']+'/p9_b4/k_vc/'+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
if os.path.exists(os.environ['S']+'/p9_b4/k_vc/definers_log.txt'): shutil.copy(os.environ['S']+'/p9_b4/k_vc/definers_log.txt',OUT+'/logs/definers.txt')
# 0x00478706 is landed under its own name but has no self line: it joins as an owner with that line, its source does not change
for l in open(os.environ['S']+'/p9_b4/k_vc/SELF_ADD.tsv').read().splitlines():
    a,n=l.split('\t')[:2]
    for f,x in (('SELF_SYMBOLS.tsv',l),('OWNERS.tsv',a+'\t'+n),('rows.txt',a)):
        s=open(OUT+'/'+f).read(); assert a not in s,f; open(OUT+'/'+f,'w').write(s.rstrip('\n')+'\n'+x+'\n')
# its landed source has the local class model already at HEAD (engine/CAbilityTrackDef.h exists): the builder's list of such owners does not know a row it did not build
s=open(OUT+'/HDR_AS_HEAD.txt').read(); assert '00478706' not in s; open(OUT+'/HDR_AS_HEAD.txt','w').write(s+'00478706\n')
