/**
 * @file FDrawVertex.h
 * @brief 디버그 도형을 렌더러에 전달할 때 사용하는 위치·색상 정점 형식입니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"
#include "Core/Math/FVector4.h"

namespace Engine {

    struct FDrawVertex {
        FVector mPosition{};
        FVector4 mColor{};
    };

}
