/**
 * @file MaterialGraphShader.h
 * @brief 머티리얼 그래프 표현식을 HLSL로 생성하고 컴파일 오류를 원본 노드로 역추적합니다.
 * @ingroup Renderer
 */

#pragma once

#include "Asset/MaterialGraph/FMaterialGraph.h"

namespace Renderer::MaterialGraphShader {
    Core::FString Generate(const Asset::FMaterialGraphProgram& Program);
    Uint32 FindErrorExpression(const Asset::FMaterialGraphProgram& Program, const Core::FString& Diagnostics);
}
