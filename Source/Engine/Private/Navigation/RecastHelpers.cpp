/**
 * @file RecastHelpers.cpp
 * @brief 엔진과 Recast/Detour의 좌표계 및 내비게이션 보조 값을 변환합니다.
 * @ingroup Engine
 */

#include "Navigation/RecastHelpers.h"

namespace Engine {

    FVector ToRecastPosition(const FVector& Position) {
        return {-Position.x, Position.z, -Position.y};
    }

    FVector FromRecastPosition(const float* Position) {
        return {-Position[0], -Position[2], Position[1]};
    }

}
