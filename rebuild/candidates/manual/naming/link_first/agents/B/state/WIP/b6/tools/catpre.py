"""catpre.py KIT_FOLDER [TREE] : every CATALOG_EDITS.tsv / ORACLE_EDITS.tsv old value against HEAD of TREE (default: B6's wt2) (gate steps catalog_edits, oracle_edits); exit 1 on a difference"""
import sys,os,re,subprocess
d=sys.argv[1]; W=sys.argv[2] if len(sys.argv)>2 else '/opt/fable_lane/p9_b6/wt2'
g=lambda f: subprocess.run(['git','-C',W,'show','HEAD:'+f],capture_output=True).stdout.decode('utf-8-sig')
c=g('rebuild/build_candidates.ps1'); o={l.split('\t')[0]:l.split('\t') for l in g('rebuild/oracles/auto-re-candidates.tsv').split('\n')}; bad=0
rows=lambda f:[l.split('\t') for l in open(d+'/'+f,encoding='utf-8').read().split('\n')[1:] if l] if os.path.exists(d+'/'+f) else []
for q in rows('CATALOG_EDITS.tsv'):
    b=c[c.index("Address = '%s'"%q[0]):]; b=b[:b.index('\n    }')]; m=re.search(r"\b%s = '([^']*)'"%q[1],b); v=m[1] if m else '-'
    if v!=q[2]: bad+=1; print('CATALOG',q[0],q[1],'kit:',q[2],'HEAD:',v)
for q in rows('ORACLE_EDITS.tsv'):
    if o.get(q[0],['','?'])[1]!=q[2]: bad+=1; print('ORACLE',q[0],'kit:',q[2],'HEAD:',o.get(q[0]))
print('catpre',bad,'wrong'); sys.exit(bad>0)
