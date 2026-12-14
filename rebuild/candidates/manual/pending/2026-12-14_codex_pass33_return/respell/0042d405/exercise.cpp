#define TEST_GROUP
#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent { public: long x; }; }
typedef NUISystem::CComponent* Key;
typedef std::map<Key,long> Menu;
class CTCInventoryWeapons {
public:
    void SetWeaponMappingToMenuEntry(Key, long);
};
struct Node { bool colour; Node* parent; Node* left; Node* right; Key key; long value; };
struct MapData { Node* header; unsigned count; unsigned compare; };
#ifndef TEST_GROUP
static Menu* expected;
static Key chosen;
static long record;
static unsigned changes;
namespace std {
template<> inline long& map<Key,long>::operator[](Key const& entry) {
    assert(this==expected && entry==chosen);
    ++changes;
    return record;
}
}
#else
static int validate(Node* root, Node* parent, Key keys, int lo, int hi, long* values, unsigned& count) {
    if (!root) return 1;
    int key=root->key-keys;
    assert(lo<key && key<hi && root->value==values[key] && root->parent==parent);
    ++count;
    if(!root->colour) {
        assert(!root->left || root->left->colour);
        assert(!root->right || root->right->colour);
    }
    int a=validate(root->left,root,keys,lo,key,values,count);
    int b=validate(root->right,root,keys,key,hi,values,count);
    assert(a==b);
    return a+(root->colour!=0);
}
static void release(Node* root) {
    if(root){release(root->left);release(root->right);free(root);}
}
#endif
int main() {
    NUISystem::CComponent objects[8];
    unsigned screen[104]={0};
    CTCInventoryWeapons* menu=reinterpret_cast<CTCInventoryWeapons*>(screen);
    MapData* map=reinterpret_cast<MapData*>(screen+0x170/4);
    assert(sizeof(Menu)==12);
#ifndef TEST_GROUP
    expected=reinterpret_cast<Menu*>(map);
    chosen=objects;
    (*expected)[chosen]=-1;
#endif
    for(unsigned i=0;i<8192;++i) {
#ifdef TEST_GROUP
        Node end={0};end.left=end.right=&end;
        map->header=&end;map->count=0;
        long values[8]={0};
        unsigned n=1+i%8;
        for(unsigned k=0;k<2*n;++k) {
            unsigned key=((i>>5)+(k%n)*(1+2*((i>>3)%4)))%8;
            values[key]=long(i*19+k)-1234;
            menu->SetWeaponMappingToMenuEntry(objects+key,values[key]);
            unsigned count=0;
            assert(end.parent && end.parent->colour && end.parent->parent==&end);
            validate(end.parent,&end,objects,-1,8,values,count);
            assert(count==map->count && count==(k<n?k+1:n));
        }
        release(end.parent);
#else
        changes=0;
        chosen=(i%9==8)?0:objects+i%9;
        long value=long(i*437)-200;
        menu->SetWeaponMappingToMenuEntry(chosen,value);
        assert(record==value && changes==1);
#endif
        for(unsigned j=0;j<104;++j) if(j<92 || j>94) assert(!screen[j]);
    }
    puts("0042d405_GROUP PASS 8192");
}
