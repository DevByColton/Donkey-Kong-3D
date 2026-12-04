struct VertexNormalInput
{
    float4 position : SV_POSITION;
    float4 endPosition : ENDPOSITION;
};

struct VertexNormalOutput
{
    float4 position : SV_POSITION;
};

[maxvertexcount(6)]
void main(triangle VertexNormalInput input[3], inout LineStream<VertexNormalOutput> outputStream)
{   
    for (unsigned int vertexIndex = 0; vertexIndex < 3; ++vertexIndex)
    {
        VertexNormalOutput start;
        start.position = input[vertexIndex].position;

        VertexNormalOutput end;
        end.position = input[vertexIndex].endPosition;

        outputStream.Append(start);
        outputStream.Append(end);
        outputStream.RestartStrip();
    }
}