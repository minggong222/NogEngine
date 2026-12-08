/**
 * @file ESlateVisibility.h
 * @brief 런타임 UI의 렌더링 여부와 히트 테스트 참여 여부를 표현합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/Reflection/TNativeEnum.h"
#include "ESlateVisibility.generated.h"

namespace Engine {

	// 위젯의 표시 및 입력 히트 테스트 상태
	UENUM()
	enum class ESlateVisibility : Uint8 {
		Visible,
		Collapsed,
		Hidden,
		HitTestInvisible
	};

}
