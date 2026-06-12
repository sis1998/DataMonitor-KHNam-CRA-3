## Project Overview

PoC 콘솔 관리자 도구 ? JSON 파일을 통해 데이터를 읽고 쓰며, 저장된 레코드(Id, 이름, 생일)를 실시간으로 콘솔에 조회·관리한다.

## Build

**Visual Studio (GUI):** `DataMonitor-KHNam-CRA-3.slnx` 열고 `Ctrl+Shift+B`

**MSBuild (CLI):**
```
msbuild DataMonitor-KHNam-CRA-3.vcxproj /p:Configuration=Debug /p:Platform=x64
msbuild DataMonitor-KHNam-CRA-3.vcxproj /p:Configuration=Release /p:Platform=x64
```

출력 바이너리 위치: `x64\Debug\` 또는 `x64\Release\`

## Project Configuration

- **표준:** C++20 (`/std:c++20`)
- **툴셋:** MSVC v145 (Visual Studio 2022)
- **타깃:** Windows 10, Console 애플리케이션
- **문자셋:** UTF-8
- **플랫폼:** x64 (기본), Win32

## Architecture

### 데이터 구조

레코드 1건은 다음 필드로 구성된다:
- `id` ? 고유 식별자 (정수 또는 문자열)
- `name` ? 이름
- `birthday` ? 생년월일 (ISO 8601, e.g. `"1990-05-23"`)

### JSON I/O

외부 JSON 라이브러리를 사용한다. 권장 선택지:
- **nlohmann/json** (header-only, `single_include/nlohmann/json.hpp`) ? 의존성이 가장 단순

JSON 파일 경로는 실행파일 기준 상대경로(`data.json`)로 고정하거나 커맨드라인 인자로 받는다.

### 콘솔 루프 구조

```
main()
 └─ DataStore::load(path)        // JSON → 메모리
 └─ AdminConsole::run()          // 입력 루프
      ├─ list    → DataStore::getAll()
      ├─ add     → DataStore::add() → DataStore::save(path)
      ├─ remove  → DataStore::remove(id) → DataStore::save(path)
      └─ quit    → 종료
```

`DataStore`는 데이터 CRUD + JSON 직렬화/역직렬화를 담당하고, `AdminConsole`은 커맨드 파싱과 출력 포맷만 담당한다 (단일 책임).

## vcxproj에 소스 파일 추가하기

새 `.cpp`/`.h` 파일을 만든 뒤 `DataMonitor-KHNam-CRA-3.vcxproj`의 `<ItemGroup>` 블록에 추가한다:

```xml
<ItemGroup>
  <ClCompile Include="main.cpp" />
  <ClCompile Include="DataStore.cpp" />
  <ClInclude Include="DataStore.h" />
</ItemGroup>
```

헤더-온리 라이브러리는 `<ClInclude>`로 등록하거나 `AdditionalIncludeDirectories`에 경로를 추가한다.
