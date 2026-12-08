/**
 * @file ANavigationData.cpp
 * @brief 월드와 연결되는 내비게이션 데이터 액터의 공통 기반입니다.
 * @ingroup Engine
 */

#include "Engine/Navigation/ANavigationData.h"

#include "Engine/Navigation/UNavigationSystem.h"
#include "Engine/UWorld.h"

namespace Engine {

    void ANavigationData::OnWorldChanged(Engine::UWorld* PreviousWorld) {
        if (auto* NavigationSystem{PreviousWorld != nullptr ? PreviousWorld->GetSubsystem<Engine::UNavigationSystem>() : nullptr}; NavigationSystem != nullptr) {
            NavigationSystem->UnregisterNavData(*this);
        }

        if (auto* NavigationSystem{GetWorld() != nullptr ? GetWorld()->GetSubsystem<Engine::UNavigationSystem>() : nullptr}; NavigationSystem != nullptr) {
            NavigationSystem->RegisterNavData(*this);
        }
    }

}
