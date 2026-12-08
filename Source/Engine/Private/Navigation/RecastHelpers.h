/**
 * @file RecastHelpers.h
 * @brief 엔진과 Recast/Detour의 좌표계 및 내비게이션 보조 값을 변환합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"

namespace Engine {

    FVector ToRecastPosition(const FVector& Position);
    FVector FromRecastPosition(const float* Position);

}
