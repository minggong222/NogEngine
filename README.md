<h1 align="center">
  <img src="Resources/Branding/Nog.png" width="34" height="34" alt="">
  NogEngine
</h1>

<p align="center">
  <strong>씬 편집부터 독립 실행 게임까지</strong><br>
  Windows x64용 게임 엔진 · 크래프톤 정글 Game Tech Lab 4기
</p>

<p align="center">
  <img src="Resources/Branding/NogEngine-Tech-Stack.png" width="480" alt="C++20, Direct3D 11, HLSL, Dear ImGui, Lua, PhysX">
</p>

<p align="center">
  <a href="https://github.com/minggong222">김민곤</a> ·
  <a href="#주차별-기능">주차별 기능</a> ·
  <a href="#빌드와-실행">빌드와 실행</a> ·
  <a href="Docs/Portfolio.md">엔진 설계</a> ·
  <a href="https://minggong222.github.io/nogengine-study-notes/#keyword-index">학습 노트</a>
</p>

## 주차별 기능

Game Tech Lab 1~15주차와 확장 주차에서 다룬 기능입니다. 주차 번호는 학습 노트나 엔진 문서로 연결됩니다. **포트폴리오**에서 주차별 README와 소스를 볼 수 있습니다. 🔒는 비공개 저장소입니다.

