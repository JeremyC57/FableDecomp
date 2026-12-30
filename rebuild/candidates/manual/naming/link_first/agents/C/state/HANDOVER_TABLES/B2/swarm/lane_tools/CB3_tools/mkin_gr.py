# mkin_gr.py: inputs of C_GROUP_1
import os,re,shutil,glob,sys
L=os.environ['L'];os.chdir(os.environ['W']);sys.path[:0]=[os.environ['LT']+'/naming_batch'];import census_pairs as CP
ent=CP.catalog('.');I=L+'/in/C_GROUP_1';shutil.rmtree(I,ignore_errors=True);os.makedirs(I+'/src');os.makedirs(I+'/hdr')
S={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
P={l.split()[1]:l.split()[2] for l in open(L+'/nv/gr/pairs.txt')};H=['owner\told\tnew\ttarget']
for a,n in sorted(P.items()):
    shutil.copy(f'{L}/nv/gr/d/{a}.cpp',I+'/src/'); m=re.search(r'^// Leaf:\s*(\S+)',open('rebuild/src/compiled/'+ent[a]['Source'],errors='replace').read(),re.M); o=S.get(a) or m[1]
    if o!=n: H.append(f'{a}\t{o}\t{n}\t{a}')
open(I+'/HAND.tsv','w').write('\n'.join(H)+'\n');R=sorted(P); open(I+'/rows.txt','w').write('\n'.join(R)+'\n'); open(I+'/MODEL.tsv','w').write('row\n'+'\n'.join(R)+'\n')
for f in ('KIT.tsv','nh.tsv'): shutil.copy(L+'/in/C_STHINGDTOR_3/'+f,I)
c=L+'/nv/gr/callees.tsv'
if os.path.exists(c): open(I+'/HAND.tsv','a').write(open(c).read())
