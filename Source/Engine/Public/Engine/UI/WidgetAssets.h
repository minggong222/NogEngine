/**
 * @file WidgetAssets.h
 * @brief 위젯 에셋의 기본 초기화와 타입별 생성·로드 호출을 에셋 매니저에 연결합니다.
 * @ingroup Engine
 */

#pragma once

#include "Core/Types.h"

#include <filesystem>

namespace Asset {
	class FAssetManager;
}

namespace Engine {

	class UWidgetAsset;

	// 위젯 UI 에셋 종류를 에셋 관리자에 등록
	bool RegisterWidgetAssetTypes(Asset::FAssetManager& Assets);

	// 위젯 UI 에셋을 로드해 캐시된 비소유 포인터 반환
	Engine::UWidgetAsset* LoadWidgetAsset(Asset::FAssetManager& Assets, const std::filesystem::path& Path, Core::FString& Error);

	// 기본 로딩 화면 구성의 새 위젯 UI 에셋 생성
	Engine::UWidgetAsset* CreateWidgetAsset(Asset::FAssetManager& Assets, const std::filesystem::path& Directory, const Core::FString& Name, std::filesystem::path& Path, Core::FString& Error);

}
