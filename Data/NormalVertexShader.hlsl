cbuffer ModelViewNormalData : register(b0)
{
    matrix model;
    matrix view;
    matrix projection;
    matrix normalModelView;
};

struct VertexNormalInput
{
    float3 position : POSITION;
    float3 normal : NORMAL;
};

struct VertexNormalOutput
{
    float4 position : SV_POSITION;
    float4 endPosition : ENDPOSITION;
};

VertexNormalOutput main(VertexNormalInput input)
{
    float4 position = float4(input.position, 1.f);
    position = mul(position, model);
    position = mul(position, view);
    float4 positionView = position;
    position = mul(position, projection);

    float3 normalView = normalize(mul(input.normal, (float3x3)normalModelView));

    VertexNormalOutput output;
    output.position = position;
    output.endPosition = mul(float4(positionView.xyz + normalize(normalView) * 0.25f, 1.f), projection);

    return output;
}