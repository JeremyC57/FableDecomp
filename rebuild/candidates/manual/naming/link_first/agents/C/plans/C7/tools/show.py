import re,sys
from base import *
def c(s):
    s=re.sub(r'\b(class|struct|enum|union) ','',s); s=re.sub(r'\b__thiscall ','',s); s=s.replace('public: ','+').replace('protected: ','#').replace('private: ','-')
    s=s.replace('__fastcall ','FC ').replace('__cdecl ','CD ').replace('unsigned long','ulong').replace('unsigned int','uint').replace('_STL::','std::')
    s=re.sub(r', std::allocator<(?:[^<>]|<(?:[^<>]|<[^<>]*>)*>)*>','',s)
    return s[:int(sys.argv[3]) if len(sys.argv)>3 else 230]
def main():
    an=tsv(ME+'/data/an1.tsv'); lo,hi=int(sys.argv[1]),int(sys.argv[2]); last=''
    for x in an[lo:hi]:
        if x['addr']!=last:
            print('%s %s%s [%s] %s%s'%(x['addr'][2:],x['cl'] if x['cl']!='.' else '',' D:'+x['desc'] if x['desc']!='.' else '',x['pl'],'S ' if x['stL']=='S' else '',c(x['dL'])))
        last=x['addr']
        print('   u%d%s [%s] %s%s'%(x['users'].count(',')+1,('!'+str(x['uclaims'].count(':'))) if x['uclaims']!='.' else '',x['pu'],'S ' if x['stU']=='S' else '',c(x['dU'])))
main()
