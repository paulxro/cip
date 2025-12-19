#include "../inc/network.hpp"

RequestHandler::RequestHandler(const std::string& address, const std::string& port) : address(address), port(port) {
    this->sock = open_socket(address, port);
    if (this->sock == -1)
        throw std::runtime_error("Failed to open socket");
}

RequestHandler::~RequestHandler() {
    if (this->sock != -1)
        close(this->sock);
}

socket_handle RequestHandler::open_socket(const std::string& address, const std::string& port) {
    int sock = 0;
    struct sockaddr_in serv_addr;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        std::cerr << "Socket creation error" << std::endl;
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(std::stoi(port));

    if(inet_pton(AF_INET, address.c_str(), &serv_addr.sin_addr) <= 0) {
        std::cerr << "Invalid address/ Address not supported" << std::endl;
        return -1;
    }

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cerr << "Connection Failed" << std::endl;
        return -1;
    }

    return sock;
}

std::string RequestHandler::build_request(const std::string& endpoint, const query_parameters& queries = {}) {
    std::string query_string = "";

    for (const auto& [key, value] : queries)
        query_string += key + "=" + value + "&";

    if (!query_string.empty())
        query_string.pop_back();

    std::string request = "GET " + endpoint;
    if (!query_string.empty())
        request += "?" + query_string + " ";
    else
        request += " ";
    request += "HTTP/1.1\r\n";
    request += "Host: " + this->address + ":" + this->port + "\r\n";
    request += "Connection: close\r\n";
    request += "\r\n";
    return request;
}

int RequestHandler::send_data(const std::string& data) {
    size_t sent_bytes = 0;
    while (sent_bytes < data.size()) {
        ssize_t result = send(this->sock, data.c_str() + sent_bytes, data.size() - sent_bytes, 0);
        if (result < 0) {
            std::cerr << "Send error" << std::endl;
            return -1;
        }
        sent_bytes += result;
    }

    return 0;
}

std::vector<char> RequestHandler::receive_data() {
    std::vector<char> data;
    char buf[RECV_BUFSIZE];

    while (true) {
        ssize_t n = recv(sock, buf, sizeof(buf), 0);
        if (n <= 0) break;
        data.insert(data.end(), buf, buf + n);
    }

    return data;
}

std::string RequestHandler::get_request(const std::string& endpoint, const query_parameters& queries = {}) {
    std::string request = build_request(endpoint, queries);
    if (send_data(request) < 0)
        return "";
    std::vector<char> response_data = receive_data();
    return std::string(response_data.begin(), response_data.end());
}

// std::string RequestHandler::post_request(const std::string& endpoint, const std::string& data) {
//     // Placeholder for POST request implementation
//     return "";
// }



