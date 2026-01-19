#include <chrono>
#include <format>
#include <windows.h>
#include "LOGGER.h"

int main() {
	ShowWindow(GetConsoleWindow(), SW_HIDE);

	static const std::string path = "C://TimeLogs";
	static const std::string file = "times.log";
	static mytool::LOGGER logger(path, file);

	auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
	auto local_time = std::chrono::zoned_time{ std::chrono::current_zone(), now };

	logger.log(std::format("{:%Y年%m月%d日 %H:%M:%S}", local_time));
	return 0;
}
