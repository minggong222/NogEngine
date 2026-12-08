/**
 * @file ActorTransformMenu.cpp
 * @brief 현재 선택의 이동 잠금 상태를 에디터 변환 메뉴에 연결합니다.
 * @ingroup Editor
 */

#include "Widget/ActorTransformMenu.h"
#include "Editor/FEditorContext.h"

#include <imgui.h>

namespace Editor::ActorTransformMenu {

    void Draw(Editor::FEditorContext& Context) {
        if (ImGui::BeginMenu("Transform", !Context.GetSelectedActors().empty())) {
            if (ImGui::MenuItem("Lock Item Movement", nullptr, Context.HasSelectedTransformLockedActors(), Context.CanEditWorld() && !Context.IsSceneEditActive())) {
                Context.ToggleSelectedActorsTransformLock();
            }

            ImGui::EndMenu();
        }
    }

}
