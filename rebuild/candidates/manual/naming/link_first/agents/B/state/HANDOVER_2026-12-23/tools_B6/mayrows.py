"""mayrows.py kNN.. : homes a kit turns strong -> pick-any (README 'Homes:' list) that are neither template function, class template member nor ??_G/??_E : these need A's MAY list and HOME_CHANGE.tsv"""
import sys,re
P='LANEROOT/p9_b6/'; S={}
for l in open(P+'wt3/rebuild/oracles/self_symbols.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t'); S[p[0]]=p[1] if len(p)>1 else ''
for k in sys.argv[1:]:
    t=open(P+k+'/README.md').read(); H=[a.lower() for l in t.split('\n') if 'Homes:' in l and not l.startswith('- ') for a in re.findall(r'0x([0-9A-F]{8})',l.split('Homes:')[1].split('. ')[0])]
    N=dict(S)
    for l in open(P+k+'/HAND.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>3 and q[0]==q[3]: N[q[0]]=q[2]
    print('==',k,len(H),'homes')
    for a in H:
        s=N.get(a,'?'); 
        if s.startswith(('??$','??_G','??_E')): continue
        # class scope: name part between the function name and @@
        m=re.match(r'\?\??[^@]*?(@|\?\$)',s); c=re.sub(r'^\?(\?[0-9A-Z_]|[^@]*@)','',s)
        if c.startswith('?$') or '@?$' in c.split('@@')[0]: continue
        print(a,s[:220])
