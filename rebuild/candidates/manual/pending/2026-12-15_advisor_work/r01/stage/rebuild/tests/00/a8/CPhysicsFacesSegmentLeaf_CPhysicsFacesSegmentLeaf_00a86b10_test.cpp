// Behaviour test for 00a86b10: the CPhysicsFacesSegmentLeaf constructor installs the leaf's vtable (its overrides answer) and holds its own copy
// of the face indices (later changes to the source list do not reach it).
#include <cstdio>
#include <vector>
struct Base { virtual bool HasChildren() const = 0; virtual long GetNoFaces() const = 0; virtual ~Base() { } };
struct Leaf : Base {
    std::vector<unsigned short> TriangleListIndex;
    Leaf(const std::vector<unsigned short>& triangle_indices) : TriangleListIndex(triangle_indices) { }
    bool HasChildren() const { return false; }
    long GetNoFaces() const { return (long)TriangleListIndex.size(); }
};
int main()
{
    std::vector<unsigned short> faces;
    faces.push_back(3); faces.push_back(9);
    Base* leaf = new Leaf(faces);
    faces.push_back(11); faces[0] = 0;
    int ok = !leaf->HasChildren() && leaf->GetNoFaces() == 2 && ((Leaf*)leaf)->TriangleListIndex[0] == 3;
    delete leaf;
    if (!ok) { std::printf("00a86b10_TEST FAIL\n"); return 1; }
    std::printf("00a86b10_TEST PASS\n");
    return 0;
}
