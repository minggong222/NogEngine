/**
 * @file UParticleModuleEventReceiverKillAll.cpp
 * @brief 수신한 이벤트에 맞춰 이미터의 활성 입자를 제거합니다.
 * @ingroup Engine
 */

#include "Engine/Particles/Module/UParticleModuleEventReceiverKillAll.h"
#include "Engine/Particles/FParticleEmitterInstance.h"

namespace Engine {

    Engine::UParticleModuleEventReceiverKillAll::UParticleModuleEventReceiverKillAll() {
        SetName("Event Receiver Kill All");
    }

    Engine::UParticleModuleEventReceiverKillAll::~UParticleModuleEventReceiverKillAll() = default;

    void Engine::UParticleModuleEventReceiverKillAll::ProcessEvent(Engine::FParticleEmitterInstance& Owner, const Engine::FParticleEventData&) const {
        Owner.KillAllParticles();

        if (mStopSpawning) {
            Owner.mSpawningEnabled = false;
        }
    }

}
