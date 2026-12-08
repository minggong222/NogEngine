# NogEngine

**크래프톤 정글 Game Tech Lab · C++20 · Direct3D 11 · Windows x64**

NogEngine은 씬 편집부터 에디터 내 플레이와 독립 실행까지 이어지는 게임 엔진입니다. 게임 루프와 3D 좌표계부터 렌더링, 애니메이션, 물리, 지형까지 **W01–W15와 확장 주차 W06+·W09+·W10+**를 현재 모듈과 연결해 살펴볼 수 있습니다.

[포트폴리오 기술 문서](Docs/Portfolio.md) · [전체 파일 목록](Docs/File-Index.md) · [주차별 목차](#주차별-목차) · [Nog 문서](#nog-문서) · [빌드와 실행](#빌드와-실행)

## 주요 기술 한눈에 보기

| 분야 | NogEngine에서 확인할 수 있는 내용 | 상세 기록 |
| --- | --- | --- |
| 엔진 구조·편집 도구 | 액터와 컴포넌트, 씬 저장, 기즈모와 다중 뷰포트, PIE/SIE 실행 월드 | [W02](Docs/Weekly-Notes.md#w02-2d에서-3d로) · [W04](Docs/Weekly-Notes.md#w04-obj-정적-메시와-다중-뷰포트) · [W06](Docs/Weekly-Notes.md#w06-에디터-월드와-pie) |
| 렌더링·최적화 | 메시 피킹, 깊이·높이 안개, 조명, 섀도 맵, G-buffer 데칼 | [W05](Docs/Weekly-Notes.md#w05-대량-메시-성능과-피킹) · [W07](Docs/Weekly-Notes.md#w07-forward-조명과-노멀-맵) · [W10+](Docs/Weekly-Notes.md#w10-투영-데칼) |
| 콘텐츠·애니메이션 | FBX 메시·본 임포트, 스키닝, Blend Space와 애니메이션 그래프 | [W10](Docs/Weekly-Notes.md#w10-fbx와-cpu-스키닝) · [W11](Docs/Weekly-Notes.md#w11-본-애니메이션과-gpu-스키닝) |
| 파티클·물리·이동 | 모듈형 파티클, PhysX 강체와 차량, 지형과 Recast 경로 탐색 | [W12](Docs/Weekly-Notes.md#w12-파티클과-크래시-진단) · [W13](Docs/Weekly-Notes.md#w13-물리-자유도와-피사계-심도) · [W14](Docs/Weekly-Notes.md#w14-지형과-내비게이션) |
| 게임·배포 | Lua 런타임, 카메라 연출, 프로젝트 패키징과 독립 실행 | [W09](Docs/Weekly-Notes.md#w09-lua-게임잼과-이벤트) · [W09+](Docs/Weekly-Notes.md#w09-시네마틱과-타격감) · [W15](Docs/Weekly-Notes.md#w15-엔진으로-게임-완성) |

## 주차별 목차

**주차**에서 개념 해설과 구현 예제를, **원본 저장소**에서 당시 프로젝트를 볼 수 있습니다. **NogEngine 코드**는 현재 엔진에서 해당 기능을 살펴볼 위치입니다. [전체 개념 노트](Docs/Weekly-Notes.md)

| 주차 | 학습 주제 | 핵심 개념 | 원본 저장소 | NogEngine 코드 |
| --- | --- | --- | --- | --- |
| [W01](Docs/Weekly-Notes.md#w01-게임-테크랩-입성) | 첫 게임과 독립 실행 | 입력 상태, 델타 타임, 게임 루프와 재시작 | [TheLastCircle](https://github.com/JungleTechLabWeek1CLK/TheLastCircle) | [게임 실행 루프](Source/Game/FGameApplication.cpp) |
| [W02](Docs/Weekly-Notes.md#w02-2d에서-3d로) | 3D 엔진의 기초 | Local → World → View → Clip → NDC → Screen, 액터와 Transform 기즈모 | [Week2](https://github.com/TechLabWeek2/Week2) | [행렬](Source/Core/Private/Math/FMatrix.cpp) · [기즈모](Source/Editor/Private/FGizmoCore.cpp) |
| [W03](Docs/Weekly-Notes.md#w03-텍스처와-와이어프레임) | 텍스처와 디버그 표현 | UV, 아틀라스, 빌보드, 와이어프레임과 씬 저장 | [Macaw · Develop](https://github.com/Hminnim/Macaw/tree/Develop) | [텍스처 에셋](Source/Asset/Private/FTextureAssetData.cpp) · [씬 직렬화](Source/Engine/Private/SceneSerializer.cpp) |
| [W04](Docs/Weekly-Notes.md#w04-obj-정적-메시와-다중-뷰포트) | OBJ와 에디터 뷰포트 | 정적 메시, 재질 슬롯, 다중 뷰포트, 원근·직교 투영 | [Week4](https://github.com/grukall/Week4) (비공개) | [OBJ 뷰어](Source/App/FObjViewerApplication.cpp) · [뷰포트](Source/Editor/Private/FEditorViewportClient.cpp) |
| [W05](Docs/Weekly-Notes.md#w05-대량-메시-성능과-피킹) | 대량 메시와 선택 | 프로파일링, 가시성 판정, 레이 피킹과 후보 축소 | [GameTechLabWeek5](https://github.com/tiresomenist/GameTechLabWeek5) | [메시 피킹](Source/Engine/Private/MeshPicking.cpp) |
| [W06](Docs/Weekly-Notes.md#w06-에디터-월드와-pie) | 에디터 월드와 PIE | 편집 월드와 실행 월드, 복제와 참조 재매핑 | [week6_team2](https://github.com/dlrudgh07/week6_team2) | [PIE 세션](Source/Editor/Private/FPlayInEditorSession.cpp) · [월드 복제](Source/Engine/Private/FWorldCloner.cpp) |
| [W06+](Docs/Weekly-Notes.md#w06-깊이-안개와-후처리) | 깊이 안개와 후처리 | 깊이 복원, 높이 안개, 화면 공간 합성 | [week6_team2](https://github.com/dlrudgh07/week6_team2) | [높이 안개](Source/Engine/Private/FHeightFogSceneProxy.cpp) · [후처리 셰이더](Engine/Shaders/PostProcess.hlsl) |
| [W07](Docs/Weekly-Notes.md#w07-forward-조명과-노멀-맵) | Forward 조명과 노멀 맵 | 광원 감쇠, 탠전트 공간, 셰이더 바인딩 | [week7_team6](https://github.com/minggong222/week7_team6) | [조명 리소스](Source/Renderer/Private/FLightingResources.cpp) · [셰이더 컴파일러](Source/RenderCore/Private/Shader/FShaderCompiler.cpp) |
| [W08](Docs/Weekly-Notes.md#w08-섀도-맵과-필터링) | 섀도 맵과 필터링 | 광원 공간 깊이, 깊이 바이어스, 그림자 샘플링 | [week8team7](https://github.com/Kimyoungkyun-jg/week8team7) | [그림자 패스](Source/Renderer/Private/FShadowDepthPass.cpp) · [그림자 샘플링](Engine/Shaders/ShadowSampling.hlsli) |
| [W09](Docs/Weekly-Notes.md#w09-lua-게임잼과-이벤트) | Lua 게임잼 | 스크립트 수명, 이벤트 바인딩, 게임 상태 | [week9team6](https://github.com/minggong222/week9team6) | [Lua 런타임](Source/Engine/Private/FLuaRuntime.cpp) |
| [W09+](Docs/Weekly-Notes.md#w09-시네마틱과-타격감) | 시네마틱과 타격감 | 타임라인과 카메라 컷, 카메라 셰이크, 시간 제어 | [week9team6](https://github.com/minggong222/week9team6) | [레벨 시퀀스](Source/Asset/Private/Sequence/ULevelSequence.cpp) · [카메라 셰이크](Source/Engine/Private/UCameraShakeModifier.cpp) |
| [W10](Docs/Weekly-Notes.md#w10-fbx와-cpu-스키닝) | FBX와 CPU 스키닝 | 좌표계 변환, 본 계층, 바인드 포즈와 정점 가중치 | [Week10_Team01](https://github.com/HyeokJo/Week10_Team01) | [FBX 임포터](Source/Asset/Private/Import/FFBXImporter.cpp) · [스켈레탈 메시](Source/Engine/Private/Component/USkeletalMeshComponent.cpp) |
| [W10+](Docs/Weekly-Notes.md#w10-투영-데칼) | 투영 데칼 | 깊이에서 위치 복원, 데칼 로컬 공간, G-buffer 합성 | [Week10_Team01](https://github.com/HyeokJo/Week10_Team01) | [데칼 패스](Source/Renderer/Private/FDecalPass.cpp) · [데칼 셰이더](Engine/Shaders/Decal.hlsl) |
| [W11](Docs/Weekly-Notes.md#w11-본-애니메이션과-gpu-스키닝) | 본 애니메이션과 GPU 스키닝 | 포즈 보간·블렌딩, 상태 머신, 본 행렬 | [GameTechLabWeek11](https://github.com/songkuk1/GameTechLabWeek11) | [애니메이션 그래프](Source/Engine/Private/Animation/UAnimGraphInstance.cpp) · [스키닝 셰이더](Engine/Shaders/Skinning.hlsl) |
| [W12](Docs/Weekly-Notes.md#w12-파티클과-크래시-진단) | 파티클과 크래시 진단 | 생성·갱신·소멸, 이미터 모듈, 반투명 합성, 콜 스택 | [week12team3](https://github.com/Kimyoungkyun-jg/week12team3) | [파티클 모듈](Source/Engine/Private/Particles/Module) · [파티클 렌더러](Source/Renderer/Private/FParticleRenderer.cpp) |
| [W13](Docs/Weekly-Notes.md#w13-물리-자유도와-피사계-심도) | 물리 자유도와 피사계 심도 | 관절과 래그돌, 차량, 초점 거리와 조리개 | [Week13_Team3](https://github.com/bigeaglesman/Week13_Team3) | [강체 시뮬레이션](Source/PhysicsRuntime/Private/FRigidBodySimulation.cpp) · [DOF 셰이더](Engine/Shaders/DepthOfField.hlsl) |
| [W14](Docs/Weekly-Notes.md#w14-지형과-내비게이션) | 지형과 내비게이션 | 높이맵, NavMesh 생성, 경로 탐색과 추종 | [Techlab4_Week14_Team3](https://github.com/akghxhs55/Techlab4_Week14_Team3) | [Recast/Detour 통합](Source/Engine/Private/Navigation) |
| [W15](Docs/Weekly-Notes.md#w15-엔진으로-게임-완성) | 자체 엔진으로 게임 완성 | 시작 씬, 플레이 루프, UI와 독립 실행 검증 | [Techlab4_Week15_Team2](https://github.com/minggong222/Techlab4_Week15_Team2) (접근 확인 필요) | [게임 초기화와 실행](Source/Game/FGameApplication.cpp) |

## 기술별 바로가기

- **씬 편집과 플레이** · [에디터 구조](#nog-문서) · [PIE](Docs/Weekly-Notes.md#w06-에디터-월드와-pie) · [월드 파티션](Source/Engine/Private/WorldPartition)
- **렌더링** · [안개](Docs/Weekly-Notes.md#w06-깊이-안개와-후처리) · [조명](Docs/Weekly-Notes.md#w07-forward-조명과-노멀-맵) · [그림자](Docs/Weekly-Notes.md#w08-섀도-맵과-필터링) · [데칼](Docs/Weekly-Notes.md#w10-투영-데칼)
- **콘텐츠와 시뮬레이션** · [스키닝](Docs/Weekly-Notes.md#w11-본-애니메이션과-gpu-스키닝) · [파티클](Docs/Weekly-Notes.md#w12-파티클과-크래시-진단) · [물리](Docs/Weekly-Notes.md#w13-물리-자유도와-피사계-심도) · [지형과 NavMesh](Docs/Weekly-Notes.md#w14-지형과-내비게이션)
- **샘플 프로젝트** · [Third Person 템플릿](Templates/ThirdPerson/README.md) · [Echo / Aperture Relay 시연 기록](PhysicsProj/ApertureRelay.md)

## Nog 문서

### 엔진 구조

| 영역 | 하는 일 | 코드 |
| --- | --- | --- |
| Core · CoreUObject · Serialization | 수학과 시간, UObject 식별과 리플렉션, 아카이브를 제공합니다. | [Core](Source/Core) · [CoreUObject](Source/CoreUObject) · [Serialization](Source/Serialization) |
| Engine · Asset · PhysicsRuntime · Script | 월드와 액터를 갱신하고 씬, 에셋, 물리, 스크립트를 처리합니다. | [Engine](Source/Engine) · [Asset](Source/Asset) · [PhysicsRuntime](Source/PhysicsRuntime) · [Script](Source/Script) |
| RenderCore · Renderer | 장면을 렌더러에 전달할 인터페이스를 정의하고 Direct3D 11 렌더 패스를 실행합니다. | [RenderCore](Source/RenderCore) · [Renderer](Source/Renderer) |
| Editor · NogGame · NogHeaderTool | 씬 편집과 에디터 내 실행, 독립 실행, 리플렉션 등록 코드 생성을 담당합니다. | [Editor](Source/Editor) · [NogGame](Source/Game) · [NogHeaderTool](Source/Programs/NogHeaderTool) |

```mermaid
flowchart LR
    Input["입력 수집"] --> World["월드와 액터 갱신"]
    World --> Scene["렌더 장면 동기화"]
    Scene --> Render["그림자 · 조명 · 후처리"]
    Render --> Present["화면 출력"]
```

프레임은 입력을 수집하고 액터와 컴포넌트의 `Tick`을 처리합니다. PhysX는 고정 길이 스텝으로 물리를 진행합니다. 변경된 렌더 컴포넌트는 `SynchronizeWorld`를 거쳐 렌더 장면에 반영됩니다. [모듈 의존성](ModuleDependencies.json) · [프레임 구조도 원본](Docs/Graphs/Frame.dot)

### 전체 엔진 문서

전체 클래스 관계와 API 문서를 생성하려면 저장소 루트에서 아래 명령을 실행한 뒤 `Build/Documentation/Site/index.html`을 브라우저에서 엽니다. [엔진 구조 페이지 원본](Docs/Index.html) · [엔진 지도 원본](Docs/nog-engine-atlas.html) · [문서 생성 스크립트](Scripts/BuildDocumentation.ps1)

```powershell
pwsh -File Scripts/BuildDocumentation.ps1 -InstallTools -AllowIncompleteDocumentation
```

## 빌드와 실행

1. Visual Studio 2022 또는 2026에 **C++ 데스크톱 개발** 워크로드와 Windows SDK를 설치합니다.
2. 저장소 루트에서 `Build.bat`를 실행해 의존성을 복원하고 솔루션을 생성합니다.
3. 생성된 `Nog.sln` 또는 `Nog.slnx`에서 `Debug | x64`로 빌드합니다.
4. `Binaries/Debug/Nog.exe`를 실행하고 프로젝트 브라우저에서 `.nproject`를 엽니다. 샘플 맵과 에셋은 `PhysicsProj/PhysicsProj.nproject`에서 둘러볼 수 있습니다. 이전 시연 조작은 삭제된 게임용 Lua 스크립트에 의존합니다. [샘플 프로젝트 안내](PhysicsProj/README.md)
