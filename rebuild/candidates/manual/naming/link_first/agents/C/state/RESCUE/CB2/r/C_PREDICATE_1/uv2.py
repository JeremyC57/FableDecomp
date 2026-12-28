import re,os
t=open(os.environ['L']+'/r/C_PREDICATE_1/e/%s.cpp'%os.environ['RW']).read()
P='#ifdef _MSC_VER\n#pragma inline_depth(0)\n#endif\n'
V={'base':[],'noprag':[(P,'')],'noend':[(re.search(r'template void End\S+\n',t)[0],'')]}
