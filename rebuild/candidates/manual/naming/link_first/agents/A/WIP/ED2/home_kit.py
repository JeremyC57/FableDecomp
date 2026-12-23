"""home_kit.py KIT : the input files of a home kit in $L/kit_KIT from HOME_2/KIT.txt and EVIDENCE.tsv"""
import os,sys
K=sys.argv[1]; D=os.environ['L']+'/kit_%s/'%K; os.makedirs(D+'extra',exist_ok=True); B=os.environ['KEEP']+'/HOME_2/'; ev={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(B+'EVIDENCE.tsv')}; r=open(B+'%s.txt'%K).read().split()
open(D+K+'.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'+''.join('%s\tRS4 HOME\thome\thome\trow_edit\t%s\t%s\t-\n'%(a,ev[a][2],a) for a in r))
open(D+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'); open(D+'MODEL.tsv','w').write('row\tedit\n'+''.join('%s\tRS4 HOME: the landed definition becomes pick-any (inline + scaffolding reference)\n'%a for a in r))
open(D+'extra/HOME_CHANGE.tsv','w').write('address\tfrom\tto\trule\n'+''.join('%s\tNODUPLICATES\tANY\tMAY list 2026-12-23 (ED2): %s\n'%(a,ev[a][1]) for a in r if not ev[a][1].startswith('template'))); print(K,len(r))
