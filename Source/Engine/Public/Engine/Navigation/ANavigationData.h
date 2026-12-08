/**
 * @file ANavigationData.h
 * @brief 월드와 연결되는 내비게이션 데이터 액터의 공통 기반입니다.
 * @ingroup Engine
 */

#pragma once

#include "Engine/AActor.h"
#include "Core/Math/FBox.h"
#include "Engine/Navigation/NavigationPath.h"
#include "ANavigationData.generated.h"

namespace Engine {

    class FPrimitiveDrawInterface;

    UCLASS(Abstract)
    class ANavigationData : public Engine::AActor {
        GENERATED_BODY()

    public:
        virtual bool BuildNavigation(const Core::TArray<FBox>& Bounds, Core::FString& Error) = 0;
        virtual Engine::FNavigationPath FindPath(const FVector& Start, const FVector& Goal) const = 0;
        virtual void DrawNavigation(Engine::FPrimitiveDrawInterface& DrawInterface) const = 0;

    private:
        void OnWorldChanged(Engine::UWorld* PreviousWorld) override;
    };

}
