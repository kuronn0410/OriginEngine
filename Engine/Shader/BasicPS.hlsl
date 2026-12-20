
struct VSOutput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
    float3 normal : NORMAL;
};

Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);

// SV_TARGET:戻り値をレンダーターゲットへの出力として扱うことを指定している
//DXGI_FORMAT_R8G8B8A8_UNORM：データの格納形式としているためfloat4はRGBAの4チャンネルで表現される
float4 main(VSOutput input) : SV_TARGET
{
    return texture0.Sample(sampler0, input.uv);
    //return float4(input.normal.x, input.normal.y, input.normal.z, 1.0f);
}