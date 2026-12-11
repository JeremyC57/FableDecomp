// Link the production slot to the physical range, line-distance and component owners.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Vec { float x,y,z; };
struct Body { unsigned char bytes[0xa0]; };
struct Physics { unsigned char prefix[12]; Vec pos; unsigned char gap[28]; float radius; };
struct Pair { int key; void* value; };
struct Record { Body* value; unsigned users; };
struct NavComponent { unsigned char prefix[0x3c]; Record* record; };
struct Service;
typedef bool (__fastcall *Slot)(Service*,void*,const Vec&,const Vec&,bool&,bool&);
struct Service { Slot* table; Body* creature; };
struct Results { Body** first; Body** last; Body** limit; };
struct Bounds { long left,top,right,bottom; };
struct Query { Body* excluded; };
static Body self, others[3], manager, world, tools;
static Physics physics[4];
static NavComponent nav;
static Record reference;
static Pair components[3];
static unsigned calls, count, expectedWidth;
static Vec start;
static Body* listed[3];
extern "C" { void* currentManager=&manager; }
extern const float DELTA_NOTIONAL_ZERO=0.0001f;
unsigned long GFastOneOverSqrtTable[128];
extern "C" bool __fastcall blocked(Service*,void*,const Vec&,const Vec&,bool&,bool&);
extern "C" void __fastcall reserveResults(Results*,void*,unsigned);
extern "C" void __fastcall destroyResults(Results*,void*);
extern "C" void __fastcall query(Body* search,void*,const Bounds& b,const Query& filter,Results& result) {
    if (search!=&tools || filter.excluded!=&self || b.left!=long(start.x)-long(expectedWidth) ||
        b.right!=long(start.x)+long(expectedWidth) || b.top!=long(start.y)-long(expectedWidth) ||
        b.bottom!=long(start.y)+long(expectedWidth) || result.first!=result.last ||
        result.limit-result.first!=8) abort();
    ++calls;
    for(unsigned i=0;i<count;++i) *result.last++=listed[i];
}
static void ptr(Body& body,int offset,void* value){memcpy(body.bytes+offset,&value,sizeof(value));}
static Vec make(float x,float y,float z){Vec a={x,y,z};return a;}
static bool expect(const Vec& move,bool& turn,bool& stop) {
    stop=false;
    double distance=sqrt(move.x*move.x+move.y*move.y);
    if(distance<=DELTA_NOTIONAL_ZERO) return false;
    bool found=false;double best=0;
    for(unsigned i=0;i<count;++i) {
        Body* creature=listed[i];
        if(reference.value==creature)continue;
        Physics& cp=physics[1+(creature-others)];
        double x=cp.pos.x-start.x, y=cp.pos.y-start.y;
        if(fabs(cp.pos.z-start.z)>=1.5)continue;
        double radius=physics[0].radius+cp.radius+0.2;
        double newX=physics[0].pos.x+move.x-cp.pos.x, newY=physics[0].pos.y+move.y-cp.pos.y;
        double endpointDistance=newX*newX+newY*newY;
        if(creature->bytes[16]==2 && endpointDistance<=radius*radius){stop=true;return true;}
        double forward=(x*move.x+y*move.y)/distance;
        double side=(x*move.y-y*move.x)/distance;
        double reach=distance+2+2*(physics[0].radius+cp.radius);
        if(forward>0 && forward<=reach && side*side<=4*radius*radius && (!found || endpointDistance<best)){
            found=true;best=endpointDistance;turn=side<=0;
        }
    }
    return found;
}
int main(){
    for(unsigned i=0;i<128;++i){
        float a=(i<64?2.0f:1.0f)*(1.0f+((i&63)+0.5f)/64.0f);
        float v=1.0f/float(sqrt(a));unsigned bits;memcpy(&bits,&v,4);GFastOneOverSqrtTable[i]=(bits>>15)&255;
    }
    unsigned growthCases=0;
    for(unsigned initial=0;initial<16;++initial)for(unsigned filled=0;filled<=initial;++filled)
    for(unsigned requested=0;requested<32;++requested){
        Results result={0,0,0};
        reserveResults(&result,0,initial);
        for(unsigned i=0;i<filled;++i)*result.last++=&others[i%3];
        Body** previous=result.first;
        reserveResults(&result,0,requested);
        unsigned capacity=requested>initial?requested:initial;
        if(unsigned(result.limit-result.first)!=capacity || unsigned(result.last-result.first)!=filled ||
           (requested<=initial && result.first!=previous))return 2;
        for(unsigned j=0;j<filled;++j)if(result.first[j]!=&others[j%3])return 3;
        destroyResults(&result,0);++growthCases;
    }
    Slot slots[]={blocked};
    Service service={slots,&self};
    ptr(manager,0x24,&world);ptr(world,0x20,&tools);
    ptr(self,0x60,&physics[0]);self.bytes[0x20]=0x80;
    components[0].key=3;components[1].key=7;components[1].value=&nav;components[2].key=10;
    ptr(self,0x44,components);ptr(self,0x48,components+3);ptr(self,0x4c,components+3);
    for(int j=0;j<3;++j){ptr(others[j],0x60,&physics[j+1]);physics[j+1].radius=0.5f;}
    unsigned cases=0;
    for(int direction=0;direction<5;++direction)for(int sample=0;sample<256;++sample)
    for(int ignore=-1;ignore<3;++ignore)for(int initial=0;initial<2;++initial) {
        const int dx[]={0,1,-1,0,0},dy[]={0,0,0,1,-1};
        Vec move=make(float(2*dx[direction]),float(2*dy[direction]),0);
        start=make(-3.5f,6.75f,1);
        physics[0].pos=start; physics[0].radius=(sample&32)?1.75f:0.5f;
        expectedWidth=physics[0].radius>1?3:2;
        for(int j=0;j<3;++j){
            float forward=j==0?float((sample&7)-1):(j==1?2.5f:1.0f);
            float side=(j==0?float(((sample>>3)&3)-1):(j==1?1.0f:-0.5f));
            physics[j+1].pos=make(start.x+dx[direction]*forward+dy[direction]*side,
                start.y+dy[direction]*forward-dx[direction]*side,start.z+(j==0 && (sample&64)?1.5f:0.0f));
            others[j].bytes[16]=j==0 && (sample&128)?2:1;
            listed[j]=&others[(sample&1)?2-j:j];
        }
        count=(sample>>2)&3;
        reference.value=ignore<0?0:&others[ignore];reference.users=2;nav.record=ignore<0?0:&reference;
        bool turn=initial!=0,expectedTurn=turn,stop=true,expectedStop=true;
        bool want=expect(move,expectedTurn,expectedStop);calls=0;
        bool got=service.table[0](&service,0,start,move,turn,stop);
        if(got!=want || turn!=expectedTurn || stop!=expectedStop || calls!=unsigned(direction!=0)){
            printf("Mismatch at %d %d %d %d (got %d/%d/%d expected %d/%d/%d)\n",
                   direction,sample,ignore,initial,got,turn,stop,want,expectedTurn,expectedStop);return 1;
        }
        ++cases;
    }
    printf("%u ground avoidance cases passed, %u vector growth cases passed\n",cases,growthCases);return 0;
}
