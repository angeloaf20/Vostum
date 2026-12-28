Texture2D shaderTexture : register(t0);
SamplerState SampleType : register(s0);

cbuffer PS_PerObjectCB : register(b0)
{
    float4 objectColor;
};

cbuffer PS_PerFrameCB : register(b1)
{
    float4 lightColor;
    float3 lightPosition;
    float3 viewPosition;
};

struct PixelIn
{
    float4 position : SV_Position;
    float3 pixelPos : POSITION;
    float3 normal : NORMAL;
    float2 texcoord : TEXCOORD;
};

float4 main(PixelIn input) : SV_TARGET
{
    float ambientStrength = 0.1;
    float3 ambient = ambientStrength * lightColor;
    
    float3 norm = normalize(input.normal);
    float3 lightdir = normalize(lightPosition - input.pixelPos);
    float diff = max(dot(norm, lightdir), 0.);
    float3 diffuse = diff * lightColor;
    
    //float specularStrength = 0.5;
    //float3 viewDir = normalize(input.PixelPosition);
    //float3 reflectDir = reflect(-lightdir, norm);
    //float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    //float3 specular = specularStrength * spec * lightColor;
    
    float3 finalLight = (ambient + diffuse) * objectColor.rgb;
    
    return float4(finalLight, 1.0);
}