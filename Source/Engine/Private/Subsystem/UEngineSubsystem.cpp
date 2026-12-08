/**
 * @file UEngineSubsystem.cpp
 * @brief 엔진 수명에 연결된 서브시스템에서 소유 엔진을 조회합니다.
 * @ingroup Engine
 */

#include "Engine/Subsystem/UEngineSubsystem.h"
#include "CoreUObject/Reflection/Cast.h"
#include "Engine/Engine.h"

namespace Engine {

    Engine::UEngine* UEngineSubsystem::GetEngine() const {
        return CoreUObject::Cast<Engine::UEngine>(GetOuter());
    }

}
