# inputs.py: k/C_BANK_CLASS_2/{KIT,HAND,model}.tsv, pm/pt list, empty spec: edited rows with a symbol in self_symbols.tsv get a self line with the same name; every other row of the kit is a model row
import os
L=os.environ['L']; X=L+'/v12/kb2/'; K='C_BANK_CLASS_2'; k=L+'/k/'+K+'/'; S={}
for l in open(X+'base/rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t'); S[q[0].lower().replace('0x','')]=q[1]
r=lambda f:sorted(open(X+f).read().split()); al=r('diff_all.rows'); e=[a for a in r('edited.rows') if a in S and a[0]=='0' and a[1]=='0']; assert set(e)<=set(al)
kt=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; hd=['owner\told\tnew\ttarget']
for a in e: kt.append('\t'.join((a,K,'respell','self','hand_port',S[a],a,''))); hd.append('\t'.join((a,S[a],S[a],a)))
open(k+'KIT.tsv','w').write('\n'.join(kt)+'\n'); open(k+'HAND.tsv','w').write('\n'.join(hd)+'\n')
m=[a for a in al if a not in e]; open(k+'model.tsv','w').write('row\n'+'\n'.join(m)+'\n'); open(L+'/pm/pt_%s.lst'%K,'w').write('\n'.join(al)+'\n'); open(L+'/v12/%s.lst'%K,'w').write('\n'.join(al)+'\n'); open(L+'/k/%s.spec.tsv'%K,'w').write('')
print('self lines',len(e),'model rows',len(m),'all',len(al))
