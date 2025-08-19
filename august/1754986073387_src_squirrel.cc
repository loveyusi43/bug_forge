#include <iostream>
#include <filesystem>
#include <set>
#include <chrono>

// 要存档的文件类型
std::set<std::string> extensions = {
    ".cpp", ".cc", ".cxx", ".c++", ".C", ".h", ".hh", ".hxx", ".h++", "hpp",
    ".cu", ".hip", ".ixx", ".cppm", ".cxxm", ".c++m",
    ".txt"
};

int main() {
    std::filesystem::path root = ".";
    std::filesystem::path target_dir = std::filesystem::path(std::getenv("HOME")) / "bug_forge/";
    std::filesystem::create_directories(target_dir);

    for (const auto& entry : std::filesystem::recursive_directory_iterator(root)) {
        if (!entry.is_regular_file()) {
            continue;
        }
        if (entry.path() == std::filesystem::path("./build/")) {
            continue;
        }

        std::string ext = entry.path().extension().string();
        if (extensions.find(ext) != extensions.end()) {
            auto now = std::chrono::system_clock::now();
            auto base_time = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
            std::string stem = entry.path().stem().string();
            std::string new_name = std::to_string(base_time) + '_' + stem + ext;

            std::filesystem::path dest_path = target_dir / new_name;
            std::filesystem::rename(entry.path(), dest_path);

            std::cout << entry.path() << std::endl;
        }
    }
    return 0;
}