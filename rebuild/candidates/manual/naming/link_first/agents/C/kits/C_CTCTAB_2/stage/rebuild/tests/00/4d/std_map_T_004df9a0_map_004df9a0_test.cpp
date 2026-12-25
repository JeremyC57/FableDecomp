// Behaviour test for 0x004DF9A0 std::map<void*, float>::map(). It links the row's own object, which has the tree's constructor too.
// Expected from Fable.exe (0x004DD4B1): a red header node of 0x18 bytes without a root, its left and right links on itself, and a count of 0.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
template<> std::map<void*, float>::map();                  // the function under test is only declared here
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct TreeNode { bool black; TreeNode* parent; TreeNode* left; TreeNode* right; void* key; float value; };
int main()
{
    void* words[4]; memset(words, 0xAB, sizeof words);
    std::map<void*, float>* map = new (words) std::map<void*, float>;
    TreeNode* header = (TreeNode*)words[0];
    CHECK((void*)map == (void*)words && words[1] == 0 && words[3] == (void*)0xABABABAB);
    CHECK(header != 0 && _msize(header) == 0x18 && !header->black && header->parent == 0 && header->left == header && header->right == header);
    if (g_fails) return 1;
    printf("004df9a0_TEST PASS\n");
    return 0;
}
