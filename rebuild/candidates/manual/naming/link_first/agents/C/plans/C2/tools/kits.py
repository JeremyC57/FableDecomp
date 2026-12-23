"""kit(name, selfs, calls, hand): KIT.tsv and HAND.tsv for respell_batch.
selfs = [(row, new self)], calls = [(target address, target spelling, [rows])], hand = [(owner, old, new, target)]"""
from common import *
def kit(n,sf=(),calls=(),hand=()):
    os.makedirs(ME+'/kits',exist_ok=True)
    with open(ME+'/kits/%s.tsv'%n,'w') as f:
        f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
        d=collections.OrderedDict()
        for r,s in sf:d.setdefault((r,s),[]).append(r)
        for t,s,rr in calls:d.setdefault((t,s),[]).extend(rr)
        for (t,s),rr in d.items():f.write('\t'.join([t,n,'respell','self' if t in rr else 'use','respell_existing_model',s,','.join(dict.fromkeys(rr)),''])+'\n')
    if hand:
        with open(ME+'/kits/%s.hand.tsv'%n,'w') as f:
            f.write('owner\told\tnew\ttarget\n')
            for h in hand:f.write('\t'.join(h)+'\n')
