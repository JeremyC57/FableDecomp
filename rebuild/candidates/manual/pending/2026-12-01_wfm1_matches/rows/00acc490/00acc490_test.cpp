#include <cassert>
#include <cstdio>
#include <cstring>

namespace {

struct Weight {
    unsigned long bone;
    float value;
};

struct VertexInput {
    bool exists;
    unsigned long output;
    float position[3], normal[3], texture[3];
    Weight weights[3];
    unsigned int weight_count;
};

struct FaceInput {
    bool exists;
    unsigned long corners[3];
};

struct PreservedChunk {
    int type;
    unsigned int parent;
    unsigned int detach_count;
};

struct ExportedVertex {
    float position[3], normal[3], texcoord[2];
};

struct ExportedWeight {
    unsigned long vertex;
    float value;
};

struct ExportedGroup {
    unsigned long bone;
    unsigned int count;
    ExportedWeight weights[8];
};

struct ExportResult {
    long material;
    ExportedVertex vertices[8];
    unsigned short triangles[6][3];
    ExportedGroup groups[8];
    PreservedChunk* preserved[4];
    unsigned int vertex_count, triangle_count, group_count, preserved_count;
    char regenerated[4];
};

void CopyGeometry(VertexInput* vertices, unsigned int no_vertices, const FaceInput* faces, unsigned int no_faces,
                  PreservedChunk* chunks, unsigned int no_chunks, long material, unsigned int destination, ExportResult& out)
{
    std::memset(&out,0,sizeof(out));
    out.material=material;
    for (unsigned int i=0;i!=no_vertices;++i)
        vertices[i].exists=false;
    for (unsigned int i=0;i!=no_faces;++i)
        if (faces[i].exists)
            for (unsigned int side=0;side!=3;++side)
                vertices[faces[i].corners[side]].exists=true;

    out.regenerated[0]='V';
    for (unsigned int i=0;i!=no_vertices;++i)
    {
        VertexInput& source=vertices[i];
        if (!source.exists) continue;
        unsigned int next=out.vertex_count++;
        source.output=next;
        ExportedVertex& vertex=out.vertices[next];
        std::memcpy(vertex.position,source.position,sizeof(vertex.position));
        std::memcpy(vertex.normal,source.normal,sizeof(vertex.normal));
        std::memcpy(vertex.texcoord,source.texture,sizeof(vertex.texcoord));
        for (unsigned int j=0;j!=source.weight_count;++j)
        {
            const Weight& weight=source.weights[j];
            while (out.group_count<=weight.bone)
            {
                assert(out.group_count<8);
                out.groups[out.group_count].bone=out.group_count;
                ++out.group_count;
            }
            ExportedGroup& group=out.groups[weight.bone];
            ExportedWeight& blend=group.weights[group.count++];
            blend.vertex=next;
            blend.value=weight.value;
        }
    }
    out.regenerated[1]='G';
    out.regenerated[2]='T';
    for (unsigned int i=0;i!=no_faces;++i)
        if (faces[i].exists)
        {
            unsigned short* triangle=out.triangles[out.triangle_count++];
            for (unsigned int side=0;side!=3;++side)
                triangle[side]=static_cast<unsigned short>(vertices[faces[i].corners[side]].output);
        }
    for (unsigned int i=0;i!=no_chunks;++i)
    {
        PreservedChunk& subchunk=chunks[i];
        if (subchunk.parent!=0) ++subchunk.detach_count;
        subchunk.parent=destination;
        out.preserved[out.preserved_count++]=&subchunk;
    }
}

void EmptyAndRemoved()
{
    ExportResult out;
    CopyGeometry(0,0,0,0,0,0,3,8,out);
    assert(out.material==3 && out.vertex_count==0 && out.triangle_count==0 && out.group_count==0);
    assert(std::strcmp(out.regenerated,"VGT")==0 && out.preserved_count==0);

    VertexInput vertices[3];
    std::memset(vertices,0,sizeof(vertices));
    vertices[0].exists=vertices[1].exists=vertices[2].exists=true;
    vertices[2].output=24;
    const FaceInput faces[]={{false,{0,1,2}}};
    CopyGeometry(vertices,3,faces,1,0,0,-12,3,out);
    assert(out.material==-12 && out.vertex_count==0 && out.triangle_count==0);
    assert(!vertices[0].exists && !vertices[1].exists && !vertices[2].exists && vertices[2].output==24);
}

void SparseGroupsAndReparenting()
{
    VertexInput vertices[5];
    std::memset(vertices,0,sizeof(vertices));
    vertices[1].position[0]=42;
    vertices[1].normal[1]=6;
    vertices[1].texture[0]=0.125f;
    vertices[1].texture[1]=0.75f;
    vertices[1].texture[2]=100.0f;
    vertices[1].weights[0].bone=3;
    vertices[1].weights[0].value=0.25f;
    vertices[1].weight_count=1;
    vertices[3].weights[0].bone=0;
    vertices[3].weights[0].value=0.5f;
    vertices[3].weight_count=1;
    vertices[4].weights[0].bone=3;
    vertices[4].weights[0].value=0.75f;
    vertices[4].weight_count=1;
    vertices[2].weights[0].bone=6;
    vertices[2].weight_count=1;
    const FaceInput faces[]={{true,{4,1,3}},{false,{0,2,3}},{true,{3,3,1}}};
    PreservedChunk chunks[]={{4,3,0},{5,0,0}};
    ExportResult out;
    CopyGeometry(vertices,5,faces,3,chunks,2,11,9,out);
    assert(out.material==11 && out.vertex_count==3 && out.triangle_count==2 && out.group_count==4);
    assert(!vertices[0].exists && !vertices[2].exists && vertices[1].output==0 && vertices[3].output==1 && vertices[4].output==2);
    assert(out.vertices[0].position[0]==42 && out.vertices[0].normal[1]==6);
    assert(out.vertices[0].texcoord[0]==0.125f && out.vertices[0].texcoord[1]==0.75f);
    assert(out.triangles[0][0]==2 && out.triangles[0][1]==0 && out.triangles[0][2]==1);
    assert(out.triangles[1][0]==1 && out.triangles[1][1]==1 && out.triangles[1][2]==0);
    assert(out.groups[0].count==1 && out.groups[0].weights[0].vertex==1 && out.groups[0].weights[0].value==0.5f);
    assert(out.groups[1].bone==1 && out.groups[1].count==0 && out.groups[2].bone==2 && out.groups[2].count==0);
    assert(out.groups[3].count==2 && out.groups[3].weights[0].vertex==0 && out.groups[3].weights[1].vertex==2);
    assert(out.groups[3].weights[0].value==0.25f && out.groups[3].weights[1].value==0.75f);
    assert(out.preserved_count==2 && out.preserved[0]==&chunks[0] && out.preserved[1]==&chunks[1]);
    assert(chunks[0].parent==9 && chunks[0].detach_count==1 && chunks[1].parent==9 && chunks[1].detach_count==0);

    CopyGeometry(vertices,5,faces,3,chunks,2,12,4,out);
    assert(chunks[0].parent==4 && chunks[0].detach_count==2 && chunks[1].parent==4 && chunks[1].detach_count==1);
}

} // namespace

int main()
{
    EmptyAndRemoved();
    SparseGroupsAndReparenting();
    std::puts("00acc490_TEST PASS");
    return 0;
}
