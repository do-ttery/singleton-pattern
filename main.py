from singleton import AppConfig


def main():
    # 1. 인스턴스를 두 번 얻어 서로 다른 변수에 저장
    a = AppConfig.get_instance()
    b = AppConfig.get_instance()

    print("=== 1. 동일 인스턴스 비교 ===")
    print(f"id(a) = {id(a)}")
    print(f"id(b) = {id(b)}")
    print(f"a is b -> {a is b}")

    # 2. 첫 번째 변수로 상태 변경 -> 두 번째 변수로 확인
    print("\n=== 2. 상태 공유 확인 ===")
    print(f"변경 전: a.counter = {a.counter}, b.counter = {b.counter}")
    a.increment()
    a.increment()
    a.mode = "dark"
    print("a.increment() 2회 호출, a.mode = 'dark' 로 변경")
    print(f"변경 후: b.counter = {b.counter}, b.mode = {b.mode}")

    # 3. 생성자를 통한 직접 생성 차단 확인
    print("\n=== 3. 직접 생성 차단 확인 ===")
    try:
        AppConfig()
    except TypeError as e:
        print(f"AppConfig() 호출 -> TypeError: {e}")


if __name__ == "__main__":
    main()
