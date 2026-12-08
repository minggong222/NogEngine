# NogEngine

NogEngine은 Windows x64용 C++20·Direct3D 11 게임 엔진입니다. 에디터에서 씬을 편집하고 Play In Editor로 실행한 뒤, 같은 프로젝트를 독립 실행 게임으로 내보낼 수 있습니다.

## 빌드와 실행

1. Visual Studio 2022 또는 2026에 C++ 데스크톱 개발 워크로드와 Windows SDK를 설치합니다.
2. 저장소 루트에서 `Build.bat`를 실행해 의존성을 복원하고 솔루션을 생성합니다.
3. 생성된 `Nog.sln` 또는 `Nog.slnx`를 열고 `Debug | x64`로 빌드합니다.
4. `Binaries/Debug/Nog.exe`에서 프로젝트 브라우저를 열고 프로젝트를 선택합니다.

## 문서

- [W15+ 엔진 기술 문서](Docs/W15-Plus.md) — 엔진 구조도, 핵심 코드 흐름, 에디터·독립 실행 확인, 저장소 운영과 제출물 점검
- [Nog 문서](Docs/Index.html) — 모듈별 문서와 엔진 지도
