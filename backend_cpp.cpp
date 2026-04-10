#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <thread>
#include <algorithm>
#include <ctime>

#pragma comment(lib, "Ws2_32.lib")

using namespace std;

// Logs worker to keep track of player progress in a file
void log_progress(const string& body) {
    ofstream logFile("players_data.txt", ios::app);
    if (logFile.is_open()) {
        time_t now = time(0);
        char* dt = ctime(&now);
        string dateStr(dt);
        dateStr.erase(remove(dateStr.begin(), dateStr.end(), '\n'), dateStr.end());
        
        logFile << "[" << dateStr << "] " << body << endl;
        logFile.close();
    }
}

string get_content_type(const string& path) {
    if (path.find(".html") != string::npos) return "text/html";
    if (path.find(".css") != string::npos) return "text/css";
    if (path.find(".js") != string::npos) return "application/javascript";
    if (path.find(".png") != string::npos) return "image/png";
    if (path.find(".jpg") != string::npos || path.find(".jpeg") != string::npos) return "image/jpeg";
    if (path.find(".gif") != string::npos) return "image/gif";
    if (path.find(".svg") != string::npos) return "image/svg+xml";
    if (path.find(".ico") != string::npos) return "image/x-icon";
    if (path.find(".json") != string::npos) return "application/json";
    return "application/octet-stream";
}

void handle_client(SOCKET clientSocket) {
    char buffer[16384]; 
    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if (bytesReceived <= 0) {
        closesocket(clientSocket);
        return;
    }
    buffer[bytesReceived] = '\0';
    
    string request(buffer);
    string method, path, version, body;
    
    size_t bodyPos = request.find("\r\n\r\n");
    if (bodyPos != string::npos) {
        body = request.substr(bodyPos + 4);
    }

    istringstream iss(request);
    iss >> method >> path >> version;

    if (path == "/" || path == "") path = "/index.html";

    if (path.find("/api/") == 0) {
        string response_body;
        if (path == "/api/login") {
            cout << "[API] Login request" << endl;
            response_body = "{\"status\":\"success\", \"message\":\"Backend: C++ Native\"}";
        } else if (path == "/api/progress") {
            cout << "[API] Progress Saved" << endl;
            log_progress(body);
            response_body = "{\"status\":\"success\", \"saved\":true}";
        } else {
            response_body = "{\"status\":\"error\", \"message\":\"Not found\"}";
        }

        ostringstream response;
        response << "HTTP/1.1 200 OK\r\n"
                 << "Content-Type: application/json\r\n"
                 << "Access-Control-Allow-Origin: *\r\n"
                 << "Content-Length: " << response_body.length() << "\r\n"
                 << "Connection: close\r\n\r\n"
                 << response_body;
        send(clientSocket, response.str().c_str(), (int)response.str().length(), 0);
    } else {
        string cleanPath = path;
        size_t queryPos = cleanPath.find('?');
        if (queryPos != string::npos) cleanPath = cleanPath.substr(0, queryPos);

        string full_path = "public" + cleanPath;
        ifstream file(full_path, ios::binary);
        
        if (file.is_open()) {
            ostringstream ss;
            ss << file.rdbuf();
            string file_content = ss.str();
            string content_type = get_content_type(cleanPath);
            
            ostringstream response;
            response << "HTTP/1.1 200 OK\r\n"
                     << "Content-Type: " << content_type << "\r\n"
                     << "Content-Length: " << file_content.length() << "\r\n"
                     << "Connection: close\r\n\r\n"
                     << file_content;
            send(clientSocket, response.str().c_str(), (int)response.str().length(), 0);
        } else {
            if (cleanPath.find('.') == string::npos) {
                ifstream indexFile("public/index.html", ios::binary);
                if (indexFile.is_open()) {
                    ostringstream ss;
                    ss << indexFile.rdbuf();
                    string body_content = ss.str();
                    ostringstream response;
                    response << "HTTP/1.1 200 OK\r\n"
                             << "Content-Type: text/html\r\n"
                             << "Content-Length: " << body_content.length() << "\r\n"
                             << "Connection: close\r\n\r\n"
                             << body_content;
                    send(clientSocket, response.str().c_str(), (int)response.str().length(), 0);
                    closesocket(clientSocket);
                    return;
                }
            }
            string err = "404";
            ostringstream response;
            response << "HTTP/1.1 404 Not Found\r\nContent-Length: 3\r\n\r\n" << err;
            send(clientSocket, response.str().c_str(), (int)response.str().length(), 0);
        }
    }
    closesocket(clientSocket);
}

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "❌ WSAStartup failed!" << endl;
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        cerr << "❌ Socket creation failed: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    // Enable Port Reuse (SO_REUSEADDR)
    int opt = 1;
    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt)) == SOCKET_ERROR) {
        cerr << "⚠️ Could not set SO_REUSEADDR: " << WSAGetLastError() << endl;
    }

    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(8080);

    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR) {
        cerr << "❌ BIND FAILED on port 8080: " << WSAGetLastError() << endl;
        cerr << "   Possible cause: Another app is using port 8080 or server is already running." << endl;
        closesocket(serverSocket);
        WSACleanup();
        system("pause");
        return 1;
    }

    if (listen(serverSocket, 100) == SOCKET_ERROR) {
        cerr << "❌ LISTEN FAILED: " << WSAGetLastError() << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "========================================" << endl;
    cout << "🏆 PURE C++ BACKEND ACTIVE" << endl;
    cout << "URL: http://localhost:8080" << endl;
    cout << "Fallback: http://127.0.0.1:8080" << endl;
    cout << "========================================" << endl;

    while (true) {
        SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket != INVALID_SOCKET) {
            thread(handle_client, clientSocket).detach();
        }
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}
