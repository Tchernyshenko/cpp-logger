#include <cassert>
#include <iostream>
#include <logger/logger.hpp>
#include <thread>

void testLogLevels() {
    // Test 1: level filtering.
    logger::Logger::setLevel(logger::Level::WARN);

    // These would not be printed (logic check only, not console capture).
    // A production test would intercept the stream; here we verify atomics.
    assert(logger::g_log_level.load() == logger::Level::WARN);

    logger::Logger::setLevel(logger::Level::DEBUG);
    assert(logger::g_log_level.load() == logger::Level::DEBUG);

    std::cout << "✓ Level test passed" << std::endl;
}

void testThreadSafety() {
    // Test 2: thread safety.
    logger::Logger::setLevel(logger::Level::DEBUG);

    std::thread t1([]() {
        for (int i = 0; i < 100; ++i) {
            SHOW_INFO("Thread1", "Message " + std::to_string(i));
        }
    });

    std::thread t2([]() {
        for (int i = 0; i < 100; ++i) {
            SHOW_INFO("Thread2", "Message " + std::to_string(i));
        }
    });

    t1.join();
    t2.join();

    std::cout << "✓ Thread safety test passed" << std::endl;
}

int main() {
    std::cout << "=== Running logger tests ===" << std::endl;
    testLogLevels();
    testThreadSafety();
    std::cout << "=== All tests passed ===" << std::endl;
    return 0;
}
