/**
 * @file ASkyAtmosphereActor.cpp
 * @brief 대기 산란 설정을 장면에 배치할 수 있는 액터로 제공합니다.
 * @ingroup Engine
 */

#include "Engine/ASkyAtmosphereActor.h"

#include "CoreUObject/Reflection/NewObject.h"
#include "Engine/Component/USkyAtmosphereComponent.h"

namespace Engine {

    bool Engine::ASkyAtmosphereActor::InitializeDefaultComponents() {
        if (!GetComponents().empty()) {
            return false;
        }

        auto Component{CoreUObject::NewObject<Engine::USkyAtmosphereComponent>()};
        Component->SetName("SkyAtmosphereComponent");

        return AddComponent(std::move(Component));
    }

}
