# NogEngine

NogEngine은 Windows x64용 C++20·Direct3D 11 게임 엔진입니다. 에디터에서 씬을 편집하고 Play In Editor로 실행한 뒤, 같은 프로젝트를 독립 실행 게임으로 내보낼 수 있습니다.

[Nog 문서](#nog-문서) · [W15+ 기술 문서](#w15-기술-문서) · [빌드와 실행](#빌드와-실행)

## 빌드와 실행

1. Visual Studio 2022 또는 2026에 C++ 데스크톱 개발 워크로드와 Windows SDK를 설치합니다.
2. 저장소 루트에서 `Build.bat`를 실행해 의존성을 복원하고 솔루션을 생성합니다.
3. 생성된 `Nog.sln` 또는 `Nog.slnx`를 열고 `Debug | x64`로 빌드합니다.
4. `Binaries/Debug/Nog.exe`에서 프로젝트 브라우저를 열고 프로젝트를 선택합니다.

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
pwsh -File Scripts/BuildDocumentation.ps1 -InstallTools
```

## W15+ 기술 문서

### 객체 수명과 씬 저장

`UEngine → FWorldContext → UWorld → ULevel → AActor → UActorComponent` 순으로 객체를 소유합니다. `FObjectRegistry`는 슬롯과 세대를 확인해 삭제된 객체의 핸들이 재사용된 슬롯을 가리키지 않게 합니다. 씬은 `.nasset`에 장면 데이터를 저장하고 GUID로 객체 간 참조를 복원합니다. `NogHeaderTool`은 `UCLASS`와 `UPROPERTY` 선언을 읽어 리플렉션 등록 코드를 생성합니다. [객체 레지스트리](Source/CoreUObject/Private/FObjectRegistry.cpp) · [씬 직렬화](Source/Engine/Private/SceneSerializer.cpp)

### 에디터에서 실행하고 패키징하기

1. `.nproject`에서 `StartupScene`을 지정하고 씬을 저장합니다.
2. **Play** 또는 **Simulate**로 실행합니다. 일반 씬은 `FWorldCloner`가 메모리에서 복제하고 GUID 참조를 다시 연결합니다. World Partition 씬은 저장된 씬과 빌드된 셀 매니페스트를 읽습니다.
3. **Pause → Step → Stop**으로 프레임 진행과 편집 월드 복원을 확인합니다.
4. **File → Package Project…**에서 빈 폴더를 선택합니다. 패키저는 실행 파일, 프로젝트 설정, 콘텐츠, 셰이더와 런타임 DLL을 모읍니다. 출력 폴더를 저장소 밖에 두고 시작 씬과 게임 입력을 확인합니다. [PIE 세션](Source/Editor/Private/FPlayInEditorSession.cpp) · [패키저](Source/Editor/Private/FGameExporter.cpp)

### 제출 확인

| 항목 | 확인할 내용 |
| --- | --- |
| 저장소 | 제출 커밋, 빌드 구성, 실행 방법을 기록합니다. 작업 브랜치와 태그, 피어 리뷰, Hard Forking의 기록 방식은 상세 문서에 정리했습니다. |
| ZIP | 엔진 빌드와 기술 설명 문서를 묶고, 압축을 푼 위치에서 실행을 확인합니다. |
| 영상 | 게임 시작, 대표 플레이, 결과 장면을 약 1분에 담습니다. |
| 제출 | LMS의 WEEK15+ 제출 경로와 마감 시각을 확인하고 ZIP과 영상을 제출합니다. |

[W15+ 기술 문서 전문](Docs/W15-Plus.md) · [W15+ 과제 안내](https://jungle-lms.krafton.com/learning/1861)
