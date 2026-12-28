from plain2 import *
for n in sys.argv[1:]:
    print(n,' '.join('%s=%s'%(code(k)[:19].replace('Main:C','Main:'),z) for k,z,_ in order(O+n+'/x.obj') if re.search('CIsThing|Predicate|Main@|Alloc',k)))
