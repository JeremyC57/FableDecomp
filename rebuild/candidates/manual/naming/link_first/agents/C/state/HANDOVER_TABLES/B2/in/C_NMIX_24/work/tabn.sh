# tabn.sh : ov/n gets the kit's tables as gate step 3 applies them (apply_table.py of the head, self lines, bookings, catalog flags stay HEAD's)
source SCRATCH/lanes/CD2/nm24/env.sh; export FABLE_ROOT=$N FABLE_REPO=$N W=$N; cd $N; git checkout -q -- rebuild/oracles; python3 $LT/naming_batch/apply_table.py $X/ahead/kit/TABLE_CHANGES.tsv | tail -2
python3 - <<'P'
import os
X=os.environ['X']+'/'; p='rebuild/oracles/self_symbols.tsv'; L=open(p,encoding='latin1').read().split('\n'); new={l.split('\t')[0]:l for l in open(X+'ahead/kit/SELF_SYMBOLS.tsv',encoding='latin1').read().split('\n') if l}
open(p,'w',encoding='latin1').write('\n'.join([l for l in L if l and l.split('\t')[0] not in new]+list(new.values()))+'\n'); p='rebuild/oracles/nohome_copies.tsv'; t=open(p).read(); b=X+'ahead/kit/NOHOME_BOOK.tsv'; open(p,'w').write((t if t.endswith('\n') else t+'\n')+''.join(l+'\n' for l in (open(b).read().split('\n')[1:] if os.path.exists(b) else []) if l)); print('self lines',len(new))
P
