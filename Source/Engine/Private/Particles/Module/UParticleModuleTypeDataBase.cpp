/**
 * @file UParticleModuleTypeDataBase.cpp
 * @brief 이미터 유형별 설정과 런타임 인스턴스 생성의 공통 계약을 제공합니다.
 * @ingroup Engine
 */

#include "Engine/Particles/Module/UParticleModuleTypeDataBase.h"
#include "Engine/Particles/FParticleEmitterInstance.h"

namespace Engine {

    Engine::UParticleModuleTypeDataBase::UParticleModuleTypeDataBase() = default;

    Engine::UParticleModuleTypeDataBase::~UParticleModuleTypeDataBase() = default;

    Engine::EParticleModuleType Engine::UParticleModuleTypeDataBase::GetModuleType() const {
        return Engine::EParticleModuleType::TypeData;
    }

    std::unique_ptr<Engine::FParticleEmitterInstance> Engine::UParticleModuleTypeDataBase::CreateInstance(const Engine::UParticleEmitter&, Engine::UParticleSystemComponent&) const {
        return nullptr;
    }

}
