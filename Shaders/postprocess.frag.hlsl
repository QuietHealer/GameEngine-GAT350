#include "Lighting.hlsli"
#include "uniforms.hlsli"

Texture2D<float4> base_texture : register(t0, FRAGMENT_TEXTURE_SPACE);
SamplerState base_sampler : register(s0, FRAGMENT_TEXTURE_SPACE);

cbuffer MaterialUniforms : register(MATERIAL_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Material material;
}

struct Input
{
    float2 texcoord : TEXCOORD0;
    float4 position : SV_Position;
};

float4 main(Input input) : SV_Target0
{    
    float3 color = base_texture.Sample(base_sampler, input.texcoord).rgb;
    
    float avg = (color.r + color.g + color.b) / 3;
    color = float3(avg, avg, avg);
    
    color *= material.baseColor.rgb;
    
    color *= material.params[1];
    

    return float4(color, 1);
}
