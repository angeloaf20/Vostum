cbuffer PerObject : register(b0)
{
    float4x4 world;
};

cbuffer PerFrame : register(b1)
{
    float4x4 view;
    float4x4 proj;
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