# NogEngine W15+ 엔진 기술 문서

NogEngine은 Windows x64에서 실행되는 C++20·Direct3D 11 엔진이다. 이 문서는 에디터에서 씬을 편집한 뒤 실행용 월드에서 플레이하고, 프로젝트를 독립 실행으로 내보내는 과정을 설명한다. 엔진 소스 기준은 `8c442e3`이다. [W15+ 과제 안내](https://jungle-lms.krafton.com/learning/1861)

## 빌드와 실행

1. Visual Studio 2022 또는 2026의 C++ 데스크톱 개발 워크로드, MSBuild, Windows 10/11 SDK, Git for Windows를 준비한다.
2. 저장소 루트에서 `Build.bat`을 실행한다. 처음 실행하면 Premake와 vcpkg 의존성을 내려받는다. 자동화에서는 `Build.bat -NoPause`로 키 입력 대기를 생략할 수 있다.
3. Visual Studio 2022는 `Nog.sln`, Visual Studio 2026은 `Nog.slnx`를 연다. `Debug | x64`는 개발과 검증, `Release | x64`는 배포 후보에 사용한다. 솔루션 생성 후 Visual Studio에서 직접 빌드한다.
4. 저장소 루트를 작업 디렉터리로 두고 `Binaries/<구성>/Nog.exe`를 실행한다. 프로젝트 브라우저에서 새 프로젝트를 만들거나 기존 `.nproject`를 연다.

| 산출물 | 역할 |
| --- | --- |
| `Binaries/<구성>/Nog.exe` | 프로젝트 브라우저와 씬 에디터 |
| `Binaries/<구성>/GameRuntime/NogGame.exe` | 에디터 없이 시작 프로젝트와 씬을 실행하는 게임 런타임 |
| `Binaries/<구성>/NogHeaderTool.exe` | 빌드 전에 리플렉션 등록 코드를 생성하는 도구 |
| `Binaries/ObjViewerDebug/Nog.exe`, `Binaries/ObjViewerRelease/Nog.exe` | OBJ 파일 로드와 메시 확인을 위한 별도 빌드 구성 |

패키지를 만들기 전 런타임 동작을 직접 비교할 때는 프로젝트 파일을 지정할 수 있다. 프로젝트의 시작 씬은 `.nproject`의 `StartupScene`을 따른다.

```powershell
.\Binaries\Debug\GameRuntime\NogGame.exe --project .\PhysicsProj\PhysicsProj.nproject
```

`PhysicsProj`와 Third Person 템플릿에는 지형·애니메이션·물리 에셋과 맵이 있다. 이전 시연의 조작과 임무는 삭제된 프로젝트용 Lua 스크립트에 의존한다. 에디터 기능을 점검할 씬과 제출 영상에 사용할 플레이 가능한 결과물은 미리 지정한다. [샘플 프로젝트 안내](../PhysicsProj/README.md) · [Aperture Relay 시연 기록](../PhysicsProj/ApertureRelay.md)

## 모듈과 데이터의 경계

화살표는 모듈이나 실행 타깃이 사용하는 대상을 가리킨다. 실행 경로를 이해하는 데 필요한 관계를 표시했다. 모듈별 공개·비공개 의존성은 전체 목록에서 확인할 수 있다. [모듈 의존성](../ModuleDependencies.json) · [실행 타깃 구조도](Graphs/Nog.dot)

```mermaid
flowchart LR
    Nog["Nog 에디터"] --> Editor
    NogGame["NogGame 독립 실행"] --> Engine
    NogGame --> Renderer
    Editor --> Engine
    Editor --> Renderer
    Renderer --> Engine
    Engine --> RenderCore
    Engine --> Asset
    Engine --> PhysicsRuntime
    Engine --> Script
    Asset --> Serialization
    Engine --> CoreUObject
    CoreUObject --> Core
```

| 계층 | 책임 | 코드 진입점 |
| --- | --- | --- |
| 기반 | 수학·파일 경로·시간, UObject 식별·리플렉션, JSON·메모리 아카이브 | [Core](../Source/Core) · [CoreUObject](../Source/CoreUObject) · [Serialization](../Source/Serialization) · [NogHeaderTool](../Source/Programs/NogHeaderTool) |
| 콘텐츠 | OBJ·FBX 임포트, 에셋 타입·경로·포맷, 씬의 저장·복원 | [FAssetManager](../Source/Asset/Private/FAssetManager.cpp) · [FAssetFile](../Source/Asset/Private/FAssetFile.cpp) · [SceneSerializer](../Source/Engine/Private/SceneSerializer.cpp) |
| 실행 | 월드·액터·컴포넌트, PhysX, Lua 이벤트와 게임 프레임 | [UWorld](../Source/Engine/Private/UWorld.cpp) · [FPhysicsScene](../Source/PhysicsRuntime/Private/FPhysicsScene.cpp) · [FLuaRuntime](../Source/Engine/Private/FLuaRuntime.cpp) |
| 화면 | RenderCore의 렌더 계약과 Direct3D 11의 드로 제출, 조명·그림자·후처리 | [RenderCore](../Source/RenderCore) · [Renderer](../Source/Renderer/Private/Renderer.cpp) |
| 도구 | ImGui 기반 씬 편집, PIE/SIE, 뷰어와 내보내기 | [FEditorContext](../Source/Editor/Private/FEditorContext.cpp) · [FPlayInEditorSession](../Source/Editor/Private/FPlayInEditorSession.cpp) · [FGameExporter](../Source/Editor/Private/FGameExporter.cpp) |

### 객체 수명, 리플렉션, 씬 저장

`UEngine → FWorldContext → UWorld → ULevel → AActor → UActorComponent`로 소유가 이어진다. `FObjectRegistry`는 객체를 비소유로 등록한다. 런타임 핸들은 슬롯과 세대를 확인하므로, 삭제한 객체의 슬롯이 재사용돼도 오래된 핸들이 새 객체를 가리키지 않는다. 씬 파일은 영속 식별자인 GUID로 참조를 복원한다. [객체 수명 구조도](Graphs/Lifetime.dot) · [객체 레지스트리](../Source/CoreUObject/Private/FObjectRegistry.cpp)

빌드에서 `NogHeaderTool`이 `UCLASS`, `UPROPERTY` 같은 선언으로부터 등록 코드를 생성한다. 리플렉션으로 객체 타입과 프로퍼티를 확인할 수 있어 Details에서 선택 객체의 값을 읽고, 직렬화에서 저장 대상 값을 판별할 수 있다. 씬은 `.nasset` 컨테이너에 JSON 장면 데이터를 담고 필요한 경우 내비게이션 데이터도 함께 저장한다. [타입 생성기](../Source/Programs/NogHeaderTool/CodeGenerator.cpp) · [저장 구조도](Graphs/Persistence.dot)

### 편집 월드에서 PIE와 SIE로

```mermaid
flowchart TD
    Start["Play 또는 Simulate"] --> Check{"World Partition 활성화?"}
    Check -->|아니오| Clone["메모리 아카이브로 복제 및 GUID 재매핑"]
    Check -->|예| Load["빌드한 영속 씬과 셀 매니페스트 로드"]
    Clone --> Play["실행 월드 BeginPlay"]
    Load --> Play
    Play --> Stop["Stop에서 실행 월드 정리"]
    Stop --> Restore["편집 월드와 뷰포트 복원"]
```

일반 씬은 `FWorldCloner::Clone`이 메모리 아카이브로 재구성하고, 원본 GUID와 복제본의 대응 관계를 사용해 내부 참조를 이어 준다. 자산 관리자는 복제 월드에서도 공유한다. World Partition 씬은 **저장된 씬과 최신 World Partition 빌드**가 필요하며, 런타임이 읽는 영속 씬과 셀 매니페스트에서 시작한다. 뷰포트 내 실행에서는 `F8`로 플레이어 카메라에서 분리하고 다시 빙의할 수 있다. [세션 시작과 종료](../Source/Editor/Private/FPlayInEditorSession.cpp) · [월드 복제](../Source/Engine/Private/FWorldCloner.cpp)

### 한 프레임의 갱신과 렌더링

입력을 수집한 뒤 월드의 액터와 컴포넌트를 Tick한다. PhysX는 고정 길이 스텝을 사용한다. 월드는 변경된 렌더 컴포넌트를 모으고, `SynchronizeWorld`를 거쳐 렌더 장면을 갱신한다. 렌더러는 장면 프록시를 받아 그림자와 불투명·조명, 반투명, 후처리 패스를 실행하고 화면에 출력한다. 프로젝트의 Forward/Deferred 설정에 따라 사용 패스가 달라진다. [프레임 구조도](Graphs/Frame.dot) · [렌더러 구조도](Graphs/Renderer.dot)

렌더링의 한 예로 투영 데칼은 불투명 패스 뒤에 Scene Depth로 표면 위치를 복원하고, 수신 스텐실을 통과한 픽셀의 G-buffer 색과 법선을 합성한다. Deferred 조명은 이 변경된 표면 데이터를 읽는다. 씬의 물리 한 예로 Recast는 지형과 충돌 형상에서 NavMesh를 생성하고, Detour는 시작·목표 폴리곤과 이동점을 구한다. [데칼 패스](../Source/Renderer/Private/FDecalPass.cpp) · [NavMesh 질의](../Source/Engine/Private/Navigation/ARecastNavMesh.cpp)

## 내보내기와 시연 검증

1. 에디터에서 제출할 프로젝트를 열고 시작 씬을 저장한다. 패키저는 **프로젝트에 설정된 시작 씬**을 읽는다. 현재 편집 중인 맵이 시작 씬인지 확인한다.
2. 시작 씬에서 활성 카메라를 설정한다. 기본 카메라로 검증할 경우 카메라 액터를 선택해 **Use as PIE Camera**로 지정한다.
3. 이동 가능한 씬에서 **Play → Pause → Step → Stop**을 확인한다. Stop 이후 원래 씬과 선택 상태가 복원되는지 확인한다. World Partition을 사용하면 셀 빌드 상태도 확인한다.
4. **File → Package Project…**에서 별도의 빈 출력 폴더를 고른다. 내보낸 결과에는 프로젝트 이름을 따른 실행 파일, `Game.nproject`, `Content/`, `Engine/Content/`, `Engine/Shaders/`, 런타임 DLL이 포함된다.
5. 출력 폴더를 저장소 밖으로 옮겨 실행한다. 시작 씬·입력·필수 에셋이 로드되고 종료까지 동작하는지 확인한다. 실제 게임 시연은 시작, 대표 조작과 결과, 재시작까지 검증한다. [내보내기 구현](../Source/Editor/Private/FGameExporter.cpp) · [독립 실행 초기화](../Source/Game/FGameApplication.cpp)

현재 패키저는 준비된 런타임과 콘텐츠를 출력 폴더로 복사한다. 플랫폼별 쿠킹이나 의존성 가지치기를 수행하는 단계는 이 경로에 없다. 재내보내기 때 이전 파일이 남지 않도록 빈 폴더를 사용한다.

문서 작성 시점에 `Debug | x64` 빌드가 통과했고 `Nog.exe`와 `NogGame.exe`를 확인했다. 배포 후보의 별도 폴더 실행과 영상 촬영은 아래 제출 점검에 포함한다.

## 저장소 관리와 피어 리뷰

| 항목 | 기록할 결정 |
| --- | --- |
| 기준 브랜치와 커밋 | 확인한 개발 브랜치는 `main`이다. 실제 제출에는 빌드한 커밋과 사용한 구성을 함께 남긴다. |
| 작업 브랜치 | 기능이나 문서 단위의 브랜치에서 변경과 검증을 묶고, 리뷰 뒤 기본 브랜치에 합친다. |
| 제출 태그 | 빌드·문서·영상이 같은 기준에서 검증된 뒤 팀이 합의한 태그 이름을 실제 제출 커밋에 연결한다. |
| Hard Forking | 독립 저장소로 개발을 이어갈 때 원본 URL·분기 커밋·라이선스와 원본 수정의 반영 방식을 기록한다. 공통 수정은 선택적으로 가져오거나 원본에도 별도로 반영한다. |
| 생성물 | `.tools/`, `vcpkg_installed/`, `Intermediate/`, `Binaries/`는 각각 복원 캐시 또는 빌드 산출물이다. 소스 이력과 제출용 패키지의 역할을 구분한다. |

피어 리뷰에서는 팀원이 씬 로드부터 PIE 종료까지 설명하고, 실행 월드와 원본의 경계에서 문제가 되는 참조를 찾아본다. 코드 주석에는 동작을 반복해서 설명하는 문장 대신 호출 시점, 입력의 기준 공간, 소유권, 실패 시 처리 등 구현의 전제를 남긴다. Doxygen 문서는 `pwsh -File Scripts/BuildDocumentation.ps1 -InstallTools`로 다시 생성할 수 있다. [주석과 참조 정책](ReferencePolicy.md) · [문서 생성 스크립트](../Scripts/BuildDocumentation.ps1)

## WEEK15+ 제출 확인

- [ ] 제출 커밋, 빌드 구성, 실행 방법을 기술 문서에 기록한다.
- [ ] 엔진 빌드와 이 기술 설명 문서를 ZIP 하나에 넣고, 압축을 푼 경로에서 실행을 확인한다.
- [ ] 약 1분 분량의 게임잼 결과 영상에 게임 시작과 대표 플레이, 결과 장면을 담는다.
- [ ] LMS의 WEEK15+ 경로와 실제 마감 시각을 확인하고 ZIP과 영상을 제출한다.
