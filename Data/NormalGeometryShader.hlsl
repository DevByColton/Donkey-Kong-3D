#define MAGNITUDE 0.4f

struct VertexNormal
{
    float4 position : SV_POSITION;
    float4 normal : NORMAL;
};

struct VertexNormalOutput
{
    float4 position : SV_POSITION;
};

[maxvertexcount(3)]
void main(triangle VertexNormal input[3], inout TriangleStream<VertexNormalOutput> outputStream)
{
    //
    // NOTE: Assumes clip space
    //
    VertexNormalOutput point0;
    point0.position = input[0].position;
    VertexNormalOutput point1;
    point1.position = input[0].position + (input[0].normal * MAGNITUDE);
    outputStream.Append(point0);
    outputStream.Append(point1);

    VertexNormalOutput point2;
    point2.position = input[1].position;
    VertexNormalOutput point3;
    point3.position = input[1].position + (input[1].normal * MAGNITUDE);
    outputStream.Append(point2);
    outputStream.Append(point3);

    VertexNormalOutput point4;
    point4.position = input[2].position;
    VertexNormalOutput point5;
    point5.position = input[2].position + (input[2].normal * MAGNITUDE);
    outputStream.Append(point4);
    outputStream.Append(point5);

    outputStream.RestartStrip();
}