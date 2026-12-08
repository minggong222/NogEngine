/**
 * @file FEditorColorInputWidget.cpp
 * @brief 색상 속성을 색 선택 UI에서 편집할 수 있게 합니다.
 * @ingroup Editor
 */

#include "Editor/Widget/FEditorColorInputWidget.h"
#include "Core/Math/FVector4.h"

#include <imgui.h>

using namespace Editor;

FEditorColorInputWidget::FEditorColorInputWidget(const char* Label, FVector4& Value)
	: FEditorWidget{Label},
	  mLabel{Core::FString{Label} + "###Value"},
	  mValue{Value} {
}

bool FEditorColorInputWidget::EditValue(const char* Label, FVector4& Value) {
    FEditorColorInputWidget Input{Label, Value};
    Input.Draw(0.0f);

    return Input.mChanged;
}

void FEditorColorInputWidget::DrawContent(float) {
    float Color[]{mValue.x, mValue.y, mValue.z, mValue.w};
    mChanged = ImGui::ColorEdit4(mLabel.c_str(), Color);

    if (mChanged) {
        mValue = {Color[0], Color[1], Color[2], Color[3]};
    }
}
