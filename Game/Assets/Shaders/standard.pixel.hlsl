struct PixelIn
{
    float4 pos : SV_Position;
};

float4 main(PixelIn input) : SV_TARGET
{
    return float4(0.1, 0.1, 0.2, 1.0);

}