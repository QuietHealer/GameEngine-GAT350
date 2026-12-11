#include "Lighting.hlsli"
#include "uniforms.hlsli"
#include "utils.hlsli"

Texture2D<float4> base_texture : register(t0, FRAGMENT_TEXTURE_SPACE);
SamplerState base_sampler : register(s0, FRAGMENT_TEXTURE_SPACE);

cbuffer MaterialUniforms : register(MATERIAL_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Material material;
}

cbuffer FrameUniforms : register(FRAME_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Frame frame;
}

struct Input
{
    float2 texcoord : TEXCOORD0;
    float4 position : SV_Position;
};

float4 main(Input input) : SV_Target0
{
    float2 uv = input.texcoord;
    
    if (material.iParams[0] & WAVE)
    {
        uv.x = uv.x + sin((frame.time * 3) + (uv.y * 20)) * 0.01;
    
        uv = floor(uv * 300.0) / 300.0;
    }
    
    float3 color = base_texture.Sample(base_sampler, uv).rgb;


    if (material.iParams[0] & GRAYSCALE)
    {
        color *= dot(color, float3(0.299, 0.2, 0.2));
    }

    if (material.iParams[0] & INVERT)
    {
        color = float3(1, 1, 1) - color;
    }
    
    if (material.iParams[0] & TINT)
    {
        color *= material.baseColor.rgb;
    }
        
    //if (material.iParams[0] & )
    //color *= material.params[1];
    
    if (material.iParams[0] & VIGNETTE)
    {
    if (fmod(input.position.y, 5.0) < 2.0) color *= 0.5;
    }
    
    if (material.iParams[0] & SCANLINE)
    {
        float d = distance(uv, float2(0.5, 0.5));
        color *= 1.0 - smoothstep(0.3, 0.8, d);
    }
    
    if (material.iParams[0] & POSTERIZE)
    {
        float levels = max(2.0, (float) 5);
        color = floor(color * (levels - 1.0) + 0.5) / (levels - 1.0);
    }
    
    if (material.iParams[0] & GRAIN)
    {
        float noise = Random(input.position.xy + frame.time);
        color += (noise - 0.5) * 0.25;
    }

    return float4(color, 1);
}
