/**
 * @file FEditorSectionWidget.cpp
 * @brief 에디터 속성 그룹의 헤더와 접을 수 있는 본문을 표시합니다.
 * @ingroup Editor
 */

#include "Editor/Widget/FEditorSectionWidget.h"

using namespace Editor;

FEditorSectionWidget::FEditorSectionWidget(const char* Label, ImGuiTreeNodeFlags Flags)
	: FEditorWidget{Label},
	  mLabel{Core::FString{Label} + "###Header"},
	  mFlags{Flags} {
}

bool FEditorSectionWidget::DrawHeader(const char* Label, ImGuiTreeNodeFlags Flags) {
    FEditorSectionWidget Section{Label, Flags};
    Section.Draw(0.0f);

    return Section.mExpanded;
}

void FEditorSectionWidget::DrawContent(float) {
    mExpanded = ImGui::CollapsingHeader(mLabel.c_str(), mFlags);
}
