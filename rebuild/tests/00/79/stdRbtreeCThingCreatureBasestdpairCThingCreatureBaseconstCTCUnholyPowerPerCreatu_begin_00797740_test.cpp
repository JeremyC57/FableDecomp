#include <stdio.h>
struct Node { unsigned long color; Node* parent; Node* left; Node* right; };
struct Tree { Node* header; };
struct Result { Node* node; };
struct TreeTestCall {
    Result* GetIterator(Result* destination);
};
#ifdef FABLE_TEST_LINK_SUBJECT
#endif
static bool check(Tree& tree, Node* expected)
{
    Result result;
    result.node = 0;
#ifdef FABLE_TEST_LINK_SUBJECT
    Result* returned=reinterpret_cast<TreeTestCall*>(&tree)->GetIterator(&result);
#else
    result.node = tree.header->left;
    Result* returned=&result;
#endif
    return returned == &result && result.node == expected;
}
int main()
{
    Node header={0}, root={0}, first={0}, last={0};
    Tree tree={&header};
    header.left=header.right=&header;
    if (!check(tree,&header)) return 1;
    header.parent=&root;
    header.left=&first;
    header.right=&last;
    if (!check(tree,&first)) return 2;
    puts("00797740_TEST PASS");
    return 0;
}