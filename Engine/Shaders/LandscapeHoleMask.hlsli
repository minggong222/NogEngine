/**
 * @file LandscapeHoleMask.hlsli
 * @brief 지형 구멍 마스크를 읽어 가려야 할 표면 픽셀을 판별합니다.
 */

#ifndef NogLandscapeHoleMaskIncluded
#define NogLandscapeHoleMaskIncluded

#include "LandscapeHeightmapConstants.hlsli"

Texture2D<uint> LandscapeHoleMask : register(t20);

void ApplyNogPixelCoverage(float2 QuadPosition) {
    const int2 Quad = clamp(int2(floor(QuadPosition)), 0, int(LandscapeHoleMaskQuads) - 1);
    const float2 InQuad = saturate(QuadPosition - float2(Quad));
    const bool FirstTriangle = LandscapeCollisionTessFlag != 0.0f
        ? InQuad.y >= InQuad.x
        : InQuad.x + InQuad.y <= 1.0f;
    const uint HoleBit = FirstTriangle ? 1u : 2u;
    if ((LandscapeHoleMask.Load(int3(Quad, 0)) & HoleBit) != 0u) {
        discard;
    }
}

#endif
