# author.py OUT SPEC.tsv: SPEC lines `address module name evidence` -> CATALOG_EDITS (Module), ORACLE_EDITS (name), MANIFEST_RELABEL, LABELS in OUT; L/CATALOG_EDITS lines of the kit are given as `flags` lines: `address =flags old new`
from lib import *
out,spec=sys.argv[1:3]; os.makedirs(out,exist_ok=True)
auto={l.split('\t')[0]:l.split('\t')[1] for l in head('rebuild/oracles/auto-re-candidates.tsv').split('\n') if '\t' in l}
man={l.split('\t')[0]:l.split('\t')[1:3] for l in head('rebuild/manifest/functions.tsv').split('\n') if '\t' in l}
c=['address\tfield\told\tnew'];o=c[:];m=['address\tmodule\tname\tmanifest_name_now\tmanifest_module_now'];lb=['address\tname\tevidence']
for l in open(spec).read().split('\n'):
    q=l.split('\t')
    if len(q)<4: continue
    a,mod,nm,ev=q[:4]
    if mod=='=flags': c.append('%s\tCompilerFlags\t%s\t%s'%(a,nm,ev)); continue
    if mod=='=pattern': c.append('%s\tPassPattern\t%s\t%s'%(a,nm,ev)); continue
    if mod=='=compiler': c.append('%s\tCompiler\t%s\t%s'%(a,nm,ev)); continue
    if cat()[a]['Module']!=mod: c.append('%s\tModule\t%s\t%s'%(a,cat()[a]['Module'],mod))
    full=mod+'::'+nm if mod!='_global' else nm
    if a in auto and auto[a]!=full: o.append('%s\tname\t%s\t%s'%(a,auto[a],full))
    if a in man and man[a]!=[nm,mod]: m.append('\t'.join((a,mod,nm,man[a][0],man[a][1])))
    lb.append('\t'.join((a,full,ev)))
for f,x in (('CATALOG_EDITS',c),('ORACLE_EDITS',o),('MANIFEST_RELABEL',m),('LABELS',lb)): open(out+'/%s.tsv'%f,'w').write('\n'.join(x)+'\n'); print(f,len(x)-1)
