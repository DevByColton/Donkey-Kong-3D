cbuffer ModelViewProjectionData : register(b0)
{
    matrix mvp;
};

struct VertexShaderInput
{
    float3 position : POSITION;
    float3 color : COLOR;
    float2 texCoord : TEXCOORD;
};

struct VertexShaderOutput
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
    float2 texCoord : TEXCOORD;
};

VertexShaderOutput main(VertexShaderInput input)
{
    float4 position = float4(input.position, 1.f);
    position = mul(position, mvp);
    
    VertexShaderOutput output;
    output.position = position;
    output.color = float4(input.color, 1.f);
    output.texCoord = input.texCoord;

    return output;
}