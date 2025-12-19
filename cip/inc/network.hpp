#pragma once

#include <iostream>
#include <string>
#include <memory>
#include <cstring>
#include <vector>
#include <unordered_map>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define RECV_BUFSIZE 1 << 16

typedef int socket_handle;
typedef std::unordered_map<std::string, std::string> query_parameters;


/*




*/

// class HttpRequest {
//     private:

//     std::string endpoint = "";
//     std::unordered_map<std::string, std::string> query_strings;

//     public:
//     HttpRequest(const std::string& endpoint) : endpoint(endpoint) {}
    
//     std::string build_request(const std::string& ip_address, const std::string& port) {
//         std::string request = "GET " + this->endpoint;

        

//         return request;
//     }
// };

class RequestHandler {
    private:

    std::string address;
    std::string port;
    socket_handle sock = -1;

    socket_handle       open_socket     (const std::string& serv_addr, const std::string& serv_port);
    int                 send_data       (const std::string& data);
    std::vector<char>   receive_data    (void);
    std::string         build_request   (const std::string& endpoint, const query_parameters& queries);

    public:

    RequestHandler(const std::string& address, const std::string& port);
    ~RequestHandler();

    std::string get_request(const std::string& endpoint, const query_parameters& queries);
    std::string post_request(const std::string& endpoint, const std::string& data);
};