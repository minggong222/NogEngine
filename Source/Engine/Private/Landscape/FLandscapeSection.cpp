/**
 * @file FLandscapeSection.cpp
 * @brief 지형 컴포넌트가 사용하는 섹션의 격자 위치를 나타냅니다.
 * @ingroup Engine
 */

#include "Engine/Landscape/FLandscapeSection.h"

namespace Engine {

    FLandscapeSection::FLandscapeSection(Uint32 X, Uint32 Y)
		: mX{ X },
		  mY{ Y } {
    }

    Uint32 FLandscapeSection::GetX() const {
        return mX;
    }

    Uint32 FLandscapeSection::GetY() const {
        return mY;
    }

}
