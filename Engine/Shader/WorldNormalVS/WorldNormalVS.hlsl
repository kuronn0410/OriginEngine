struct VSInput
{
    float3 position : POSITION;
    float2 uv : TEXCOORD0;
    float3 normal : NORMAL;
};

struct VSOutput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
    float3 normal : NORMAL;
};
cbuffer Transform : register(b0)
{
    row_major float4x4 world;
    row_major float4x4 view;
    row_major float4x4 projection;
};

VSOutput main(VSInput input)
{
    VSOutput output;
    /*座標変換*/
    //x, y, z, w:wは行列による平行移動の影響を受けるかどうか
    float4 position = float4(input.position, 1.0f);

    position = mul(position, world); //モデル座標をワールド座標へ変換
    position = mul(position, view); //ワールド座標をビュー座標へ変換
    position = mul(position, projection); //ビュー座標をクリップ座標へ変換
    
    output.position = position;
    /*UV変換*/
    output.uv = input.uv;
    /*法線変換*/
    //法線ベクトルは平行移動の影響を受けないのでw=0にする
    float4 normal = float4(input.normal, 0.0f);
    normal = mul(normal, world);
    output.normal = normalize(normal.xyz); //正規化して単位ベクトルにする
    return output;
}