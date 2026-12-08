/**
 * @file ASkyDomeActor.cpp
 * @brief 파노라마 하늘을 표현하는 컴포넌트를 장면 배치용 액터에 연결합니다.
 * @ingroup Engine
 */

#include "Engine/ASkyDomeActor.h"

#include "CoreUObject/Reflection/NewObject.h"
#include "Engine/Component/USkyDomeComponent.h"

namespace Engine {

    bool Engine::ASkyDomeActor::InitializeDefaultComponents() {
        if (!GetComponents().empty()) {
            return false;
        }

        auto Component{CoreUObject::NewObject<Engine::USkyDomeComponent>()};
        Component->SetName("SkyDomeComponent");

        return AddComponent(std::move(Component));
    }

}
