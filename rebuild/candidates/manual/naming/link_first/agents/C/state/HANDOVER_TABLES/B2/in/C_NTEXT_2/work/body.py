import sys,re
for r in sys.argv[1:]:
    t=open(f'src/{r}.cpp',encoding='latin-1').read().split('\n'); print('###',r,t[0][3:260] if 'Leaf' not in t[0] else t[1][3:260])
    o=[l for l in t if l.strip() and not re.match(r'^\s*//|^#(define|include|undef|pragma)',l)]
    print('\n'.join(x[:260] for x in o))
