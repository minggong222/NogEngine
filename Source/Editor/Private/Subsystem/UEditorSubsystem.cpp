/**
 * @file UEditorSubsystem.cpp
 * @brief 에디터 범위 서브시스템에서 소유 에디터 엔진을 조회하는 공통 경로를 제공합니다.
 * @ingroup Editor
 */

#include "Editor/Subsystem/UEditorSubsystem.h"
#include "Editor/EditorEngine.h"
#include "CoreUObject/Reflection/Cast.h"

namespace Editor {

    Editor::UEditorEngine* UEditorSubsystem::GetEditorEngine() const {
        return CoreUObject::Cast<Editor::UEditorEngine>(GetOuter());
    }

}
