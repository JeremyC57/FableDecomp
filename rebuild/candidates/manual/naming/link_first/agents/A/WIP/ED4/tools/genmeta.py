"""genmeta.py KEEPFOLDER : LABELS, MANIFEST_RELABEL, CATALOG_EDITS (Module), ORACLE_EDITS (auto-re-candidates name) from KEEPFOLDER/meta.tsv (address module name evidence; module '-' = free function)"""
import os,sys,re
E=os.environ['KEEP']+'/'+sys.argv[1]+'/'; M=[l.rstrip('\n').split('\t') for l in open(E+'meta.tsv') if l.strip()]
F={l.split('\t')[0]:l.split('\t')[1:3] for l in open('rebuild/manifest/functions.tsv',errors='replace')}
O={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/auto-re-candidates.tsv',errors='replace') if '\t' in l}
cat=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); C={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",cat,re.S):
    kv=dict(re.findall(r"(\w+) = '((?:[^']|'')*)'",b))
    if 'Address' in kv: C[kv['Address'].lower()]=kv
La=['address\tname\tevidence']; R=['address\tmodule\tname\tmanifest_name_now\tmanifest_module_now']; K=['address\tfield\told\tnew']; D=['address\tfield\told\tnew']
for a,m,n,e in M:
    full=n if m=='-' else m+'::'+n; mm='_global' if m=='-' else m
    La.append('\t'.join((a,full,e)))
    if a in F and [n,mm]!=F[a]: R.append('\t'.join((a,mm,n,F[a][0],F[a][1])))
    if a not in F: print('not in the manifest',a)
    if a in C and C[a].get('Module')!=mm: K.append('\t'.join((a,'Module',C[a].get('Module',''),mm)))
    if a in O and O[a] not in (full,) and re.search(r'g_CStatic|g_list|g_tree|GlobalMethod|^_static_init|_cons_|_Cons_|Unproven|Static_|FreeTree|CRetailTree|RbTree_Clear|StdList_Clear|Cleanup_LText|^std::_Rb_tree::',O[a]): D.append('\t'.join((a,'name',O[a],full)))
for f,t in (('LABELS',La),('MANIFEST_RELABEL',R),('CATALOG_EDITS',K),('ORACLE_EDITS',D)): open(E+f+'.tsv','w').write('\n'.join(t)+'\n'); print(f,len(t)-1)
