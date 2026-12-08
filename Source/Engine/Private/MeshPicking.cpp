/**
 * @file MeshPicking.cpp
 * @brief 월드 공간 광선과 CPU 메시 삼각형의 교차 검사에 대한 구현입니다.
 * @ingroup Engine
 */

#include "Core/Types.h"
#include "Engine/MeshPicking.h"
#include "Asset/FMeshData.h"
#include "Core/Math.h"
#include "Core/Math/FRay.h"
#include "Core/Math/FMatrix.h"

namespace Engine {

    /**
     * @brief 월드 변환을 적용한 메시의 모든 삼각형과 광선의 최근접 교차를 검사합니다.
     * @param[in] Mesh 검사할 CPU 메시입니다.
     * @param[in] World 메시의 월드 변환 행렬입니다.
     * @param[in] Ray 월드 공간 광선입니다.
     * @param[out] Distance 최근접 교차 거리의 출력입니다.
     * @return 최근접 교차를 찾으면 true이며 Distance에 월드 거리를 기록합니다.
     */
    bool RaycastMesh(const Asset::FMeshData* Mesh, const FMatrix& World, const FRay& Ray, float& Distance) {
        if (Mesh == nullptr || !Mesh->GetBounds().Transformed(World).Intersects(Ray, Distance)) {
            return false;
        }

        FMatrix Inverse{};

        if (!World.TryInverse(Inverse)) {
            return false;
        }

        // 모든 삼각형을 월드로 옮기는 대신 광선을 메시 공간으로 한 번 변환합니다.
        // 방향을 재정규화하지 않아 O + tD의 t가 유지되므로 축별 스케일이 달라도 월드 광선 기준으로 최근접 교차를 비교할 수 있습니다.
        const FRay Local{Inverse.TransformPosition(Ray.mOrigin), Inverse.TransformVector(Ray.mDirection)};
        bool Found{};

        for (Index_t Index{}; Index + 2 < Mesh->GetIndices().size(); Index += 3) {
            const FVector A{Mesh->GetPositions()[Mesh->GetIndices()[Index]]};
            const FVector B{Mesh->GetPositions()[Mesh->GetIndices()[Index + 1]]};
            const FVector C{Mesh->GetPositions()[Mesh->GetIndices()[Index + 2]]};
            float HitDistance{};

            if (Core::Math::IntersectTriangle(Local, A, B, C, HitDistance) && HitDistance < Distance) {
                Distance = HitDistance;
                Found = true;
            }
        }

        return Found;
    }

}
