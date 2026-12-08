/**
 * @file FEditorContextWidget.cpp
 * @brief 패널과 에디터 작업 사이에서 사용할 편집 컨텍스트를 전달합니다.
 * @ingroup Editor
 */

#include "Editor/Widget/FEditorContextWidget.h"

#include <utility>

using namespace Editor;

FEditorContextWidget::FEditorContextWidget(FEditorContext* Context, Core::FString Id)
	: FEditorWidget{std::move(Id)},
	  mContext{Context} {
}

FEditorContextWidget::~FEditorContextWidget() = default;

FEditorContext* FEditorContextWidget::GetEditorContext() const {
    return mContext;
}

void FEditorContextWidget::SetEditorContext(FEditorContext* Context) {
    if (Context != nullptr) {
        mContext = Context;
    }
}

bool FEditorContextWidget::UsesContentRegion() const {
    return true;
}
