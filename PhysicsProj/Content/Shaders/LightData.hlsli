/**
 * @file LightData.hlsli
 * @brief CPU에서 업로드한 광원과 타일별 광원 목록의 GPU 자료 구조 및 슬롯을 정의합니다. PhysicsProj의 프로젝트 셰이더 경로에서 사용합니다.
 */

#ifndef NogLightDataIncluded
#define NogLightDataIncluded

struct FLight {
    float4 mPositionAndRadius;
    float4 mDirectionAndType;
    float4 mColorAndIntensity;
    float4 mFalloffAndCones;
    float4 mShadowInfo;
};

#endif
