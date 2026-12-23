import shutil,os,hashlib
K=os.environ['S']+'/p9_b4/k_d4/'
for f in ('CATALOG_EDITS.tsv','MANIFEST_RELABEL.tsv','LEAFEQ_SITE.tsv','DIFFCOPY_OK.txt'): shutil.copy(K+f,OUT+'/'+f)
assert 'build_candidates' not in open(OUT+'/FILES.tsv').read()
if os.path.exists(K+'definers_log.txt'): shutil.copy(K+'definers_log.txt',OUT+'/logs/definers.txt')
# the new shared headers (the builder writes no line for a new file)
for c in ('CEnumPins','CMemAllocator','CRendererInputPin'):
    p='rebuild/include/engine/%s.h'%c; d=open(os.environ['S']+'/p9_b4/hd4n/%s.h'%c,'rb').read(); q=OUT+'/stage/'+p; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'wb').write(d)
    s=open(OUT+'/FILES.tsv').read(); assert p not in s
    open(OUT+'/FILES.tsv','a').write('\t'.join((p,hashlib.sha1(d).hexdigest(),str(d.count(b'\n')),'stage/'+p,'add',''))+'\n')
# landed rows without a self line whose functions the class tables of the kit name: seven adjustor thunks (sources unchanged: owners by hand) and 0x00A3BD00
shutil.copy(K+'NOHOME_BOOK.tsv',OUT+'/NOHOME_BOOK.tsv')
for l in open(K+'SELF_ADD.tsv').read().splitlines():
    a,n=l.split('\t')[:2]; new=a not in open(OUT+'/rows.txt').read().split()
    for f,x in (('SELF_SYMBOLS.tsv',l),)+((('OWNERS.tsv',a+'\t'+n),('rows.txt',a),('HDR_AS_HEAD.txt',a)) if new else ()):
        s=open(OUT+'/'+f).read(); assert a not in [y.split('\t')[0] for y in s.split('\n')],(f,a); open(OUT+'/'+f,'w').write(s.rstrip('\n')+('\n' if s.strip() else '')+x+'\n')
# EH funclet rows of a renamed parent: the self line and the owner leaf follow the parent's new name, as in the landed kits with funclet rows (the builder writes neither)
_ss={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(os.environ['S']+'/p9_b4/w2/rebuild/oracles/self_symbols.tsv',encoding='utf-8')}
_ow=dict(l.split('\t') for l in open(OUT+'/OWNERS.tsv').read().splitlines()); _n=0
for par,fs in {'00ca6a30':'01216ad0 01216ad8','00ca7a20':'01216c00','00caaac0':'01216e60','00cabe00':'01217020'}.items():
    for a in fs.split():
        old=_ss[a][1]; new=_ow[par]; assert old!=new and _ss[par][1]==old,(a,old,new); q=list(_ss[a]); q[1]=new
        s=open(OUT+'/SELF_SYMBOLS.tsv').read(); assert '\n'+a not in s; open(OUT+'/SELF_SYMBOLS.tsv','w').write(s.rstrip('\n')+'\n'+'\t'.join(q)+'\n')
        s=open(OUT+'/OWNERS.tsv').read(); assert s.count(a+'\t'+old+'\n')==1,a; open(OUT+'/OWNERS.tsv','w').write(s.replace(a+'\t'+old+'\n',a+'\t'+new+'\n')); _n+=1
print('funclet selves',_n)
# one name at a function and at its EH unwind funclet rows: SELF_MULTI_OK.tsv, in the form of the landed kits; every fact stated is asserted here
import glob as _g,re as _re
_m=['symbol\taddress\treason']
for par,fs in {'00ca6a30':'01216ad0 01216ad8','00ca7a20':'01216c00','00caaac0':'01216e60','00cabe00':'01217020'}.items():
    _m.append('%s\t%s\tthe function itself; the other addresses are its EH unwind funclet rows'%(_ow[par],par))
    for a in fs.split():
        t=open(_g.glob(os.environ['S']+'/p9_b4/w2/rebuild/src/compiled/01/21/*_%s.cpp'%a)[0]).read(); inc=_re.findall(r'^#include "[^"]*_([0-9a-f]{8})\.cpp"',t,_re.M); assert inc==[par] and _ss[a][1]==_ss[par][1],(a,inc)
        _m.append('%s\t%s\tEH unwind funclet row that only includes the source of 0x%s: its self is the name of the function it is graded in, as at HEAD, where both rows carry %s; it makes no binding at its own address'%(_ow[par],a,par.upper(),_ss[par][1]))
_r='?Receive@CRendererInputPin@@UAGJPAUIMediaSample@@@Z'; assert all(_ss[x][1]==_r for x in ('01216b80','01216b88')) and '00ca7210' not in _ss
_m.append(_r+'\t00ca7210\tthe function itself, which had no self line; the other addresses, 0x01216B80 and 0x01216B88, are its EH unwind funclet rows and carry this name at HEAD')
open(OUT+'/SELF_MULTI_OK.tsv','w').write('\n'.join(_m)+'\n')
# logs/edits.patch in parts under the size limit, cut between files
_p=open(OUT+'/logs/edits.patch',encoding='utf-8',errors='surrogateescape',newline='').read(); _d=_re.split(r'(?m)^(?=diff --git )',_p); _q=['']
for x in _d:
    if len(_q[-1])+len(x)>300000 and _q[-1]: _q.append('')
    _q[-1]+=x
assert ''.join(_q)==_p; os.remove(OUT+'/logs/edits.patch')
for i,x in enumerate(_q,1): open(OUT+'/logs/edits_%d.patch'%i,'w',encoding='utf-8',errors='surrogateescape',newline='').write(x)
print('patch parts',len(_q))
for f in ('thunk_verify.txt','thunk_comdat.txt'): shutil.copy(K+f,OUT+'/logs/'+f)
assert open(K+'thunk_verify.txt').read().count(' MATCH')==7 and open(K+'thunk_comdat.txt').read().count('\nIDENTICAL')==14
import subprocess
subprocess.run(['python3','/opt/fable_lane/p9_b4/k_d4/resid.py',OUT],check=True)
shutil.copy(K+'lib_verify_00ca48c0.txt',OUT+'/logs/'); assert ' MATCH' in open(K+'lib_verify_00ca48c0.txt').read()
