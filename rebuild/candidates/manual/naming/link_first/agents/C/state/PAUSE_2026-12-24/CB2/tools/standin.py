"""standin.py ROWFILE RENFILE: rows whose catalog module/name or manifest name is a stand-in (tracker kind catalog_standin when self becomes the PDB name)"""
import sys,re,csv,os,glob
rows=open(sys.argv[1]).read().split(); ren=dict(l.split('=',1) for l in open(sys.argv[2]).read().split() if '=' in l)
cat={}
t=open('rebuild/build_candidates.ps1',errors='replace').read()
for m in re.finditer(r"Address = '([0-9a-f]{8})'(.*?)\n    \}",t,re.S): cat[m[1]]=re.findall(r"(\w+) = '([^']*)'",m[2])
for a in rows:
    d=dict(cat.get(a,[])); s=(d.get('Module','')+'::'+d.get('Source','')).lower()
    if d.get('Module','').startswith('_') or re.search(r'unattrib|_[0-9a-f]{8}_[0-9a-f]{8}\.cpp',s): print('CATALOG',a,d.get('Module'),d.get('Source'),ren.get(a,''))
