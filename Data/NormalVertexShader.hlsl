struct VertexNormalInput
{
    float4 position : POSITION;
    float4 normal : NORMAL;
};

struct VertexNormalOutput
{
    float4 position : SV_POSITION;
    float4 normal : NORMAL;
};

VertexNormalOutput main(VertexNormalInput input)
{
    VertexNormalOutput output;

    output.position = input.position;
    output.normal = input.normal;

    return output;
}