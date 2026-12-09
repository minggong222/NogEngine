<p align="center">
  <img src="Resources/Branding/Nog.png" width="84" height="84" alt="NogEngine 로고">
</p>

<h1 align="center">NogEngine</h1>

<p align="center">
  <strong>3D 씬 편집부터 독립 실행 게임까지</strong><br>
  Windows용 C++ 게임 엔진 · 크래프톤 정글 Game Tech Lab 4기 개발 포트폴리오
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-20-175D87?style=flat-square" alt="C++20">
  <img src="https://img.shields.io/badge/Direct3D-11-175D87?style=flat-square" alt="Direct3D 11">
  <img src="https://img.shields.io/badge/Windows-x64-175D87?style=flat-square" alt="Windows x64">
</p>

<p align="center">
  <a href="#샘플과-시연">샘플과 시연</a> ·
  <a href="#주요-구현">주요 구현</a> ·
  <a href="#빌드와-실행">빌드와 실행</a> ·
  <a href="Docs/Portfolio.md">엔진 설계</a> ·
  <a href="https://minggong222.github.io/nogengine-study-notes/#keyword-index">학습 노트</a>
</p>

<p align="center">
  <a href="Templates/ThirdPerson/README.md"><img src="Templates/ThirdPerson/Preview.png" width="880" alt="계단과 경사로가 있는 테스트 레벨에 캐릭터를 배치한 Third Person 템플릿 화면"></a><br>
  <sub>Third Person 템플릿 · 캐릭터와 테스트 레벨</sub>
</p>

## 샘플과 시연

| 프로젝트 | 둘러볼 내용 |
| --- | --- |
| **[Third Person](Templates/ThirdPerson/README.md)** | 기본 테스트 맵, 캐릭터·모션 에셋, 애니메이션 그래프와 Blend Space를 담은 프로젝트 템플릿입니다. |
| **[Aperture Relay](PhysicsProj/ApertureRelay.md)** | 관측소 복구 레벨의 래그돌·로버·피사계 심도 시연 기록입니다. 현재 저장소에서 맵과 물리 에셋을 에디터로 열 수 있으며, 시연 당시 조작에는 이전 버전의 Lua 스크립트가 필요합니다. |

## 주요 구현

