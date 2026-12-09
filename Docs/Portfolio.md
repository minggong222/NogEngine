# NogEngine 포트폴리오 기술 문서

NogEngine은 Windows x64용 C++20·Direct3D 11 엔진입니다. 에디터에서 씬을 구성하고 플레이를 검증한 뒤, 프로젝트를 독립 실행 파일로 내보내는 흐름을 제공합니다. [README](../README.md) · [전체 파일 목록](File-Index.md) · [주차별 개념과 구현](https://minggong222.github.io/nogengine-study-notes/#keyword-index)

## 실행 타깃과 모듈

아래 화살표는 실행 파일 또는 모듈이 사용하는 쪽을 가리킵니다. 실제 공개·비공개 의존성과 실행 타깃 구성을 확인할 때는 빌드 설정을 기준으로 읽습니다. [모듈 의존성](../ModuleDependencies.json) · [Premake 타깃 설정](../premake5.lua)

```mermaid
flowchart LR
    Nog["Nog 에디터"] --> Editor
    NogGame["NogGame 독립 실행"] --> Engine
    NogGame --> Renderer
    Editor --> Engine
    Editor --> Renderer
    Editor --> Viewer
    Editor --> Platform
    Editor --> NativeIDE
    Editor --> TGL
    NativeIDE --> Script
    Renderer --> Engine
    Engine --> Asset
    Engine --> RenderCore
    Engine --> PhysicsRuntime
    Engine --> Script
    Asset --> Serialization
    Engine --> CoreUObject
    CoreUObject --> Core
```

| 영역 | 역할 | 살펴볼 파일 |
| --- | --- | --- |
| 실행 | `Nog`는 에디터를, `NogGame`은 프로젝트의 시작 씬을 실행합니다. `NogHeaderTool`은 빌드 전에 리플렉션 코드를 생성합니다. | [에디터 실행](../Source/App/Application.cpp) · [게임 실행](../Source/Game/FGameApplication.cpp) · [코드 생성](../Source/Programs/NogHeaderTool/CodeGenerator.cpp) |
| 객체와 콘텐츠 | Core는 수학·시간·아카이브의 기반을 제공합니다. CoreUObject는 타입 정보와 세대 핸들을 관리합니다. Asset과 Serialization은 에셋과 씬 데이터를 읽고 씁니다. | [객체 레지스트리](../Source/CoreUObject/Private/FObjectRegistry.cpp) · [에셋 관리](../Source/Asset/Private/FAssetManager.cpp) · [씬 저장](../Source/Engine/Private/SceneSerializer.cpp) |
| 월드 실행 | Engine은 액터·컴포넌트와 월드 서브시스템을 갱신합니다. PhysicsRuntime과 Script는 각각 PhysX 스텝 및 Lua 실행 환경을 제공합니다. | [월드](../Source/Engine/Private/UWorld.cpp) · [물리 장면](../Source/PhysicsRuntime/Private/FPhysicsScene.cpp) · [Lua 런타임](../Source/Engine/Private/FLuaRuntime.cpp) |
| 화면과 도구 | RenderCore의 계약을 Renderer가 Direct3D 11로 구현합니다. Editor는 입력·뷰포트·PIE를 조정하며 Viewer는 독립된 프리뷰 장면을 사용합니다. | [렌더러](../Source/Renderer/Private/Renderer.cpp) · [PIE](../Source/Editor/Private/FPlayInEditorSession.cpp) · [프리뷰](../Source/Viewer/Private/FPreviewScene.cpp) |

## 객체 소유권과 참조

```mermaid
classDiagram
    UEngine *-- FWorldContext : 월드 컨텍스트 슬롯
    FWorldContext *-- UWorld : 월드 소유
    UWorld *-- ULevel : 영속·스트리밍 레벨
    UWorld *-- FSceneInterface : 렌더 장면 소유
    ULevel *-- AActor : 액터 소유
    AActor *-- UActorComponent : 컴포넌트 소유
    AActor <|-- APawn
    APawn <|-- ACharacter
    UActorComponent <|-- USceneComponent
    USceneComponent <|-- UPrimitiveComponent
    UPrimitiveComponent <|-- UMeshComponent
    UMeshComponent <|-- USkeletalMeshComponent
    USkeletalMeshComponent *-- UAnimInstance : 애니메이션 인스턴스 소유
```

레벨이 액터를, 액터가 컴포넌트를 소유합니다. 객체 레지스트리는 슬롯과 세대 번호로 살아 있는 객체를 조회합니다. 씬 파일은 GUID로 객체 간 연결을 저장하며, 로드할 때 생성한 객체의 GUID 맵으로 연결을 복원합니다. [참조와 소유권 정책](ReferencePolicy.md) · [수명 구조도 원본](Graphs/Lifetime.dot) · [저장 구조도 원본](Graphs/Persistence.dot)

## 코드에서 따라갈 실행 흐름

| 흐름 | 확인할 순서 |
| --- | --- |
| 에디터에서 플레이 | 편집 월드 → 일반 씬의 메모리 복제 또는 파티션 씬의 빌드 결과 로드 → 실행 월드 BeginPlay → Stop에서 실행 월드 정리 → 편집 상태 복원. [PIE 세션](../Source/Editor/Private/FPlayInEditorSession.cpp) · [월드 복제](../Source/Engine/Private/FWorldCloner.cpp) |
| 한 프레임 출력 | 플랫폼 입력 → 액터와 컴포넌트 갱신 → 월드와 렌더 장면 동기화 → 그림자·기하·조명·후처리 → 화면 출력. Deferred 경로에서는 데칼이 불투명 패스의 깊이와 스텐실을 읽어 조명 전에 G-buffer를 수정합니다. [프레임 구조도](Graphs/Frame.dot) · [렌더러](../Source/Renderer/Private/Renderer.cpp) |
| 독립 실행 | 시작 씬과 프로젝트 설정 → 패키징에서 콘텐츠·셰이더·런타임 배치 → 독립 실행에서 실행 파일 옆의 `Game.nproject` 로드. [패키저](../Source/Editor/Private/FGameExporter.cpp) · [게임 진입점](../Source/Game/Main.cpp) |

## 저장소 구성과 기준 버전

| 경로 | 찾을 수 있는 내용 |
| --- | --- |
| [Source](../Source) | 자체 C++ 모듈과 도구. 각 모듈의 `Public`은 다른 모듈에 제공하는 선언, `Private`은 내부 구현입니다. |
| [Engine](../Engine) · [Resources](../Resources) | 공용 엔진 에셋과 셰이더, Windows 에디터 리소스 및 Lua API 선언입니다. |
| [PhysicsProj](../PhysicsProj) · [Templates](../Templates) · [Samples](../Samples) | 샘플 프로젝트, 새 프로젝트 템플릿과 재현용 자료입니다. |
| [Scripts](../Scripts) · [VcpkgPorts](../VcpkgPorts) | 프로젝트 생성·런타임 배치·문서 생성과 외부 의존성 빌드 정의입니다. |
| [Docs](.) | 엔진 지도, API 문서 정의, 포트폴리오와 주차별 개념 노트입니다. |

포트폴리오에 제출하거나 시연할 버전은 `main`의 검증 기준 커밋과 함께 기록합니다. 소스·문서·실행 결과가 같은 버전을 가리키면 재현 시점이 명확해집니다. 태그 이름은 `portfolio-v1.0.0`과 같은 형식을 예로 쓸 수 있습니다. 현재 기준은 아래 조회 명령으로 확인합니다.

```powershell
git branch --show-current
git rev-parse --short HEAD
git status --short
git tag --list 'portfolio-*'
```

## 문서 탐색

1. [전체 파일 목록](File-Index.md)에서 파일명이나 폴더를 찾습니다. C++과 셰이더의 파일 설명은 해당 소스의 주석에서 확인할 수 있습니다.
2. [주차별 개념과 구현](https://minggong222.github.io/nogengine-study-notes/#keyword-index)에서 기술 원리와 현재 구현 경로를 비교합니다.
3. API와 클래스 계층도 미리보기를 생성하려면 저장소 루트에서 `pwsh -File Scripts/BuildDocumentation.ps1 -InstallTools -AllowIncompleteDocumentation`을 실행하고 `Build/Documentation/Site/index.html`을 엽니다. 기본 검사는 타입·멤버의 설명까지 검사합니다. [문서 빌드 스크립트](../Scripts/BuildDocumentation.ps1)

파일 첫 주석에는 해당 파일의 역할을 적습니다. 함수와 처리 단계의 주석에는 좌표계, 수명, 실행 순서처럼 호출자와 유지보수에 필요한 조건을 남깁니다.
