/**
 * @file FEditorColorInputWidget.h
 * @brief 색상 속성을 색 선택 UI에서 편집할 수 있게 합니다.
 * @ingroup Editor
 */

#pragma once

#include "Editor/Widget/FEditorWidget.h"

struct FVector4;

namespace Editor {
    class FEditorColorInputWidget final : public Editor::FEditorWidget {
    private:
        FEditorColorInputWidget(const char* Label, FVector4& Value);

    public:
        static bool EditValue(const char* Label, FVector4& Value);

    private:
        void DrawContent(float DeltaTime) override;

    private:
        Core::FString mLabel{};
        FVector4& mValue;
        bool mChanged{};
    };
}
