#include <windows.h>
#include <stdio.h>

#define KEY_FILE ".my_secret_key.txt" // USB 內的識別檔

void copy_computer_name_to_usb(char drive_letter) {
    char source_path[MAX_PATH];
    char dest_path[MAX_PATH];
    char user_profile[MAX_PATH];
    char hostName[256];
    DWORD size = sizeof(hostName);

    // 1. 取得電腦名稱
    GetComputerName(hostName, &size);

    // 2. 取得桌面路徑並組合來源路徑 (桌面上的電腦名稱.txt)
    GetEnvironmentVariable("USERPROFILE", user_profile, MAX_PATH);
    sprintf(source_path, "%s\\Desktop\\%s.txt", user_profile, hostName);

    // 3. 組合目的地路徑 (USB 根目錄下的 電腦名稱.txt)
    sprintf(dest_path, "%c:\\%s.txt", drive_letter, hostName);

    // 4. 執行複製
    // 若該檔案在桌面上不存在，先嘗試建立它 (寫入電腦名稱內容)
    if (GetFileAttributes(source_path) == INVALID_FILE_ATTRIBUTES) {
        FILE *f = fopen(source_path, "w");
        if (f) {
            fprintf(f, "Computer Name: %s\n", hostName);
            fclose(f);
        }
    }

    // 複製到 USB
    CopyFile(source_path, dest_path, FALSE);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    int detected[26] = {0};

    while (1) {
        DWORD drives = GetLogicalDrives();
        for (int i = 0; i < 26; i++) {
            if (drives & (1 << i)) {
                char drive_letter = 'A' + i;
                char key_file_path[MAX_PATH];
                sprintf(key_file_path, "%c:\\%s", drive_letter, KEY_FILE);

                // 偵測到標記檔時執行
                if (GetFileAttributes(key_file_path) != INVALID_FILE_ATTRIBUTES && !detected[i]) {
                    copy_computer_name_to_usb(drive_letter);
                    detected[i] = 1; 
                }
            } else {
                detected[i] = 0; 
            }
        }
        Sleep(2000); 
    }
    return 0;
}