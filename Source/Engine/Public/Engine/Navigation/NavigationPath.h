/**
 * @file NavigationPath.h
 * @brief 경유점과 완전·부분 경로 및 실패 상태를 담는 반환 계약입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"
#include "Core/Types.h"

namespace Engine {

    enum class ENavigationPathStatus : Uint8 {
        NotBuilt,
        StartOutsideNavMesh,
        GoalOutsideNavMesh,
        Unreachable,
        Partial,
        Complete,
        QueryLimitExceeded,
        Failed
    };

    struct FNavigationPath {
        Engine::ENavigationPathStatus mStatus{Engine::ENavigationPathStatus::NotBuilt};
        Core::TArray<FVector> mPoints{};
    };

}
