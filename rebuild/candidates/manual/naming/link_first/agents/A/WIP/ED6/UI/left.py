import os,re
S=os.environ['S']; T=[l.rstrip('\n').split('\t') for l in open(S+'/keep/ED7/used/TABLE.tsv')][1:]; have={(q[3],q[2]):q[0]+' '+q[1] for q in T}
SC=set()
n=0
for k in (1,2,3):
    for l in list(open(S+'/codex_review/kits/C_ONE_LEFT%d/LEFT.tsv'%k,encoding='latin1'))[1:]:
        q=l.rstrip('\n').split('\t'); r=q[4]
        if re.search(r'^(unused|only the test|second name)',r): continue
        n+=1; print('L%d'%k,q[0],q[1],'| ED7:',have.get((q[0],q[1]),'-'),'|',q[2][:70],'|',r[:330])
print(n)
