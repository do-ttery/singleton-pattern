#ifndef SINGLETON_H
#define SINGLETON_H

#include <string>

// Singleton 클래스: 프로그램 전체에서 단 하나의 인스턴스만 존재한다.
class AppConfig {
public:
    // 유일한 인스턴스를 반환한다.
    static AppConfig& getInstance() {
        // 함수 안의 static 지역 변수: 처음 호출될 때 단 한 번만 생성되고,
        // 프로그램이 끝날 때까지 같은 메모리에 남아 있다.
        static AppConfig instance;
        return instance;
    }

    // 복사/이동으로 두 번째 객체가 생기는 것을 막는다.
    AppConfig(const AppConfig&) = delete;
    AppConfig& operator=(const AppConfig&) = delete;
    AppConfig(AppConfig&&) = delete;
    AppConfig& operator=(AppConfig&&) = delete;

    int increment() { return ++counter; }
    int getCounter() const { return counter; }

    void setMode(const std::string& m) { mode = m; }
    const std::string& getMode() const { return mode; }

private:
    // 생성자를 private으로 두어 외부에서 AppConfig a; 처럼 만들 수 없게 한다.
    AppConfig() : counter(0), mode("default") {}

    int counter;
    std::string mode;
};

#endif
