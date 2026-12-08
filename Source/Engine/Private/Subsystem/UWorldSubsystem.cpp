/**
 * @file UWorldSubsystem.cpp
 * @brief 월드 수명에 연결된 서브시스템에서 소유 월드를 조회합니다.
 * @ingroup Engine
 */

#include "Engine/Subsystem/UWorldSubsystem.h"
#include "CoreUObject/Reflection/Cast.h"
#include "Engine/UWorld.h"

namespace Engine {

    Engine::UWorld* UWorldSubsystem::GetWorld() const {
        return CoreUObject::Cast<Engine::UWorld>(GetOuter());
    }

}
