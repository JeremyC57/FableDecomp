import os,glob,re,subprocess,csv
S=os.environ['S']; P={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp')}; A=[]
leaf={}
for a in open(S+'/oc/sz841.txt').read().split():
    m=re.search(r'^// ?Leaf: (\?\S+)',open(P[a],encoding='utf-8',errors='replace').read(),re.M)
    if m: leaf[a]=m[1]; A.append(a)
A.sort(); n=4; q=(len(A)+n-1)//n; day='2026-12-29'
f=open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv','a')
for i in range(n):
    K='A_SIZE_%d'%(i+1); R=A[i*q:(i+1)*q]; D=S+'/lanes/ED2/kit_'+K; os.makedirs(D+'/extra',exist_ok=True)
    o=open(D+'/%s.tsv'%K,'w'); m=open(D+'/MODEL.tsv','w'); o.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'); m.write('row\tedit\n'); open(D+'/HAND.tsv','w').write('owner\told\tnew\ttarget\n')
    for a in R: o.write('\t'.join([a,'size mode','copy','caller','row_edit',leaf[a],a,'-'])+'\n'); m.write(a+'\tcompiled for size, as its address in Fable.exe shows\n')
    open(D+'/ROWLIST','w').write('\n'.join(R)+'\n')
    f.write('%s\tA\t%s\tnaming\tclaimed\t%s: one line, #pragma optimize("s", on); the address rules out the speed mode\n'%(day,' '.join('0x'+a for a in R),K)); print(K,len(R),R[0],R[-1])
f.close()
C='rebuild/candidates/manual/naming/link_first/agents/A/for_c/CLEANUP_2026-12-29/'
mine=set(A); ob={}
for x in ('egor','fablewin'):
    for r in csv.reader(open('ghidra_out/%s_obj_functions.tsv'%x),delimiter='\t',quoting=csv.QUOTE_NONE): ob.setdefault(r[6] if len(r)>6 else '',r[0].replace('\\','/').split('/')[-1])
with open(C+'SIZE_MODE.tsv','w') as g:
    g.write('row\town_function_with_optimize_s\tother_functions_of_the_object\tsymbol\tobject_in_the_pdb\ttaken_by\n')
    for l in open(S+'/oc/sztry.tsv'):
        z=l.rstrip('\n').split('\t'); g.write('\t'.join(z+[ob.get(z[3],'-'),'A' if z[0] in mine else ''])+'\n')
with open(C+'WRONG_COPIES_NEW.tsv','w') as g:
    g.write('home\tcopy_row\tfunction\tused_in_the_object\tresult_in_fable_exe\torder_today\n'); U={tuple(l.split('\t')[:3]):l.rstrip('\n').split('\t')[4] for l in open(S+'/oc/lof_new.tsv')}
    for l in open(S+'/oc/pairs_new2.tsv'):
        x=l.rstrip('\n').split('\t')
        if x[7]=='differs': g.write('\t'.join([x[1],x[2],x[3],U.get((x[1],x[2],x[3]),'-'),x[5],'was wrong, now right' if x[0]=='WRONG' else 'right'])+'\n')
