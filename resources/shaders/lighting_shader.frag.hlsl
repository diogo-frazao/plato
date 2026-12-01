Texture2D u_texture : register(t0, space2);
SamplerState u_sampler : register(s0, space2);

cbuffer LightingShaderData : register(b0, space3)
{
    float2 lightTopCenterPositionInScreenSpace;
    float lightRadius;
    float renderScale;
}

struct PSInput
{
    float4 v_pos : SV_Position;
    float4 v_color : COLOR0;
    float2 v_uv : TEXCOORD0;
};

struct PSOutput
{
    float4 o_color : SV_Target0;
};

PSOutput main(PSInput input)
{
    PSOutput output;
    float4 pixel = u_texture.Sample(u_sampler, input.v_uv) * input.v_color;
    
    if (pixel.a < 0.5f)
    {
        output.o_color = float4(0.f, 0.f, 0.f, 0.f);
        return output;
    }
    
    uint textureWidth = 0;
    uint textureHeight = 0;
    u_texture.GetDimensions(textureWidth, textureHeight);
    float2 texelSize = float2((1.f / textureWidth), (1.f / textureHeight));
    
    bool isTopPixelFree = u_texture.Sample(u_sampler, float2(input.v_uv.x, input.v_uv.y - texelSize.y)).a < 0.5f;
    bool isRightPixelFree = u_texture.Sample(u_sampler, float2(input.v_uv.x + texelSize.x, input.v_uv.y)).a < 0.5f;
    bool isBottomPixelFree = u_texture.Sample(u_sampler, float2(input.v_uv.x, input.v_uv.y + texelSize.y)).a < 0.5f;
    bool isLeftPixelFree = u_texture.Sample(u_sampler, float2(input.v_uv.x - texelSize.x, input.v_uv.y)).a < 0.5f;
    bool isEdgePixel = isTopPixelFree || isRightPixelFree || isBottomPixelFree || isLeftPixelFree;
    
    float2 pixelPositionScreenSpaceOriginalSize = floor(input.v_pos.xy / renderScale) + 0.5f;
    float distanceToLight = distance(pixelPositionScreenSpaceOriginalSize, lightTopCenterPositionInScreenSpace);
    bool isAffectByLight = distanceToLight < lightRadius;
    
    if (isEdgePixel && isAffectByLight)
    {
        float3 lightColor = float3(1.f, 1.f, 0.f);
        
        float intensityFactor = 1.f - (distanceToLight / lightRadius);
        pixel.rgb = lerp(pixel.rgb, lightColor, intensityFactor);
    }
    
    output.o_color = pixel;
    return output;
}
