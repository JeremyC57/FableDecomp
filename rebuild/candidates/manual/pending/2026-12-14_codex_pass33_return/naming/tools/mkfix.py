# mkfix.py : from $S/naming/recensus (census re-run over the deletes of landed groups) -> $S/naming/fix1 (TABLE_CHANGES.tsv with the
# `add` lines of old spellings a landed row still binds, empty stage, SELF_SYMBOLS) ready for trk.sh, and DETAILS.tsv
import os,collections
S=os.environ['S']; X=S+'/naming/recensus'; F=S+'/naming/fix1'; os.makedirs(F+'/stage/rebuild/src',exist_ok=True)
grp={(l.split('\t')[1],l.split('\t')[2]):l.split('\t')[4] for l in open(X+'/TABLE_CHANGES.raw.tsv').read().splitlines()[1:]}
tab=set(tuple(l.split('\t')[:2]) for l in open('/home/user/FableDecomp/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:])
out=['action\tsymbol\ttarget\twitness\tnote']; det=['group\taddress\told_spelling\tlanded_binder\tall_binders']
for l in open(X+'/CENSUS.tsv').read().splitlines()[1:]:
    s,t,w,res,n,c=l.split('\t')
    if res=='-' or (s,t) in tab: continue
    b=res.split(',')[0]; out.append(f'add\t{s}\t{t}\t{b}\tnaming fix1: {grp[(s,t)]} deleted this line; {res} still bind it')
    det.append(f'{grp[(s,t)]}\t{t}\t{s}\t{b}\t{res}')
open(F+'/TABLE_CHANGES.tsv','w').write('\n'.join(out)+'\n'); open(F+'/DETAILS.tsv','w').write('\n'.join(det)+'\n'); open(F+'/SELF_SYMBOLS.tsv','w').write('')
print(len(out)-1,'lines to restore;',len(set(d.split('\t')[1] for d in det[1:])),'addresses')