| 분야 | 구현과 코드 |
| --- | --- |
| **에디터 · Play in Editor** | 여러 뷰포트에서 같은 씬을 편집합니다. 일반 씬은 Play를 누르면 실행용 월드로 복제되고, Stop을 누르면 편집 상태로 돌아옵니다. [PIE 세션](Source/Editor/Private/FPlayInEditorSession.cpp) · [월드 복제](Source/Engine/Private/FWorldCloner.cpp) |
| **Direct3D 11 렌더링** | 광원의 깊이로 그림자를 계산합니다. Deferred 경로에서 데칼은 불투명 패스의 깊이와 스텐실을 읽어 조명 전에 G-buffer를 갱신합니다. [렌더러](Source/Renderer/Private/Renderer.cpp) · [데칼 구현 노트](https://minggong222.github.io/nogengine-study-notes/#w10-plus) |
| **애니메이션 · 시뮬레이션** | FBX의 본과 정점 가중치를 읽고 애니메이션 그래프에서 포즈를 혼합합니다. PhysX는 관절과 차량을 시뮬레이션하고, NavMesh는 지형 위의 경로를 찾습니다. [애니메이션](https://minggong222.github.io/nogengine-study-notes/#w11) · [물리 장면](Source/PhysicsRuntime/Private/FPhysicsScene.cpp) · [경로 탐색](https://minggong222.github.io/nogengine-study-notes/#w14) |
| **게임플레이 · 패키징** | Lua 이벤트와 카메라 컷·셰이크로 게임플레이를 구성합니다. 패키저가 콘텐츠·셰이더·런타임을 배치하고, 독립 실행 파일이 옆의 `Game.nproject`를 읽어 시작 씬을 엽니다. [패키저](Source/Editor/Private/FGameExporter.cpp) · [게임 진입점](Source/Game/Main.cpp) |

## 빌드와 실행

1. Visual Studio 2022 또는 2026에 **C++ 데스크톱 개발** 워크로드와 Windows SDK를 설치합니다.
2. 저장소를 클론하고 루트에서 [Build.bat](Build.bat)를 실행해 의존성을 복원하고 솔루션을 생성합니다.
3. 생성된 `Nog.sln` 또는 `Nog.slnx`에서 `Debug | x64`로 빌드합니다.
4. `Binaries/Debug/Nog.exe`를 실행하고 프로젝트 브라우저에서 `.nproject`를 엽니다. 샘플 맵과 에셋은 `PhysicsProj/PhysicsProj.nproject`에서 둘러볼 수 있습니다. [샘플 프로젝트 안내](PhysicsProj/README.md)

## 기술 문서

- **[엔진 구조와 설계](Docs/Portfolio.md)** · 모듈 의존성, 객체 수명, 프레임 처리 흐름
- **[전체 파일 목록](Docs/File-Index.md)** · 모듈과 파일별 역할
- **[참조와 소유권 정책](Docs/ReferencePolicy.md)** · 객체 참조, 핸들, 저장과 로딩

<details>
<summary>API 문서와 클래스 관계도 생성</summary>

저장소 루트에서 다음 명령을 실행한 뒤 `Build/Documentation/Site/index.html`을 브라우저에서 엽니다.

```powershell
pwsh -File Scripts/BuildDocumentation.ps1 -InstallTools -AllowIncompleteDocumentation
```

[엔진 구조 페이지 원본](Docs/Index.html) · [엔진 지도 원본](Docs/nog-engine-atlas.html)

</details>

## 개발 기록

[minggong222](https://github.com/minggong222)의 크래프톤 정글 Game Tech Lab 4기 개발 기록입니다. 첫 주의 2D 게임 루프부터 15주차의 독립 실행 게임 패키징까지, 세 번의 확장 주차를 포함해 18개 기록을 정리했습니다. [핵심 키워드별 학습 노트](https://minggong222.github.io/nogengine-study-notes/#keyword-index) · [15주차 게임 제작](https://minggong222.github.io/nogengine-study-notes/#w15)

<details>
<summary>주차별 학습 노트와 원본 팀 저장소</summary>

주차 링크에서 개념과 NogEngine의 구현을 확인할 수 있습니다. 🔒는 비공개 팀 저장소입니다.

| 주차 | 자료 제목 | 정리 주제 | 원본 저장소 |
| --- | --- | --- | --- |
| [1주차](https://minggong222.github.io/nogengine-study-notes/#w01) | 게임 테크랩 입성 | 입력 처리 · 게임 루프 · 재시작 | [TheLastCircle](https://github.com/JungleTechLabWeek1CLK/TheLastCircle) |
| [2주차](https://minggong222.github.io/nogengine-study-notes/#w02) | 2D World to 3D World | 모델에서 화면까지의 좌표 변환 · 기즈모 | [Week2](https://github.com/TechLabWeek2/Week2) |
| [3주차](https://minggong222.github.io/nogengine-study-notes/#w03) | Texture and Wireframe | UV · 텍스처 아틀라스 · 와이어프레임 | [Macaw](https://github.com/Hminnim/Macaw/tree/Develop) (Develop) |
| [4주차](https://minggong222.github.io/nogengine-study-notes/#w04) | OBJ Import, StaticMesh and multiple viewport rendering | OBJ 임포트 · 재질 슬롯 · 다중 뷰포트 | [Week4](https://github.com/grukall/Week4) 🔒 |
| [5주차](https://minggong222.github.io/nogengine-study-notes/#w05) | Brute Force Competition | 프로파일링 · 가시성 판정 · 레이 피킹 | [GameTechLabWeek5](https://github.com/tiresomenist/GameTechLabWeek5) |
| [6주차](https://minggong222.github.io/nogengine-study-notes/#w06) | Editor Mode and PIE (Play In Editor) Mode | 월드 복제 · 객체 참조 재연결 · PIE | [week6_team2](https://github.com/dlrudgh07/week6_team2) |
| [6+주차](https://minggong222.github.io/nogengine-study-notes/#w06-plus) | Clearing the Fog | 깊이 복원 · 높이 안개 · 후처리 | [week6_team2](https://github.com/dlrudgh07/week6_team2) |
| [7주차](https://minggong222.github.io/nogengine-study-notes/#w07) | Let There Be Light | 광원 감쇠 · 노멀 매핑 · 셰이더 바인딩 | [week7_team6](https://github.com/minggong222/week7_team6) |
| [8주차](https://minggong222.github.io/nogengine-study-notes/#w08) | Where there is light, there is also shadow | 섀도 맵 · 깊이 바이어스 · 그림자 필터링 | [week8team7](https://github.com/Kimyoungkyun-jg/week8team7) |
| [9주차](https://minggong222.github.io/nogengine-study-notes/#w09) | Make sure to delegate | Lua 스크립트 수명 · 이벤트 바인딩 | [week9team6](https://github.com/minggong222/week9team6) |
| [9+주차](https://minggong222.github.io/nogengine-study-notes/#w09-plus) | Light, Camera, Action! | 타임라인 · 카메라 컷과 셰이크 · 시간 제어 | [week9team6](https://github.com/minggong222/week9team6) |
| [10주차](https://minggong222.github.io/nogengine-study-notes/#w10) | More Than Just Weight | FBX 좌표계 · 바인드 포즈 · CPU 스키닝 | [Week10_Team01](https://github.com/HyeokJo/Week10_Team01) |
| [10+주차](https://minggong222.github.io/nogengine-study-notes/#w10-plus) | Decal | 위치 복원 · 데칼 투영 · G-buffer 합성 | [Week10_Team01](https://github.com/HyeokJo/Week10_Team01) |
| [11주차](https://minggong222.github.io/nogengine-study-notes/#w11) | Let's go, move! | 포즈 블렌딩 · 상태 머신 · GPU 스키닝 | [GameTechLabWeek11](https://github.com/songkuk1/GameTechLabWeek11) |
| [12주차](https://minggong222.github.io/nogengine-study-notes/#w12) | Dance of the Dust | 이미터 모듈 · 반투명 합성 · 크래시 진단 | [week12team3](https://github.com/Kimyoungkyun-jg/week12team3) |
| [13주차](https://minggong222.github.io/nogengine-study-notes/#w13) | DOF2 | 물리 관절 · 래그돌 · 차량 · 피사계 심도 | [Week13_Team3](https://github.com/bigeaglesman/Week13_Team3) |
| [14주차](https://minggong222.github.io/nogengine-study-notes/#w14) | Walk This Way | 높이맵 지형 · NavMesh · 경로 추종 | [Techlab4_Week14_Team3](https://github.com/akghxhs55/Techlab4_Week14_Team3) |
| [15주차](https://minggong222.github.io/nogengine-study-notes/#w15) | The stage is set. Let the game begin! | 시작 씬 · 게임 루프 · UI · 패키징 | [Techlab4_Week15_Team2](https://github.com/minggong222/Techlab4_Week15_Team2) 🔒 |

</details>
