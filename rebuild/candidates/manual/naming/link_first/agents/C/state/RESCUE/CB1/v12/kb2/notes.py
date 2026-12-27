"""notes.py TREE [write]: the lines of TREE/rebuild/oracles/descriptive_names.tsv that still have the word CScriptHost, after C_BANK_CLASS_1 has landed.
A 'was:<old symbol>' part with the word is cut; any other sentence with the word is printed as LOOK and gets its new text by hand (OWN).
write: k/C_BANK_CLASS_2/DESCRIPTIVE.tsv (action replace)."""
import os,re,sys
L=os.environ['L']; T=sys.argv[1]; OWN={}
p=L+'/v12/kb2/notes_own.tsv'
if os.path.exists(p): OWN=dict(l.rstrip('\n').split('\t',1) for l in open(p) if '\t' in l)
out=['action\taddress\tsymbol\tbasis\tnote']; look=0
for l in open(T+'/rebuild/oracles/descriptive_names.tsv',encoding='utf-8'):
    if 'CScriptHost' not in l: continue
    a,sym,basis,note=(l.rstrip('\n').split('\t')+['','',''])[:4]
    if 'CScriptHost' in sym+basis: print('STOP symbol or basis has the word',a,sym[:120]); look+=1; continue
    n=OWN.get(a) or re.sub(r';?\s*\(?was:\s*\S*CScriptHost\S*\)?','',note).strip()
    if 'CScriptHost' in n: look+=1; print('LOOK',a,n[:400]); continue
    out.append('\t'.join(('replace',a,sym,basis,n.rstrip('; ')+'; was:'+sym)))   # land_check.sh wants the head's symbol after was:, also when it stays
print('lines',len(out)-1,'open',look)
if sys.argv[2:]==['write'] and not look: open(L+'/k/C_BANK_CLASS_2/DESCRIPTIVE.tsv','w',encoding='utf-8').write('\n'.join(out)+'\n')
