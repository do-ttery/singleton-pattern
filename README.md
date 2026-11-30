# Singleton 패턴 구현 (11주차 실습)

## 언어 및 실행 환경
- 언어: Python
- 버전: Python 3.14.5
- OS: macOS

## 파일 구성
| 파일 | 설명 |
|---|---|
| `singleton.py` | Singleton 클래스 `AppConfig` 구현 |
| `main.py` | 동일 인스턴스 비교 / 상태 공유 / 직접 생성 차단을 확인하는 실행 코드 |

## 실행 방법
```bash
python3 main.py
```

## 실행 결과
```
=== 1. 동일 인스턴스 비교 ===
id(a) = 4304439008
id(b) = 4304439008
a is b -> True

=== 2. 상태 공유 확인 ===
변경 전: a.counter = 0, b.counter = 0
a.increment() 2회 호출, a.mode = 'dark' 로 변경
변경 후: b.counter = 2, b.mode = dark

=== 3. 직접 생성 차단 확인 ===
AppConfig() 호출 -> TypeError: AppConfig()로 직접 생성할 수 없습니다. AppConfig.get_instance()를 사용하세요.
```
(`id()` 값은 실행할 때마다 달라질 수 있지만, `a`와 `b`의 값은 항상 서로 같습니다.)

## 설명
인스턴스는 `AppConfig` 클래스의 클래스 변수 `_instance`에 보관됩니다.
`get_instance()`는 `_instance`가 `None`일 때, 즉 처음 호출될 때만 객체를 만들고 이후에는 이미 보관된 객체를 그대로 반환하기 때문에 반복해서 요청해도 새 객체가 만들어지지 않습니다.
또한 `__new__`에서 `TypeError`를 발생시켜 `AppConfig()`처럼 생성자로 임의의 인스턴스를 만드는 것을 막았습니다.
두 변수 `a`, `b`는 `id()` 값이 같고 `a is b`가 `True`이므로 값만 같은 것이 아니라 메모리상 같은 객체를 가리킵니다.
실제로 `a`로 카운터와 설정 값을 바꾼 뒤 `b`로 읽었을 때 바뀐 값(`counter = 2`, `mode = dark`)이 그대로 보이는 것도 하나의 인스턴스를 공유한다는 근거입니다.
