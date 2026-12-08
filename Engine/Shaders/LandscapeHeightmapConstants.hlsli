#ifndef NogLandscapeHeightmapConstantsIncluded
#define NogLandscapeHeightmapConstantsIncluded

cbuffer LandscapeHeightmapConstants : register(b6) {
    float4 LandscapeHeightmapOriginAndQuadsPerMeter;
    float2 LandscapeHeightRange;
    float LandscapeHoleMaskQuads;
    float LandscapeCollisionTessFlag;
};

#endif
