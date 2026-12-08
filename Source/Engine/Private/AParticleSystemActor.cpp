/**
 * @file AParticleSystemActor.cpp
 * @brief 월드에 배치할 수 있도록 파티클 시스템 컴포넌트를 액터로 노출합니다.
 * @ingroup Engine
 */

#include "Engine/AParticleSystemActor.h"
#include "Engine/Component/UParticleSystemComponent.h"
#include "CoreUObject/Reflection/NewObject.h"

#include <utility>

namespace Engine {

    Engine::AParticleSystemActor::AParticleSystemActor() = default;

    Engine::AParticleSystemActor::~AParticleSystemActor() = default;

    bool Engine::AParticleSystemActor::InitializeDefaultComponents() {
        if (!GetComponents().empty()) {
            return false;
        }

        auto Component{CoreUObject::NewObject<Engine::UParticleSystemComponent>()};

        Component->SetName("ParticleSystemComponent");

        return AddComponent(std::move(Component));
    }

    Engine::UParticleSystemComponent* Engine::AParticleSystemActor::GetParticleSystemComponent() const {
        return static_cast<Engine::UParticleSystemComponent*>(FindDefaultComponent(Engine::UParticleSystemComponent::StaticClass(), Core::FName{"ParticleSystemComponent"}));
    }

}