| 주차 | 주제 | 핵심 기능 | GitHub 저장소 |
| --- | --- | --- | --- |
| [01](https://minggong222.github.io/nogengine-study-notes/#w01) | 2D 게임 제작 | 키보드·마우스 입력 · 게임 시작/종료/재시작 · 독립 실행 빌드 | [W01 포트폴리오](https://github.com/minggong222/NogEngine-Week01) · [원본](https://github.com/JungleTechLabWeek1CLK/TheLastCircle) |
| [02](https://minggong222.github.io/nogengine-study-notes/#w02) | 2D에서 3D로 | MVP 좌표 변환 · 레이 피킹 · 트랜스폼 기즈모 · 씬 저장/로드 · UObject | [W02 포트폴리오](https://github.com/minggong222/NogEngine-Week02) · [원본](https://github.com/TechLabWeek2/Week2) |
| [03](https://minggong222.github.io/nogengine-study-notes/#w03) | 텍스처와 와이어프레임 | 텍스처 아틀라스·SubUV · 빌보드 · BatchLine · AABB · 씬 관리 | [W03 포트폴리오](https://github.com/minggong222/NogEngine-Week03) · [원본](https://github.com/Hminnim/Macaw/tree/Develop) |
| [04](https://minggong222.github.io/nogengine-study-notes/#w04) | OBJ와 다중 뷰포트 | OBJ 임포트 · StaticMesh · 머티리얼 · 에셋 파이프라인 · 다중 뷰포트 | [W04 포트폴리오](https://github.com/minggong222/NogEngine-Week04) 🔒 · [원본](https://github.com/grukall/Week4) 🔒 |
| [05](https://minggong222.github.io/nogengine-study-notes/#w05) | 렌더링 최적화 | 대규모 씬 프로파일링 · 피킹 성능 · 프러스텀 컬링 · BVH · 렌더 상태 정렬 | [W05 포트폴리오](https://github.com/minggong222/NogEngine-Week05) · [원본](https://github.com/tiresomenist/GameTechLabWeek5) |
| [06](https://minggong222.github.io/nogengine-study-notes/#w06) | Play in Editor | 편집·플레이 월드 · 객체 복제 · Actor/Component · Tick · BeginPlay/EndPlay | [W06 포트폴리오](https://github.com/minggong222/NogEngine-Week06) · [원본](https://github.com/dlrudgh07/week6_team2) |
| [06+](https://minggong222.github.io/nogengine-study-notes/#w06-plus) | 안개와 후처리 | Scene Depth · 거리/높이 안개 · Full-Screen Quad · 멀티패스 렌더링 | [W06 포트폴리오](https://github.com/minggong222/NogEngine-Week06) · [원본](https://github.com/dlrudgh07/week6_team2) |
| [07](https://minggong222.github.io/nogengine-study-notes/#w07) | 조명 | Forward Shading · 광원 컴포넌트 · Uber Shader · 라이트 컬링 · 노멀 매핑 | [W07 포트폴리오](https://github.com/minggong222/NogEngine-Week07) · [원본](https://github.com/minggong222/week7_team6) |
| [08](https://minggong222.github.io/nogengine-study-notes/#w08) | 그림자 | 광원별 섀도 맵 · Caster/Receiver · Depth Bias · PCF/PCSS | [W08 포트폴리오](https://github.com/minggong222/NogEngine-Week08) · [원본](https://github.com/Kimyoungkyun-jg/week8team7) |
| [09](https://minggong222.github.io/nogengine-study-notes/#w09) | Lua 게임플레이 | LuaJIT · 스크립트 바인딩 · Hit/Overlap 이벤트 · Delegate · Coroutine | [W09 포트폴리오](https://github.com/minggong222/NogEngine-Week09) · [원본](https://github.com/minggong222/week9team6) |
| [09+](https://minggong222.github.io/nogengine-study-notes/#w09-plus) | 카메라와 시네마틱 | PlayerCameraManager · 카메라 전환/셰이크 · Spring Arm · 페이드/레터박스 · 히트 스톱 | [W09 포트폴리오](https://github.com/minggong222/NogEngine-Week09) · [원본](https://github.com/minggong222/week9team6) |
| [10](https://minggong222.github.io/nogengine-study-notes/#w10) | FBX와 스키닝 | FBX SDK · 스켈레탈 메시 · 본 계층/정점 가중치 · Reference Pose · CPU 스키닝 | [W10 포트폴리오](https://github.com/minggong222/NogEngine-Week10) · [원본](https://github.com/HyeokJo/Week10_Team01) |
| [10+](https://minggong222.github.io/nogengine-study-notes/#w10-plus) | 데칼 | 투영 데칼 · 전용 셰이더/렌더 패스 · Fade In/Out · 수신 설정 · 렌더 통계 | [W10 포트폴리오](https://github.com/minggong222/NogEngine-Week10) · [원본](https://github.com/HyeokJo/Week10_Team01) |
| [11](https://minggong222.github.io/nogengine-study-notes/#w11) | 스켈레탈 애니메이션 | 포즈 블렌딩 · BlendSpace1D · 상태 머신 · 시퀀스 뷰어 · Anim Notify · GPU 스키닝 | [W11 포트폴리오](https://github.com/minggong222/NogEngine-Week11) · [원본](https://github.com/songkuk1/GameTechLabWeek11) |
| [12](https://minggong222.github.io/nogengine-study-notes/#w12) | 파티클 | 파티클 에디터 · Sprite/Mesh Emitter · 수명/속도 모듈 · 동적 버퍼 · 반투명 합성 | [W12 포트폴리오](https://github.com/minggong222/NogEngine-Week12) · [원본](https://github.com/Kimyoungkyun-jg/week12team3) |
| [13](https://minggong222.github.io/nogengine-study-notes/#w13) | 물리와 피사계 심도 | Physics Asset Editor · 강체와 관절 · 래그돌 · 물리 디버그 표시 · 피사계 심도 | [W13 포트폴리오](https://github.com/minggong222/NogEngine-Week13) · [원본](https://github.com/bigeaglesman/Week13_Team3) |
| [14](https://minggong222.github.io/nogengine-study-notes/#w14) | 지형과 길찾기 | 16비트 높이맵 · 청크 컬링/LOD · SplatMap · PhysX Heightfield · Recast/Detour 경로 탐색 | [W14 포트폴리오](https://github.com/minggong222/NogEngine-Week14) · [원본](https://github.com/akghxhs55/Techlab4_Week14_Team3) |
| [15](https://minggong222.github.io/nogengine-study-notes/#w15) | 최종 게임 | 자체 엔진 게임 제작 · Lua 게임 로직 · 게임패드 · 조작 안내 · 에디터/독립 실행 빌드 | [W15 포트폴리오](https://github.com/minggong222/NogEngine-Week15) 🔒 · [원본](https://github.com/minggong222/Techlab4_Week15_Team2) 🔒 |
| [15+](Docs/Portfolio.md) | 엔진 문서화 | 코드 주석 · 클래스 계층도 · 브랜치/태그 정리 · 포트폴리오 문서 | — |

## 빌드와 실행

1. Visual Studio 2022 또는 2026에 **C++ 데스크톱 개발** 워크로드와 Windows SDK를 설치합니다.
2. 저장소 루트에서 [Build.bat](Build.bat)를 실행해 의존성을 복원하고 솔루션을 생성합니다.
3. 생성된 `Nog.sln` 또는 `Nog.slnx`에서 `Debug | x64`로 빌드합니다.
4. `Binaries/Debug/Nog.exe`를 실행하고 프로젝트 브라우저에서 `.nproject`를 엽니다. 샘플 맵과 에셋은 [PhysicsProj](PhysicsProj/README.md)에서 둘러볼 수 있습니다. Aperture Relay의 이전 시연 조작에는 당시의 Lua 스크립트가 필요합니다.

[Third Person 템플릿](Templates/ThirdPerson/README.md) · [Aperture Relay 시연 기록](PhysicsProj/ApertureRelay.md) · [엔진 설계와 문서 생성](Docs/Portfolio.md) · [전체 파일 목록](Docs/File-Index.md)
