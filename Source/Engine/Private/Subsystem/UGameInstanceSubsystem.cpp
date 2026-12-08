/**
 * @file UGameInstanceSubsystem.cpp
 * @brief 게임 인스턴스 수명에 연결되어 월드 변경과 프레임 갱신을 받아들이는 기반입니다.
 * @ingroup Engine
 */

#include "Engine/Subsystem/UGameInstanceSubsystem.h"
#include "Engine/UGameInstance.h"
#include "CoreUObject/Reflection/Cast.h"

namespace Engine {

	Engine::UGameInstance* UGameInstanceSubsystem::GetGameInstance() const {
		return CoreUObject::Cast<Engine::UGameInstance>(GetOuter());
	}

	void UGameInstanceSubsystem::OnWorldChanged(Engine::UWorld* PreviousWorld, Engine::UWorld* NextWorld) {
		(void)PreviousWorld;
		(void)NextWorld;
	}

	void UGameInstanceSubsystem::Tick(float DeltaTime) {
		(void)DeltaTime;
	}

}
