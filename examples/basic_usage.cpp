#include <logger/logger.hpp>

int main() {
    // 1. Console logging (default).
    SHOW_INFO("Main", "Starting application (console)");
    SHOW_DEBUG("Main", "This message is hidden at INFO level");

    logger::Logger::setLevel(logger::Level::DEBUG);
    SHOW_DEBUG("Main", "DEBUG is now visible");

    // 2. Switch to file output.
    logger::Logger::setOutputFile("app.log");
    SHOW_INFO("File", "This line goes to app.log");
    SHOW_ERROR("DB", "Database connection error (also in file)");

    // 3. Back to console.
    logger::Logger::setOutputConsole();
    SHOW_INFO("Main", "Writing to console again");

    return 0;
}
