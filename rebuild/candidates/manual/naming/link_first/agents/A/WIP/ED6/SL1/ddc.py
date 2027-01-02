import sys,os,csv; A=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
UN={l.split('\t')[0]:l.rstrip('\n').split('\t')[2] for l in open('w/M/units.tsv')}; k=[]
for l in open(S+'/keep/ED6/M/lists/SLOT_NAMES.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[1]!='landed name is a made-up free function': continue
    g=p[3].replace('??_E','??_G') if p[3].startswith('??_E') else p[3]; r=[]
    for u in p[4].split():
        o=Ob(UN[u]); f=[x for x in o.fn if x==g]; fl=C()[u].get('CompilerFlags','std')
        r.append('%s %s %s [%s]'%(u,*(compare(o,g,p[0]) if f else ('no body','')),fl))
    print(p[0],g[:50],C()[p[0]].get('CompilerFlags','std'),'|',' ; '.join(r)[:330]); k.append(r)
