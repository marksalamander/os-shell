#include <iostream>
#include <string>
#include <windows.h>
#include <sddl.h>
#include <direct.h>
#include <regex>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

// Function to change directory
void changeDirectory(const string& path) {
    if (_chdir(path.c_str()) != 0) {
        cout << "Error: Directory does not exist" << endl;
    } else {
        _putenv_s("PWD", path.c_str()); // Update PWD environment variable
    }
}

// Function to clear the screen
void clearScreen() {
    system("cls");
}

// Function to list directory contents
void listDirectory(const string& path) {
    cout << "Directory of: " << path << endl;

    WIN32_FIND_DATAA fileData;
    HANDLE hFind = FindFirstFileA((path + "\\*").c_str(), &fileData);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            cout << fileData.cFileName << endl;
        } while (FindNextFileA(hFind, &fileData) != 0);
        FindClose(hFind);
    } else {
        cout << "Error: Directory does not exist" << endl;
    }
}

// Function to display help manual
void displayHelp() {
    // Get the path to the executable
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);
    
    // Construct the full path to help.txt based on the executable's path
    fs::path exeDir(exePath);
    fs::path helpPath = exeDir.parent_path() / "help.txt";

    // Convert the path to a string and display the user manual
    string command = "more \"" + helpPath.string() + "\"";
    system(command.c_str());
}

// Function to pause shell operations
void pauseOperation() {
    cout << "Press Enter to continue...";
    cin.ignore(); // Ignore the current line
    cin.get();    // Wait for the Enter key
}

// Function to exit the shell
void quitShell() {
    cout << "Exiting shell..." << endl;
    exit(0);
}

// Function to modify file permissions
bool modifyPermissions(const string& filename, const string& permissions) {
    DWORD attributes = GetFileAttributesA(filename.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        cout << "Error: Failed to get file attributes" << endl;
        return false;
    }

    // Remove read-only attribute
    attributes &= ~FILE_ATTRIBUTE_READONLY;

    // Add or remove other attributes based on the permission string
    for (char c : permissions) {
        if (c == 'r') {
            attributes |= FILE_ATTRIBUTE_READONLY;
        } else if (c == 'w') {
            attributes &= ~FILE_ATTRIBUTE_READONLY;
        } else {
            cout << "Error: Invalid permission character '" << c << "'" << endl;
            return false;
        }
    }

    // Set the modified attributes
    if (!SetFileAttributesA(filename.c_str(), attributes)) {
        cout << "Error: Failed to set file attributes" << endl;
        return false;
    }

    cout << "Permissions modified successfully" << endl;
    return true;
}

// Function to change ownership of a file or directory
bool changeOwnership(const string& filename, const string& newOwner, const string& newGroup = "") {
    // Convert string SID to SID
    PSID pNewOwnerSID = NULL;
    PSID pNewGroupSID = NULL;
    if (!ConvertStringSidToSidA(newOwner.c_str(), &pNewOwnerSID)) {
        cout << "Error: Failed to convert new owner SID string" << endl;
        return false;
    }
    if (!ConvertStringSidToSidA(newGroup.c_str(), &pNewGroupSID)) {
        cout << "Error: Failed to convert new group SID string" << endl;
        LocalFree(pNewOwnerSID);
        return false;
    }

    // Get the current security descriptor
    PSECURITY_DESCRIPTOR pSD = NULL;
    DWORD dwSize = 0;
    if (!GetFileSecurityA(filename.c_str(), OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, NULL, 0, &dwSize)) {
        if (GetLastError() != ERROR_INSUFFICIENT_BUFFER) {
            cout << "Error: Failed to get security descriptor size" << endl;
            LocalFree(pNewOwnerSID);
            LocalFree(pNewGroupSID);
            return false;
        }
    }
    pSD = (PSECURITY_DESCRIPTOR)LocalAlloc(LPTR, dwSize);
    if (pSD == NULL) {
        cout << "Error: Failed to allocate memory for security descriptor" << endl;
        LocalFree(pNewOwnerSID);
        LocalFree(pNewGroupSID);
        return false;
    }
    if (!GetFileSecurityA(filename.c_str(), OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, pSD, dwSize, &dwSize)) {
        cout << "Error: Failed to get security descriptor" << endl;
        LocalFree(pSD);
        LocalFree(pNewOwnerSID);
        LocalFree(pNewGroupSID);
        return false;
    }

    // Set the new owner and/or group
    if (!SetSecurityDescriptorOwner(pSD, pNewOwnerSID, FALSE)) {
        cout << "Error: Failed to set new owner" << endl;
        LocalFree(pSD);
        LocalFree(pNewOwnerSID);
        LocalFree(pNewGroupSID);
        return false;
    }
    if (!SetSecurityDescriptorGroup(pSD, pNewGroupSID, FALSE)) {
        cout << "Error: Failed to set new group" << endl;
        LocalFree(pSD);
        LocalFree(pNewOwnerSID);
        LocalFree(pNewGroupSID);
        return false;
    }

    // Set the modified security descriptor
    if (!SetFileSecurityA(filename.c_str(), OWNER_SECURITY_INFORMATION | GROUP_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, pSD)) {
        cout << "Error: Failed to set modified security descriptor" << endl;
        LocalFree(pSD);
        LocalFree(pNewOwnerSID);
        LocalFree(pNewGroupSID);
        return false;
    }

    // Clean up resources
    LocalFree(pSD);
    LocalFree(pNewOwnerSID);
    LocalFree(pNewGroupSID);
    cout << "Ownership changed successfully" << endl;
    return true;
}

int main() {
    string input;
    while (true) {
        cout << "> ";
        getline(cin, input);

        // Parse user input
        string command, argument1, argument2;
        size_t spacePos1 = input.find(' ');
        if (spacePos1 != string::npos) {
            command = input.substr(0, spacePos1);
            size_t spacePos2 = input.find(' ', spacePos1 + 1);
            if (spacePos2 != string::npos) {
                argument1 = input.substr(spacePos1 + 1, spacePos2 - spacePos1 - 1);
                argument2 = input.substr(spacePos2 + 1);
            } else {
                argument1 = input.substr(spacePos1 + 1);
            }
        } else {
            command = input;
        }

        // Execute commands
        if (command == "cd") {
            if (argument1.empty()) {
                char* cwd = _getcwd(NULL, 0);
                cout << "Current directory: " << cwd << endl;
                free(cwd);
            } else {
                changeDirectory(argument1);
            }
        } else if (command == "clr") {
            clearScreen();
        } else if (command == "dir") {
            if (argument1.empty()) {
                char* cwd = _getcwd(NULL, 0);
                listDirectory(cwd);
                free(cwd);
            } else {
                listDirectory(argument1);
            }
        } else if (command == "help") {
            displayHelp();
        } else if (command == "pause") {
            pauseOperation();
        } else if (command == "quit") {
            quitShell();
        } else if (command == "chmod") {
            if (argument1.empty() || argument2.empty()) {
                cout << "Usage: chmod <filename> <permissions>" << endl;
            } else {
                modifyPermissions(argument1, argument2);
            }
        } else if (command == "chown") {
            if (argument1.empty() || argument2.empty()) {
                cout << "Usage: chown <filename> <owner> <group>" << endl;
            } else {
                changeOwnership(argument1, argument2);
            }
        } else {
            cout << "Error: Command not recognized" << endl;
        }
    }
    return 0;
}
