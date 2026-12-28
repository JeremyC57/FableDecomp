"""chainend.py KIT CHAIN.OUT : the last line of a chain (main, 2026-12-28, after "SD7 clashes 53" was not read): CHAIN_DONE only when every check is there and every count is 0, else "CHAIN_STOP KIT: ..." and exit code 1."""
import re,sys,os
K,p=sys.argv[1:3]; t=open(p,errors='replace').read(); n=len(open(os.path.dirname(p)+'/in.txt').read().split()); bad=[]
hdr=os.path.isdir(os.path.dirname(p)+'/inc') and any(f for _,_,f in os.walk(os.path.dirname(p)+'/inc'))
def c(name,rx,ok):
    m=re.findall(rx,t,re.M)
    if not m: bad.append(name+' has no line'); return
    x=m[-1] if isinstance(m[-1],tuple) else (m[-1],)
    if not ok(*map(int,x)): bad.append(name+' '+' '.join(x))
c('rehd',r'^REHD \S+ rows (\d+)',lambda a:a==n)
c('trial',r'^TRIAL equal (\d+) other (\d+)',lambda a,b:a==n and b==0)
c('tests',r'^KIT_TESTS \S+ (\d+) rows, (\d+) not PASS',lambda a,b:a==n and b==0)
c('new differing copies',r'COPIES DIFFERENT, NEW (\d+)',lambda a:a==0)
c('thincheck',r'^THINCHECK \S+ rows (\d+) equal (\d+) bad (\d+)',lambda a,b,d:a==n==b and d==0)
c('pkdok',r'^PKDOK \S+ new copies (\d+)',lambda a:a==0 or 'all in PKD.tsv' in t)
c('homes to cure',r'^KITHOMES .* (\d+) to cure',lambda a:a==0)
if hdr:
    c('header proof',r'^d \d+ new (\d+) rows \d+ differ in the kit \d+ outside (\d+)',lambda a,b:a==b==0)
    rc=re.findall(r'^ part \d+ rc (-?\d+)',t,re.M)
    if not rc or any(x!='0' for x in rc): bad.append('header proof parts rc '+','.join(rc))
c('access',r'^ACCESS names \d+ wrong (\d+)',lambda a:a==0)
c('accdef',r'^ACCDEF rc (\d+) objects (\d+) of (\d+) missing none \| names with another letter (\d+)',lambda r,a,b,d:r==0 and a==b==n and d==0)
c('sd7 clashes',r'^SD7 \S+ clashes (\d+)',lambda a:a==0)
c('selfmulti',r'^SELFMULTI \S+ rows without a line (\d+)',lambda a:a==0)
if re.search('Traceback|Error:',t): bad.append('an error text')
print('CHAIN_STOP %s: %s'%(K,'; '.join(bad)) if bad else 'CHAIN_DONE'); sys.exit(bool(bad))
