import hashlib
from lib import *
K=os.environ['KITS']+'/C_ENGNAMES_1'
new={'00bf3490':('00bf3380','the function','BuildNewBuffer, where retail makes the buffer with new'),'00b29760':('00b29720','the constructor',''),'00b37410':('00b36ce0','the constructor','')}
fr=[x.split('\t') for x in open(K+'/FILES.tsv').read().rstrip('\n').split('\n')]; tr=str.maketrans('','')
os_=open(K+'/OPTION_S.tsv').read(); lq=open(K+'/LEAFEQ.tsv').read(); hd=[]
for a,(p,what,why) in new.items():
    r=next(x for x in fr if x[0].endswith('_%s.cpp'%a)); f=K+'/'+r[3]; t=open(f).read(); assert hashlib.sha1(t.encode()).hexdigest()==r[1]
    old=re.search(r'^#include .*_([0-9a-f]{8})\.cpp"',t,re.M)[1]; q='rebuild/src/compiled/'
    l=[x for x in t.split('\n') if not x.startswith('// Pick-any:')]; o=[]; i=0
    while i<len(l):
        if l[i].startswith('// Unit (Option S)'):
            o+=['// Unit (Option S): the compiler generates this function beside the class table and it has no text of its own. The unit of %s'%what,'//   0x%s%s emits it.'%(p.upper(),(' ('+why+')') if why else '')]; i+=2; continue
        if l[i].startswith('#include'): o.append('#include "../src/compiled/%s"'%src(p)[len(q):]); i+=1; continue
        o.append(l[i]); i+=1
    n='\n'.join(o); open(f,'w').write(n); r[1]=hashlib.sha1(n.encode()).hexdigest(); r[2]=str(n.count('\n')); print(n)
    assert '%s\t%s\n'%(a,old) in os_; os_=os_.replace('%s\t%s\n'%(a,old),'%s\t%s\n'%(a,p))
    if '_%s.cpp'%old in lq: print('LEAFEQ names parent',old)
open(K+'/OPTION_S.tsv','w').write(os_); open(K+'/FILES.tsv','w').write('\n'.join('\t'.join(x) for x in fr)+'\n')
pk=open(K+'/PK_DEBT.tsv').read(); t3=open(K+'/T3_ADD.tsv').read()
for s,h in (('??0CPSCBase@NParticleEngine@@QAE@XZ','00af2620'),('??0CPSCSplineBase@NParticleEngine@@QAE@XZ','00b21530')):
    pk+='00af2360\t%s\t00b0a060\n'%s
    t3+='C_ENGNAMES_1\t0x00B0A060\tpick-any debt (copy)\t%s: NEQ pick-any copy (retail %s) in the TU of 0x00B0A060, at HEAD already; the Option S thin row 0x00AF2360 books it by PK_DEBT (unreferenced, object-identical); fix the copy in 0x00B0A060\n'%(s,h)
open(K+'/PK_DEBT.tsv','w').write(pk); open(K+'/T3_ADD.tsv','w').write(t3)
