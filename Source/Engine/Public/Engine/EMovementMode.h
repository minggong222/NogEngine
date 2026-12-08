/**
 * @file EMovementMode.h
 * @brief 캐릭터 이동 코드에서 사용하는 이동 상태를 나타냅니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/ReflectionMacros.h"
#include "Core/Types.h"
#include "CoreUObject/Reflection/TNativeEnum.h"
#include "EMovementMode.generated.h"

namespace Engine {

	// 캐릭터 이동 컴포넌트의 현재 이동 상태
	UENUM()
	enum class EMovementMode : Uint8 {
		None,
		Walking,
		Falling,
		Flying
	};

}
