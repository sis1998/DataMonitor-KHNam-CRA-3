# DataMonitor

콘솔 기반 데이터 관리자 도구 PoC.  
JSON 파일(`data.json`)을 통해 레코드(ID / 이름 / 생일)를 읽고 쓰며, 10초마다 자동으로 화면을 갱신합니다. 한국어 입출력을 지원합니다.

## 빌드 환경

- Visual Studio 2022 (MSVC v145)
- C++20
- Windows 10+, x64

## 빌드 방법

**Visual Studio:** `DataMonitor-KHNam-CRA-3.slnx` 열고 `Ctrl+Shift+B`

**MSBuild:**
```
msbuild DataMonitor-KHNam-CRA-3.vcxproj /p:Configuration=Debug /p:Platform=x64
```

출력: `x64\Debug\DataMonitor-KHNam-CRA-3.exe`

## 사전 준비 — nlohmann/json

JSON 파싱에 [nlohmann/json](https://github.com/nlohmann/json) (header-only)을 사용합니다.

1. [최신 릴리즈](https://github.com/nlohmann/json/releases)에서 `json.hpp` 다운로드
2. 프로젝트 루트에 `nlohmann/` 폴더 생성 후 `json.hpp` 배치

```
DataMonitor-KHNam-CRA-3/
└── nlohmann/
    └── json.hpp   ← 여기에 위치
```

## 실행

```
x64\Debug\DataMonitor-KHNam-CRA-3.exe
```

실행 파일과 같은 디렉터리에 `data.json`이 없으면 자동으로 빈 파일을 생성합니다.

## 조작 키

| 키 | 동작 |
|---|---|
| `A` | 레코드 추가 |
| `D` | 레코드 삭제 |
| `E` | 레코드 수정 |
| `Q` | 종료 |

## 데이터 형식

```json
[
  { "id": 1, "name": "홍길동", "birthday": "1990-05-23" }
]
```
