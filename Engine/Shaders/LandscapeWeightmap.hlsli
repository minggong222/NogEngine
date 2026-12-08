/**
 * @file LandscapeWeightmap.hlsli
 * @brief 지형 레이어 혼합에 사용하는 가중치맵과 채널 매핑의 셰이더 바인딩입니다.
 */

#ifndef NogLandscapeWeightmapIncluded
#define NogLandscapeWeightmapIncluded

// Renderer의 FLandscapeWeightmapConstants와 같은 순서로 배치합니다.
cbuffer LandscapeWeightmapConstants : register(b8) {
    uint4 LandscapeChannelsByMaterialLayer;
    float2 LandscapeInverseWeightmapSize;
    uint LandscapeWeightmapEnabled;
    uint LandscapeWeightmapPadding;
    float4 LandscapeLayerTilesPerMeter;
};

float2 GetLandscapeLayerTilingUV(float2 WorldXY, uint LayerIndex) {
    return WorldXY * LandscapeLayerTilesPerMeter[LayerIndex];
}

#endif
