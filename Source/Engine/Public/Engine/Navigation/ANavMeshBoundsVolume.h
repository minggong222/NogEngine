/**
 * @file ANavMeshBoundsVolume.h
 * @brief 내비게이션 빌드 영역을 월드에 등록하고 영역 경계를 제공합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FBox.h"
#include "Engine/AActor.h"
#include "ANavMeshBoundsVolume.generated.h"

namespace Engine {

    UCLASS()
    class ANavMeshBoundsVolume final : public Engine::AActor {
        GENERATED_BODY()

    public:
        bool InitializeDefaultComponents() override;
        FBox GetNavigationBounds() const;

    private:
        void OnWorldChanged(Engine::UWorld* PreviousWorld) override;
    };

}
