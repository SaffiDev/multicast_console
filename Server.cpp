//
// Created by Daria on 26.11.2025.
//
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <mutex>
#include <windows.h>
using namespace std;
#pragma comment(lib, "ws2_32.lib")

string current_message = "Привет, сеть! Это доска объявлений 2025 года.";
mutex msg_mutex;
bool running = true;

void sender() {
    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);
    if (  s == INVALID_SOCKET) return;
    BOOL no_loopback = TRUE;
    setsockopt(s, IPPROTO_IP, IP_MULTICAST_LOOP, (char*)&no_loopback, sizeof(no_loopback));

    int ttl = 2;
    setsockopt(s, IPPROTO_IP, IP_MULTICAST_TTL, (char*)&ttl, sizeof(ttl));

    sockaddr_in dest{};
    dest.sin_family = AF_INET;
    dest.sin_port = htons(4567);
    inet_pton(AF_INET, "224.5.5.5", &dest.sin_addr);

    while (running) {
        string msg;
        {
            lock_guard<mutex> lock(msg_mutex);
            msg = current_message;
        }

        sendto(s, msg.c_str(), msg.size(), 0, (sockaddr*)&dest, sizeof(dest));
        this_thread::sleep_for(chrono::seconds(3));
    }
    closesocket(s);
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    thread t(sender);

    cout << "СЕРВЕР ДОСКИ ОБЪЯВЛЕНИЙ\n";
    cout << "Multicast: 224.5.5.5:4567\n";
    cout << "Для выхода введи: /exit\n\n";

    string input;
    while (true) {
        cout << "> ";
        if (!getline(cin, input)) break;

        if (input == "/exit") {
            running = false;
            cout << "Сервер выключен.\n";
            break;
        }

        if (!input.empty()) {
            {
                lock_guard<mutex> lock(msg_mutex);
                current_message = input;
            }
            system("cls");
            cout << "СЕРВЕР ДОСКИ ОБЪЯВЛЕНИЙ\n";
            cout << "Multicast: 224.5.5.5:4567\n";
            cout << "Для выхода введи: /exit\n\n";
            cout << "Текущее сообщение:\n" << input << "\n\n";
        }
    }

    t.join();
    WSACleanup();
    return 0;
}