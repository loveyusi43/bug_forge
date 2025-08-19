#include <nlohmann/json.hpp>
#include <fstream>

using json = nlohmann::json;

int main() {
    json data;
    data["total"] = 5;
    data["nums"] = {1,2,3,4,5};
    data["opetators"] = "*";

    std::ofstream out_file{"./data.json"};
    out_file << data;
}