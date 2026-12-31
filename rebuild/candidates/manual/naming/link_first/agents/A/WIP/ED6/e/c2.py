import sys; sys.path.insert(0,'.')
from ed import ed
S='w/06'
# unused declaration of the made-up global 0x013B8AC8 (CKeyRedefiner::PActiveRedefiner, private static); the functions do not read it
for a in ('0055afd0','00557860','00557880','005586a0'): ed(S,a,('extern CKeyRedefiner* g_pSelectedKeyRedefiner;   // 0x013B8AC8\n',''))
