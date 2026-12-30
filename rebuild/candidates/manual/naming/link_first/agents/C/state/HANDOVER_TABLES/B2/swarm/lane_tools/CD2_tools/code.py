import sys,os,re
sys.path.insert(0,os.environ['N']); os.chdir(os.environ['W'])
import census_pairs as CP
e=CP.catalog('.')
for a in sys.argv[1:]:
    t=open('rebuild/src/compiled/'+e[a]['Source'],errors='replace').read().replace('\r',''); t=re.sub(r'//[^\n]*','',t); t=re.sub(r'\n\s*\n+','\n',t)
    t=re.sub(r'(?:[ \t]*virtual void \w+\(\)( const)?;[ \t]*\n?){3,}',lambda m:'<%d virtuals>\n'%m.group(0).count('virtual'),t)
    print('=====',a,len(t)); print(t.strip()[:int(os.environ.get('C','2600'))])
