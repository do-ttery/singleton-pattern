# Singleton 패턴 구현 (11주차 실습)

## 언어 및 실행 환경
- 언어: C++ (C++17)
- 컴파일러: Apple clang version 21.0.0
- OS: macOS

## 파일 구성
| 파일 | 설명 |
|---|---|
| `Singleton.h` | Singleton 클래스 `AppConfig` 구현 |
| `main.cpp` | 동일 인스턴스 비교 / 상태 공유를 확인하는 실행 코드 |

## 실행 방법
```bash
clang++ -std=c++17 -o singleton main.cpp   # g++ -std=c++17 -o singleton main.cpp 도 가능
./singleton
```

## 실행 결과
```
=== 1. 동일 인스턴스 비교 ===
&a = 0x104eec000
&b = 0x104eec000
&a == &b -> true

=== 2. 상태 공유 확인 ===
변경 전: a.counter = 0, b.counter = 0
a.increment() 2회 호출, a.setMode("dark") 로 변경
변경 후: b.counter = 2, b.mode = dark
```
(주소 값은 실행할 때마다 달라질 수 있지만, `&a`와 `&b`는 항상 서로 같습니다.)

### 직접 생성 차단 확인
`main.cpp`에서 `AppConfig c;` 또는 `AppConfig d = a;` 주석을 풀면 컴파일 에러가 발생합니다.
```
error: calling a private constructor of class 'AppConfig'
error: call to deleted constructor of 'AppConfig'
```

## 설명
인스턴스는 `getInstance()` 함수 안의 `static` 지역 변수 `instance`에 보관됩니다.
`static` 지역 변수는 함수가 처음 호출될 때 단 한 번만 초기화되고 프로그램이 끝날 때까지 유지되므로, `getInstance()`를 여러 번 호출해도 새 객체가 만들어지지 않고 같은 객체의 참조가 반환됩니다.
또한 생성자를 `private`으로 두고 복사·이동 생성자와 대입 연산자를 `delete`해서 외부에서 임의로 객체를 만들거나 복사할 수 없게 했습니다.
두 참조 `a`, `b`의 주소(`&a`, `&b`)가 같고 `&a == &b`가 `true`이므로 값만 같은 것이 아니라 메모리상 같은 객체를 가리킵니다.
실제로 `a`로 카운터와 설정 값을 바꾼 뒤 `b`로 읽었을 때 바뀐 값(`counter = 2`, `mode = dark`)이 그대로 보이는 것도 하나의 인스턴스를 공유한다는 근거입니다.
