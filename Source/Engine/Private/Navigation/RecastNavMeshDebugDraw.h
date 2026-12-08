/**
 * @file RecastNavMeshDebugDraw.h
 * @brief Detour 메시의 디버그 선과 폴리곤을 엔진 그리기 인터페이스로 변환합니다.
 * @ingroup Engine
 */

#pragma once

class dtNavMesh;

namespace Engine {

    class FPrimitiveDrawInterface;

    void DrawRecastNavMesh(Engine::FPrimitiveDrawInterface& DrawInterface, const dtNavMesh& Mesh);

}
