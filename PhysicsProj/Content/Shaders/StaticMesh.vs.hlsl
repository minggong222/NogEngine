/**
 * @file StaticMesh.vs.hlsl
 * @brief 정적 메시의 인스턴스 데이터를 읽어 공통 메시 정점 변환을 실행합니다. PhysicsProj의 프로젝트 셰이더 경로에서 사용합니다.
 */

#define NogInstanced 1
#include "MeshVertex.hlsli"

FPixelInput VertexMain(FMeshVertexInput Input) {
    return BuildPixelInput(Input);
}
