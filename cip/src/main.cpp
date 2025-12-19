#include <iostream>
#include <filesystem>
#include <fstream>

#include "../inc/help.hpp"
#include "../inc/network.hpp"
#include "../inc/json.hpp"



namespace   fs    = std::filesystem;
using       json  = nlohmann::json;

#include <string>
#include <vector>

static const std::string base64_chars =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

inline bool is_base64(unsigned char c) {
    return std::isalnum(c) || c == '+' || c == '/';
}

std::vector<unsigned char> base64_decode(const std::string& encoded) {
    int in_len = encoded.size();
    int i = 0;
    int in_ = 0;
    unsigned char char_array_4[4], char_array_3[3];
    std::vector<unsigned char> ret;

    while (in_len-- && encoded[in_] != '=' && is_base64(encoded[in_])) {
        char_array_4[i++] = encoded[in_]; in_++;
        if (i == 4) {
            for (i = 0; i < 4; i++)
                char_array_4[i] = base64_chars.find(char_array_4[i]);

            char_array_3[0] =
                (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
            char_array_3[1] =
                ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
            char_array_3[2] =
                ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

            for (i = 0; i < 3; i++)
                ret.push_back(char_array_3[i]);
            i = 0;
        }
    }

    if (i) {
        for (int j = i; j < 4; j++)
            char_array_4[j] = 0;

        for (int j = 0; j < 4; j++)
            char_array_4[j] = base64_chars.find(char_array_4[j]);

        char_array_3[0] =
            (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
        char_array_3[1] =
            ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
        char_array_3[2] =
            ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

        for (int j = 0; j < i - 1; j++)
            ret.push_back(char_array_3[j]);
    }

    return ret;
}

bool is_image_extension(const fs::path& path) {
    auto ext = path.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    return ext == ".jpg" || ext == ".jpeg" || ext == ".png";
}


void write_file(const fs::path& path, const std::string& data) {
    fs::create_directories(path.parent_path());

    if (is_image_extension(path)) {
        // Base64 → binary
        auto decoded = base64_decode(data);

        std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
        if (!ofs) {
            throw std::runtime_error("Failed to open file for binary write");
        }

        ofs.write(reinterpret_cast<const char*>(decoded.data()), decoded.size());
    } else {
        // Plain text
        std::ofstream ofs(path, std::ios::out | std::ios::trunc);
        if (!ofs) {
            throw std::runtime_error("Failed to open file for text write");
        }

        ofs << data;
    }
}



int main(int argc, char **argv) {
    if (argc <= 1)
        print_help();
    
    RequestHandler request_handler("127.0.0.1", "8000");
    std::string response = request_handler.get_request(
        "/libs/" + std::string(argv[1]),
        {{"key", "abcd1234"}}
    );

    size_t header_end = response.find("\r\n\r\n");

    if (header_end == std::string::npos) {
        std::cout << "No body received.\n";
        return 1;
    }

    std::string body = response.substr(header_end + 4);
    json json_body = json::parse(body);

    std::string lib_name = json_body["lib_name"];

    for (const auto& file_data : json_body["files"]) {
        write_file(
            lib_name + "/" + std::string(file_data["name"]),
            std::string(file_data["content"])
        );
    }
    

    return 0;
}