#include <chrono>
#include <format>
#include <fstream>
#include <filesystem>
#include <ctime>
#include <string>

int main() {
    const std::filesystem::path log_dir = "F:/backup";
    const std::filesystem::path log_file = log_dir / "StartupTime.log";

    // 创建目录（忽略已存在的错误，使用 error_code 避免异常）
    std::error_code ec;
    std::filesystem::create_directories(log_dir, ec);

    // 获取当前本地时间
    auto now = std::chrono::system_clock::now();
    std::time_t tt = std::chrono::system_clock::to_time_t(now);
    std::tm local_tm;
    localtime_s(&local_tm, &tt);

    // 星期中文映射
    static const char* weekdays[] = { "周日", "周一", "周二", "周三", "周四", "周五", "周六" };
    const char* weekday = weekdays[local_tm.tm_wday];

    // 使用 std::format 格式化
    std::string log_entry = std::format(
        "{:04d}/{:02d}/{:02d} {} {:02d}:{:02d}:{:02d}",
        local_tm.tm_year + 1900,
        local_tm.tm_mon + 1,
        local_tm.tm_mday,
        weekday,
        local_tm.tm_hour,
        local_tm.tm_min,
        local_tm.tm_sec
    );

    // 追加写入日志文件
    std::ofstream ofs(log_file, std::ios::app);
    if (ofs) {
        ofs << log_entry << std::endl;
    }

    return 0;
}