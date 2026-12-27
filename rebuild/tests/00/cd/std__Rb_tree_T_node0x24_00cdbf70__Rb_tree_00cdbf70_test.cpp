// Behaviour test for 0x00CDBF70, the default constructor of std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>. It links the real row object.
// The memory holds 0xAB before the call. Expected: the first word points to a new node of 0x24 bytes, the second (the number of elements) is 0;
// the node's colour byte (+0x00) and parent (+0x04) are 0, its left (+0x08) and right (+0x0C) links point to the node itself; the words behind
// the map stay as they were; the map's address comes back.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <malloc.h>

#pragma comment(linker, "/alternatename:@Construct@8=??0?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE@XZ")

extern "C" void* __fastcall Construct(void* object, int edx);

struct Node { unsigned char colour; unsigned char pad[3]; Node* parent; Node* left; Node* right; unsigned char value[0x14]; };

int main()
{
    void* words[4];
    std::memset(words, 0xAB, sizeof words);
    void* behind = words[2];
    void* result = Construct(words, 0);
    Node* head = (Node*)words[0];
    bool ok = result == words && head != 0 && head != behind && words[1] == 0 && words[2] == behind && words[3] == behind
        && _msize(head) == sizeof(Node) && head->colour == 0 && head->parent == 0 && head->left == head && head->right == head;
    std::printf(ok ? "00cdbf70_TEST PASS\n" : "00cdbf70_TEST FAIL\n");
    return ok ? 0 : 1;
}
