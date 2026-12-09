# NogEngine

[minggong222](https://github.com/minggong222) · 크래프톤 정글 Game Tech Lab 4기

**게임 엔진·그래픽스 개발 포트폴리오**

C++20 · Direct3D 11 · Windows x64

**[W01~W15+ 핵심 키워드 학습 페이지](https://minggong222.github.io/nogengine-study-notes/#keyword-index)**

1~15주차와 세 번의 확장 주차(6+·9+·10+)를 담은 개발 기록입니다. 첫 주에 만든 2D 게임의 입력과 게임 루프에서 출발해, 3D 씬을 편집하고 조명·애니메이션·물리를 적용한 뒤 독립 실행 게임으로 패키징하기까지의 과정을 정리했습니다.

[15주차 게임 제작](https://minggong222.github.io/nogengine-study-notes/#w15) · [Aperture Relay 시연 기록](PhysicsProj/ApertureRelay.md) · [엔진 구조와 설계](Docs/Portfolio.md) · [빌드와 실행](#빌드와-실행)

## 주요 구현 한눈에 보기

| 분야 | NogEngine에서 어떻게 동작하는가 | 관련 주차 |
| --- | --- | --- |
| 엔진·에디터 | 여러 뷰포트에서 같은 씬을 편집하고, 플레이를 시작하면 편집 월드를 복제해 실행합니다. | [4주차](https://minggong222.github.io/nogengine-study-notes/#w04) · [6주차](https://minggong222.github.io/nogengine-study-notes/#w06) |
| 렌더링 | 광원 시점에서 얻은 깊이로 그림자를 판정하고, 화면 깊이에서 위치를 복원해 안개와 데칼을 적용합니다. | [6+주차](https://minggong222.github.io/nogengine-study-notes/#w06-plus) · [8주차](https://minggong222.github.io/nogengine-study-notes/#w08) · [10+주차](https://minggong222.github.io/nogengine-study-notes/#w10-plus) |
| 애니메이션 | FBX에서 본과 정점 가중치를 읽고, 애니메이션 그래프에서 섞은 포즈로 메시를 변형합니다. | [10주차](https://minggong222.github.io/nogengine-study-notes/#w10) · [11주차](https://minggong222.github.io/nogengine-study-notes/#w11) |
| 파티클·물리·이동 | 이미터 모듈이 입자를 갱신하고, PhysX가 관절과 차량을 시뮬레이션합니다. 지형 위의 이동 경로는 NavMesh에서 찾습니다. | [12주차](https://minggong222.github.io/nogengine-study-notes/#w12) · [13주차](https://minggong222.github.io/nogengine-study-notes/#w13) · [14주차](https://minggong222.github.io/nogengine-study-notes/#w14) |
| 게임플레이·배포 | Lua 이벤트로 게임 상태를 갱신하고, 카메라 컷과 셰이크로 장면을 연출합니다. 패키징한 프로젝트는 지정된 시작 씬으로 진입합니다. | [9주차](https://minggong222.github.io/nogengine-study-notes/#w09) · [9+주차](https://minggong222.github.io/nogengine-study-notes/#w09-plus) · [15주차](https://minggong222.github.io/nogengine-study-notes/#w15) |

## 주차별 목차

**주차**를 누르면 개념과 NogEngine의 구현 설명을, **원본 저장소**를 누르면 당시 팀 프로젝트를 볼 수 있습니다. 🔒는 비공개 저장소입니다.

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

## 기술별 바로가기

- **엔진·에디터** · [좌표 변환과 기즈모](https://minggong222.github.io/nogengine-study-notes/#w02) → [다중 뷰포트](https://minggong222.github.io/nogengine-study-notes/#w04) → [에디터 내 플레이](https://minggong222.github.io/nogengine-study-notes/#w06)
- **렌더링** · [텍스처](https://minggong222.github.io/nogengine-study-notes/#w03) · [피킹 최적화](https://minggong222.github.io/nogengine-study-notes/#w05) · [조명과 노멀 맵](https://minggong222.github.io/nogengine-study-notes/#w07) · [섀도 맵](https://minggong222.github.io/nogengine-study-notes/#w08)
- **캐릭터·시뮬레이션** · [FBX 임포트](https://minggong222.github.io/nogengine-study-notes/#w10) → [애니메이션 재생](https://minggong222.github.io/nogengine-study-notes/#w11) · [래그돌과 차량](https://minggong222.github.io/nogengine-study-notes/#w13) · [경로 탐색](https://minggong222.github.io/nogengine-study-notes/#w14)
- **게임 제작** · [게임 루프](https://minggong222.github.io/nogengine-study-notes/#w01) → [게임플레이 이벤트](https://minggong222.github.io/nogengine-study-notes/#w09) → [카메라 연출](https://minggong222.github.io/nogengine-study-notes/#w09-plus) → [독립 실행](https://minggong222.github.io/nogengine-study-notes/#w15)

## 원본과 기술 문서

주차별 원본은 팀이 당시 작업한 저장소입니다. 확장 주차는 같은 주차의 원본을 공유합니다. 현재 NogEngine에서 각 기능이 어떻게 이어지는지는 [주차별 개념 노트](https://minggong222.github.io/nogengine-study-notes/#keyword-index)에 정리했습니다.

모듈 간 의존성과 객체 수명은 [포트폴리오 기술 문서](Docs/Portfolio.md), 파일별 역할은 [전체 파일 목록](Docs/File-Index.md)에서 찾을 수 있습니다. 프로젝트를 여는 방법과 기본 구성은 [Third Person 템플릿 안내](Templates/ThirdPerson/README.md)에 있습니다.

## Nog 문서

### 엔진 구조

| 영역 | 하는 일 |
| --- | --- |
| Core · CoreUObject · Serialization | 수학과 시간, UObject 식별과 리플렉션, 아카이브를 제공합니다. |
| Engine · Asset · PhysicsRuntime · Script | 월드와 액터를 갱신하고 씬, 에셋, 물리, 스크립트를 처리합니다. |
| RenderCore · Renderer | 장면을 렌더러에 전달할 인터페이스를 정의하고 Direct3D 11 렌더 패스를 실행합니다. |
| Editor · NogGame · NogHeaderTool | 씬 편집과 에디터 내 실행, 독립 실행, 리플렉션 등록 코드 생성을 담당합니다. |

```mermaid
flowchart LR
    Input["입력 수집"] --> World["월드와 액터 갱신"]
    World --> Scene["렌더 장면 동기화"]
    Scene --> Render["그림자 · 조명 · 후처리"]
    Render --> Present["화면 출력"]
```

프레임은 입력을 수집하고 액터와 컴포넌트의 `Tick`을 처리합니다. PhysX는 고정 길이 스텝으로 물리를 진행합니다. 변경된 렌더 컴포넌트는 `SynchronizeWorld`를 거쳐 렌더 장면에 반영됩니다.

### 전체 엔진 문서

전체 클래스 관계와 API 문서를 생성하려면 저장소 루트에서 아래 명령을 실행한 뒤 `Build/Documentation/Site/index.html`을 브라우저에서 엽니다. [엔진 구조 페이지 원본](Docs/Index.html) · [엔진 지도 원본](Docs/nog-engine-atlas.html)

```powershell
pwsh -File Scripts/BuildDocumentation.ps1 -InstallTools -AllowIncompleteDocumentation
```

## 빌드와 실행

1. Visual Studio 2022 또는 2026에 **C++ 데스크톱 개발** 워크로드와 Windows SDK를 설치합니다.
2. 저장소 루트에서 `Build.bat`를 실행해 의존성을 복원하고 솔루션을 생성합니다.
3. 생성된 `Nog.sln` 또는 `Nog.slnx`에서 `Debug | x64`로 빌드합니다.
4. `Binaries/Debug/Nog.exe`를 실행하고 프로젝트 브라우저에서 `.nproject`를 엽니다. 샘플 맵과 에셋은 `PhysicsProj/PhysicsProj.nproject`에서 둘러볼 수 있습니다. 이전 시연 조작은 삭제된 게임용 Lua 스크립트에 의존합니다. [샘플 프로젝트 안내](PhysicsProj/README.md)
