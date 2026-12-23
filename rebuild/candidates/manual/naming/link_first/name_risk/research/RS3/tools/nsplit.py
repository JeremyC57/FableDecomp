"""nsplit.py: what kind of edit a wrong row name needs -> work/nsplit.pkl {address:(method,note)}"""
import sys; sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/research/RS3/tools')
from common import *; import pickle
OW=pickle.load(open(ME+'work/owners.pkl','rb'))
def parse(n):
    m=re.match(r'\?\?_[GE](.*?)@@(.*)$',n) or None
    if m: return ('??_G',m.group(1),m.group(2))
    m=re.match(r'\?\?([0-9A-Z])(.*?)@@([A-Z_].*)$',n)
    if m: return ('??'+m.group(1),m.group(2),m.group(3))
    m=re.match(r'\?(\w+)@(\w.*?)@@([A-Z].*)$',n)
    if m: return ('?',m.group(2),m.group(3))
    m=re.match(r'\?(\w+)@@([A-Z].*)$',n)
    return ('free','',m.group(2)) if m else ('none','','')
VAR='UEM'                                                      # virtual access letters
def kind(a,o,n):
    x,y=parse(o),parse(n); w=OW.get(a)
    if x[0]==y[0] and x[2]==y[2] and x[0]!='none': return 'auto_respell','only class and function names differ'
    if x[0]==y[0] and x[2][1:]==y[2][1:] and x[2][0] not in VAR and y[2][0] not in VAR: return 'auto_respell','only the access letter differs'
    if w and w[1] in('landed','edited'): return 'thin','an object already emits this function with the right name and retail\'s bytes: 0x%s (%s source)'%(w[0].upper(),'landed' if w[1]=='landed' else 'after its edit here')
    if x[0]==y[0] and x[2][1:]==y[2][1:]: return 'hand','the function must be declared virtual in the class (letters %s -> %s), the signature stays'%(x[2][0],y[2][0])
    if y[0]=='??_G': return 'hand','deleting destructor under a made-up name: write the row so that VC7.1 emits ??_G (thin row of the class\'s constructor or destructor row)'
    return 'hand','the signature or the kind of function changes: rewrite the row\'s declaration'
if __name__=='__main__':
    out={q['retail_address'][2:].lower():kind(q['retail_address'][2:].lower(),q['old'],q['new']) for q in R(ME+'NAMES_ALL.tsv')}
    pickle.dump(out,open(ME+'work/nsplit.pkl','wb')); k=C.Counter((m,n[:60]) for m,n in out.values()); [print(b,a) for a,b in k.most_common()]
    print([(a,q['old'],q['new']) for q in R(ME+'NAMES_ALL.tsv') for a in [q['retail_address'][2:].lower()] if out[a][0]=='auto_respell'][:6])
