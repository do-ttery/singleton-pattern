#include <iostream>
#include "Singleton.h"

int main() {
    // 1. 인스턴스를 두 번 얻어 서로 다른 변수(참조)에 저장
    AppConfig& a = AppConfig::getInstance();
    AppConfig& b = AppConfig::getInstance();

    std::cout << "=== 1. 동일 인스턴스 비교 ===\n";
    std::cout << "&a = " << &a << "\n";
    std::cout << "&b = " << &b << "\n";
    std::cout << "&a == &b -> " << std::boolalpha << (&a == &b) << "\n";

    // 2. 첫 번째 변수로 상태 변경 -> 두 번째 변수로 확인
    std::cout << "\n=== 2. 상태 공유 확인 ===\n";
    std::cout << "변경 전: a.counter = " << a.getCounter()
              << ", b.counter = " << b.getCounter() << "\n";
    a.increment();
    a.increment();
    a.setMode("dark");
    std::cout << "a.increment() 2회 호출, a.setMode(\"dark\") 로 변경\n";
    std::cout << "변경 후: b.counter = " << b.getCounter()
              << ", b.mode = " << b.getMode() << "\n";

    // 3. 직접 생성은 컴파일 단계에서 막힌다 (아래 줄의 주석을 풀면 컴파일 에러)
    // AppConfig c;                 // error: calling a private constructor
    // AppConfig d = a;             // error: call to deleted constructor

    return 0;
}
