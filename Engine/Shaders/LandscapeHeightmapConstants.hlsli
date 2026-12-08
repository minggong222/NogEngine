/**
 * @file LandscapeHeightmapConstants.hlsli
 * @brief 지형 타일의 높이맵 좌표, 높이 인코딩과 LOD에 사용할 상수 바인딩을 정의합니다.
 */

#ifndef NogLandscapeHeightmapConstantsIncluded
#define NogLandscapeHeightmapConstantsIncluded

cbuffer LandscapeHeightmapConstants : register(b6) {
    float4 LandscapeHeightmapOriginAndQuadsPerMeter;
    float2 LandscapeHeightRange;
    float LandscapeHoleMaskQuads;
    float LandscapeCollisionTessFlag;
};

#endif
