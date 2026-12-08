/**
 * @file UPathFollowingComponent.h
 * @brief 내비게이션 경로의 다음 지점으로 캐릭터를 이동시키고 완료·실패 상태를 관리합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Math/FVector.h"
#include "CoreUObject/TObjectRef.h"
#include "Engine/Component/UActorComponent.h"
#include "UPathFollowingComponent.generated.h"

namespace Engine {

	class ACharacter;
	class FPrimitiveDrawInterface;

	enum class EPathFollowingStatus : Uint8 {
		Idle,
		Moving,
		Arrived,
		Blocked
	};

	UCLASS()
	class UPathFollowingComponent final : public Engine::UActorComponent {
		GENERATED_BODY()

	public:
		UPathFollowingComponent();

	public:
		bool RequestMove(Engine::ACharacter& Character, const FVector& Goal);
		Engine::EPathFollowingStatus Advance(Engine::ACharacter& Character, float DeltaTime);
		void CancelMove();

		void DrawMovementPath(Engine::FPrimitiveDrawInterface& DrawInterface, float Thickness) const;

	private:
		CoreUObject::TObjectRef<Engine::ACharacter> mMovingCharacter{};
		Core::TArray<FVector> mPoints{};
		Index_t mPointIndex{};
		float mBestDistance{};
		float mTimeWithoutProgress{};
	};

}
