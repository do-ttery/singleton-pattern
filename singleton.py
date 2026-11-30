class AppConfig:
    """Singleton 클래스: 프로그램 전체에서 단 하나의 인스턴스만 존재한다."""

    _instance = None  # 유일한 인스턴스를 보관하는 클래스 변수

    def __new__(cls, *args, **kwargs):
        # 생성자 AppConfig()로 직접 객체를 만드는 것을 막는다.
        raise TypeError("AppConfig()로 직접 생성할 수 없습니다. AppConfig.get_instance()를 사용하세요.")

    @classmethod
    def get_instance(cls):
        # 처음 요청될 때만 객체를 만들고, 이후에는 보관된 객체를 그대로 반환한다.
        if cls._instance is None:
            instance = object.__new__(cls)  # 막아 둔 __new__를 우회해 내부에서만 생성
            instance.counter = 0
            instance.mode = "default"
            cls._instance = instance
        return cls._instance

    def increment(self):
        self.counter += 1
        return self.counter
