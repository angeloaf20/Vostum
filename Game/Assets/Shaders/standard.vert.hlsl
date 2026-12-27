cbuffer VS_PerObjectCB : register(b0)
{
    row_major float4x4 world;
};

cbuffer VS_PerFrameCB : register(b1)
{
    row_major float4x4 view;
    row_major float4x4 proj;
};

struct VertexIn
{
    float3 pos : POSITION;
    float3 norm : NORMAL;
    float2 tex : TEXCOORD;
};

struct VertexOut
{
    float4 pos : SV_Position;
};

VertexOut main( VertexIn input ) 
{
    VertexOut output = (VertexOut)0;
    
    output.pos = float4(input.pos, 1.0);
    output.pos = mul(output.pos, world);
    output.pos = mul(output.pos, view);
    output.pos = mul(output.pos, proj);
    
	return output;
}