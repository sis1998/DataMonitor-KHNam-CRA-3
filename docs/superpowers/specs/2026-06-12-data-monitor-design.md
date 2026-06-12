# DataMonitor 설계 문서

**날짜:** 2026-06-12  
**프로젝트:** DataMonitor-KHNam-CRA-3  
**목적:** JSON 파일 기반 레코드(Id/이름/생일)를 콘솔에서 실시간 조회·관리하는 PoC 관리자 도구

---

## 1. 환경 및 전제 조건

- **언어/표준:** C++20
- **툴셋:** MSVC v145 (Visual Studio 2022)
- **플랫폼:** Windows 10+, Console 애플리케이션 (x64)
- **한국어 지원:** 실행 시 `SetConsoleOutputCP(65001)` + `SetConsoleCP(65001)` 호출로 UTF-8 코드페이지 설정
- **JSON 라이브러리:** nlohmann/json (header-only, `single_include/nlohmann/json.hpp`)
- **데이터 파일:** 실행 파일 기준 상대경로 `data.json`

---

## 2. 데이터 구조

### C++ 구조체

```cpp
struct Record {
    int         id;
    std::string name;      // UTF-8
    std::string birthday;  // "YYYY-MM-DD"
};
```

### JSON 파일 형식

```json
[
  { "id": 1, "name": "홍길동", "birthday": "1990-05-23" },
  { "id": 2, "name": "김철수", "birthday": "1985-11-01" }
]
```

---

## 3. 아키텍처

### 컴포넌트 구성

```
main.cpp
├── DataStore          (데이터 CRUD + JSON 직렬화)
├── Renderer           (콘솔 화면 그리기)
└── InputHandler       (키 입력 감지 + 조작 프롬프트)
```

### 컴포넌트별 책임

| 컴포넌트 | 책임 |
|---|---|
| `DataStore` | `vector<Record>` 보관, JSON 읽기/쓰기, CRUD 메서드 제공 |
| `Renderer` | `system("cls")` 후 헤더·목록·조작 힌트·상태 메시지 출력 |
| `InputHandler` | `_kbhit()` 키 감지, 추가/삭제/수정 프롬프트, 입력 유효성 검사 |

---

## 4. 메인 루프

```
시작
 └─ UTF-8 콘솔 설정 (SetConsoleOutputCP / SetConsoleCP)
 └─ DataStore::load("data.json")
 └─ 루프:
      ├─ Renderer::draw()              // 화면 클리어 후 전체 재출력
      ├─ 10초 대기 (Sleep(50) × 200회)
      │    └─ 매 틱마다 _kbhit() 체크
      │         └─ 키 감지 시 → InputHandler::prompt()
      │              └─ 조작 완료 후 → DataStore::save() → 루프 재시작
      └─ 10초 경과 시 → DataStore::load() → 루프 재시작
```

- 조작 중에는 타이머가 리셋되어 조작 완료 후 새로운 10초 카운트 시작
- `Q` 키 입력 시 루프 탈출 후 정상 종료

---

## 5. 화면 레이아웃

### 모니터 화면 (자동 갱신 뷰)

```
========================================
  DataMonitor v1.0  [10초마다 자동 갱신]
  마지막 갱신: 14:32:05
========================================
 ID  이름              생일
----------------------------------------
  1  홍길동            1990-05-23
  2  김철수            1985-11-01
  3  이영희            2001-03-15
----------------------------------------
 총 3건

 [A] 추가  [D] 삭제  [E] 수정  [Q] 종료
========================================
```

---

## 6. 조작 흐름

### 추가 (`A` 키)

```
이름 입력: 박민준
생일 입력 (YYYY-MM-DD): 1995-07-20
→ ID = 현재 최대 ID + 1 자동 부여
→ data.json 저장 후 화면 즉시 갱신
```

### 삭제 (`D` 키)

```
삭제할 ID 입력: 2
'김철수' 을(를) 삭제하시겠습니까? (Y/N): Y
→ data.json 저장 후 화면 즉시 갱신
```

### 수정 (`E` 키)

```
수정할 ID 입력: 1
이름 입력 (현재: 홍길동, 엔터 시 유지): 홍길순
생일 입력 (현재: 1990-05-23, 엔터 시 유지):
→ data.json 저장 후 화면 즉시 갱신
```

---

## 7. 입력 유효성 검사

| 항목 | 규칙 |
|---|---|
| 이름 | 빈 문자열 불가, 재입력 요청 |
| 생일 | `YYYY-MM-DD` 형식 정규식 검사, 불일치 시 재입력 요청 |
| ID (삭제/수정) | 존재하는 ID인지 확인, 없으면 오류 메시지 후 재입력 요청 |

---

## 8. 파일 처리 및 오류 처리

| 상황 | 동작 |
|---|---|
| `data.json` 없음 (최초 실행) | 빈 배열 `[]` 로 새 파일 생성 후 진행 |
| 파일 읽기 실패 (권한 등) | 오류 메시지 출력 후 프로그램 종료 |
| JSON 파싱 오류 (파일 손상) | 오류 메시지 + 파일 경로 표시 후 종료 |
| 저장 실패 | 화면 하단에 `[저장 실패]` 경고 표시, 메모리 데이터는 유지 |

조작 중 오류는 모니터 화면 하단 상태바에 표시되고, 다음 갱신 시 자동 소거됩니다:

```
 [오류] 생일 형식이 올바르지 않습니다. (YYYY-MM-DD)
```

---

## 9. 파일 구성 (예정)

```
DataMonitor-KHNam-CRA-3/
├── main.cpp
├── DataStore.h / DataStore.cpp
├── Renderer.h / Renderer.cpp
├── InputHandler.h / InputHandler.cpp
├── Record.h
├── single_include/nlohmann/json.hpp
└── data.json                        (런타임 생성)
```
