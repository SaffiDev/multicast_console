//
// Created by Daria on 26.11.2025.
//
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#include <windows.h>
#pragma comment(lib, "ws2_32.lib")
using namespace std;
int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s == INVALID_SOCKET) { cerr << "socket error\n"; return 1; }

    int reuse = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (char*)&reuse, sizeof(reuse));

    sockaddr_in local{};
    local.sin_family = AF_INET;
    local.sin_port = htons(4567);
    local.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(s, (sockaddr*)&local, sizeof(local)) == SOCKET_ERROR) {
        cerr << "bind error\n";
        return 1;
    }

    ip_mreq mreq{};
    inet_pton(AF_INET, "224.5.5.5", &mreq.imr_multiaddr.s_addr);
    //mreq.imr_interface.s_addr = htonl(INADDR_ANY);
inet_pton(AF_INET, "10.1.50.77", &mreq.imr_interface.s_addr);

    if (setsockopt(s, IPPROTO_IP, IP_ADD_MEMBERSHIP, (char*)&mreq, sizeof(mreq)) == SOCKET_ERROR) {
        cerr << "IP_ADD_MEMBERSHIP error: " << WSAGetLastError() << "\n";
        return 1;
    }

    cout << "КЛИЕНТ ДОСКИ ОБЪЯВЛЕНИЙ\nОжидание сообщений...\n\n";

    char buf[2048];
    string last = "";

    while (true) {
        int len = recv(s, buf, sizeof(buf)-1, 0);
        if (len > 0) {
            buf[len] = '\0';
            string msg(buf, len);

            if (msg != last) {
                last = msg;
                system("cls");
                cout << "ДОСКА ОБЪЯВЛЕНИЙ\n\n";
                cout << msg << "\n\n";
            }
        }
    }

    closesocket(s);
    WSACleanup();
    return 0;
}