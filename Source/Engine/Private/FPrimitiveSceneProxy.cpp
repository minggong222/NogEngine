/**
 * @file FPrimitiveSceneProxy.cpp
 * @brief 프리미티브의 기본 정점 팩토리 선택을 렌더 경계에 제공합니다.
 * @ingroup Engine
 */

#include "Engine/FPrimitiveSceneProxy.h"

using namespace Engine;

FPrimitiveSceneProxy::~FPrimitiveSceneProxy() = default;

EVertexFactoryType FPrimitiveSceneProxy::GetVertexFactoryType() const {
    return EVertexFactoryType::Static;
}

