"""expmoves.py KIT : extra/EXPECTED_MOVES.tsv from the builder's prediction. An address whose final spelling has a descriptive line (the kit's extra/DESCRIPTIVE.tsv add/replace, or HEAD's
descriptive_names.tsv unless the kit deletes it) is counted agree_descriptive by the tracker; the builder's predictor reads neither and writes agree_std. Only that value is changed; the pre-check judges the result."""
import sys,os,csv
S=os.environ['S'];W=os.environ['W'];K=sys.argv[1]; kd=S+'/codex_review/kits/'+K; ex=S+'/lanes/ED2/kit_%s/extra/'%K
D={l.split('\t')[0].lower().replace('0x','') for l in open(W+'/rebuild/oracles/descriptive_names.tsv',encoding='latin1') if '\t' in l}
if os.path.exists(ex+'DESCRIPTIVE.tsv'):
    for l in open(ex+'DESCRIPTIVE.tsv',encoding='latin1').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>2: (D.discard if q[0]=='delete' else D.add)(q[1])
cur=kd+'/EXPECTED_MOVES.tsv'
b=open(cur,newline='').read(); n=[];o=[];out=[]
for l in b.split('\n'):
    q=l.rstrip('\r').split('\t')
    if len(q)>2 and q[0] in D and q[2]=='agree_std': l='\t'.join((q[0],q[1],'agree_descriptive')); n.append(q[0])
    elif len(q)>2 and q[2]=='agree_std': o.append(q[0])
    if len(l.split('\t'))>2 and l.split('\t')[1]==l.split('\t')[2].strip(): print('no move, line left out:',l.split('\t')[0]); continue
    if any(x.split(':')[0]==q[0] for x in sys.argv[2:]): continue
    out.append(l)
# further arguments ADDR:FROM = an address that is consistent at HEAD and gains a descriptive line in this kit
for q in sys.argv[2:]:
    a,f,to=(q.split(':')+['agree_descriptive'])[:3]; assert (a in D or to!='agree_descriptive') and not any(l.startswith(a) for l in out); out.insert(len(out)-(out[-1]==''),'\t'.join((a,f,to)))
open(ex+'EXPECTED_MOVES.tsv','w',newline='').write('\n'.join(out)); print(len(out)-2,'moves;',len(n),'to agree_descriptive; left agree_std',o)
