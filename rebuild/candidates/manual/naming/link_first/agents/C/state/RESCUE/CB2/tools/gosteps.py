"""gosteps.py KIT REF : the step labels of r/KIT/go.out in order, against those of the finished run REF (main, 2026-12-28)"""
import re,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'
PAT=[('rk1 start',r'^base [0-9a-f]{10} '),('rk1 end',r'^RK1 done'),('census full',r'^censusfull:'),('header policy',r'^HP '),('comments',r'^files \d+ leaf'),('local models',r'^LOCAL_MODELS'),('outclash',r'^OUTCLASH'),('newdef',r'^NEWDEF'),('copychk',r'copies equal \d+'),('pkdok',r'^PKDOK'),('calltgt',r'^CALLTGT'),('thinflags',r'^THINFLAGS'),('sd7',r'^SD7'),('alignchk',r'^ALIGNCHK'),('joins',r'joining from outside'),('pairhome',r'^PAIRHOME'),('newnames',r'^NEWNAMES'),('desc',r'^DESC '),('newhdr_local',r'^NEWHDR_LOCAL'),('lostlines',r'lines gone \d+$'),('twoname',r'addresses with two names'),('eclose',r'^ECLOSE'),('selchange',r'^HOMECHANGE'),('basepair',r'^BASEPAIR'),('oldpre',r'^OLDPRE'),('textcens',r'^TEXTCENS '),('textcens end',r'^TEXTCENS_DONE'),('thinmodel',r'thin rows of \d+ kit rows'),('oraadd',r'^ORACLE_EDITS'),('build',r'^build: \d+ rows proven'),('PRE6',r'^PRE6'),('GO done',r'^GO done'),('STOP',r'STOP')]
def steps(k):
    return [n for l in open(L+k+'/go.out',errors='replace') for n,p in PAT if re.search(p,l)]
a,b=steps(sys.argv[1]),steps(sys.argv[2])
import difflib
print(sys.argv[1],len(a),'steps;',sys.argv[2],len(b)); print('EQUAL' if a==b else 'NOT EQUAL'); [print(x) for x in difflib.unified_diff(b,a,sys.argv[2],sys.argv[1],lineterm='',n=0)]
print(' > '.join(a)); print('twice:',sorted({x for x in a if a.count(x)>1}))
