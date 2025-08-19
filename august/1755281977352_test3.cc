#include <nlohmann/json.hpp>
#include <fstream>

using json = nlohmann::json;

int main() {
    json data;
    data["total"] = 4;
    data["nums"] = {1, 2, 3, 4};
    data["operators"] = "+";
    std::ofstream out_file{"./data.json"};
    out_file << data.dump(4);
}