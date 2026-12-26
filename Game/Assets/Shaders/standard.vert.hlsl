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
    
	return output;
}